// Regress live Density regeneration and preserve applied vs pending project state.
#define CRATE_DICE_PATTERN_TEST
#include "../src/CrateDice.cpp"
#include <iostream>
int main(){auto root=crate::fs::temp_directory_path()/("crate-pending-"+std::to_string(std::random_device{}()));int checks=0;
 try{crate::fs::create_directories(root);auto sample=root/"pulse.wav";{std::ofstream f(sample,std::ios::binary);auto word=[&](uint32_t v,int n){for(int i=0;i<n;++i)f.put(char(v>>(i*8)));};f<<"RIFF";word(36+2048,4);f<<"WAVEfmt ";word(16,4);word(1,2);word(1,2);word(44100,4);word(88200,4);word(2,2);word(16,2);f<<"data";word(2048,4);for(int i=0;i<1024;++i)word(6000,2);}
 auto kit=crate::emptyKit();for(int i=0;i<3;++i)kit.pads[i].sample=sample;kit.pads[2].role=crate::Role::ClosedHat;crate::saveKit(kit,root/"Kit.cdkit");setenv("MPC_PLUGIN_FOLDER",root.c_str(),1);setenv("CRATE_DICE_KIT",(root/"Kit.cdkit").c_str(),1);setenv("CRATE_DICE_TEST_MODE","1",1);unsetenv("CRATE_DICE_METADATA");
 auto p=std::make_unique<CrateDice>();p->internalSetSampleRate(44100);p->internalSetBlockSize(512);p->internalResume();
 auto check=[&](bool ok,const char*m){if(!ok)throw std::runtime_error(m);++checks;};auto settle=[&](){p->beginHostSave();p->endHostSave();};auto roll=[&](int id){p->set(id,p->getBool(id)?0:1);settle();};
 p->set(crate::EditorBank,2);p->set(crate::PatternPreview,1);settle();check(p->getInt(crate::EditorBank)==2,"Preview must not switch away from the visible knob bank");check(p->displayText(crate::Status).find("Settings ready")==std::string::npos,"Preview is immediate transport, not a pending generator edit");p->set(crate::PatternFollow,1);settle();check(p->getInt(crate::EditorBank)==2,"Follow must not switch away from the visible knob bank");p->set(crate::PatternPreview,0);p->set(crate::PatternFollow,0);settle();
 const int lane=2,id=crate::PatternPad0+lane*5,density=crate::PatternDensity0+lane*2;
 p->set(65,3);p->set(crate::PatternMode,1);p->set(id,1);p->set(id+2,3);p->set(id+4,7);p->set(density,100);p->set(crate::PatternLength0+lane,2);roll(crate::LaneRoll0+lane);
 p->beginHostSave();auto before=p->testFingerprint(),builds=p->testBuilds();check(p->testActive(density)==100,"lane Roll commits configured density");p->endHostSave();
 std::atomic<bool>stop{false};std::atomic<int>bad{0};
 std::thread render([&](){std::array<float,512>l{},r{};float*out[]={l.data(),r.data()};mpc::ProcessContext c;c.outputs=out;c.numOutputs=2;c.numFrames=32;c.sampleRate=44100;c.transport.bpm=100;c.transport.tempoValid=true;while(!stop.load()){p->process(c);for(int i=0;i<32;++i)if(!std::isfinite(l[i])||!std::isfinite(r[i]))++bad;}});
 for(int n=0;n<5000;++n){p->set(crate::PatternDensityProxy,n%101);p->set(crate::PatternRollProxy,(n*7)%101);p->set(crate::PatternDivisionProxy,n%15);p->set(crate::PatternLengthProxy,n%3);if(n%100==0)std::this_thread::sleep_for(std::chrono::milliseconds(2));}
 p->set(crate::PatternDensityProxy,0);p->set(crate::PatternLengthProxy,0);settle();p->beginHostSave();check(p->testFingerprint()==before,"knob sweeps must not alter playing pattern");check(p->testBuilds()==builds,"knob sweeps must not regenerate patterns");check(p->testActive(density)==100,"pending density stays separate from applied");p->endHostSave();stop.store(true);render.join();check(bad==0,"concurrent draft edits leave finite audio");
 std::vector<uint8_t>state;p->beginHostSave();state=p->internalSaveState();p->endHostSave();roll(crate::LaneRoll0+lane);p->beginHostSave();check(p->testFingerprint()!=before,"Roll applies pending density");check(p->testActive(density)==0,"new density committed after Roll");p->endHostSave();
 check(p->loadState(state.data(),state.size()),"host state restores");p->beginHostSave();check(p->testFingerprint()==before,"project restores applied pattern, not pending settings");check(p->getInt(density)==0&&p->testActive(density)==100,"project keeps both draft and applied density");p->endHostSave();
 roll(crate::EditorTap0+2*16+7);roll(crate::EditorTap0+2*16+7);p->beginHostSave();check(p->testFingerprint()!=before,"direct step edits remain immediate");check(p->testActive(density)==100,"step edit must not commit pending density");p->endHostSave();
 for(int n=0;n<100;++n){p->set(crate::PatternDensityProxy,n);roll(crate::LaneRoll0+lane);}
 settle();p.reset();crate::fs::remove_all(root);std::cout<<checks<<" pending/applied, 5000 knob sweeps, concurrent audio, recall and 100 Roll stress checks passed\n";return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';crate::fs::remove_all(root);return 1;}}
