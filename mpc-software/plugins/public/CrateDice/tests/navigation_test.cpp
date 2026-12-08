// Sequenced or physical MIDI must select a sound without closing the current editor.
#include "../src/CrateDice.cpp"
#include <iostream>
int main(){auto root=crate::fs::temp_directory_path()/("crate-navigation-"+std::to_string(std::random_device{}()));int checks=0;
 try{crate::fs::create_directories(root);setenv("MPC_PLUGIN_FOLDER",root.c_str(),1);setenv("CRATE_DICE_TEST_MODE","1",1);unsetenv("CRATE_DICE_KIT");unsetenv("CRATE_DICE_METADATA");
 auto p=std::make_unique<CrateDice>();p->internalSetSampleRate(44100);p->internalSetBlockSize(32);p->internalResume();
 auto settle=[&](){p->beginHostSave();p->endHostSave();};auto command=[&](int id){p->set(id,p->getBool(id)?0:1);settle();};auto check=[&](bool ok,const char*message){if(!ok)throw std::runtime_error(message);++checks;};
 std::array<float,32>left{},right{};float*out[]={left.data(),right.data()};mpc::ProcessContext c;c.outputs=out;c.numOutputs=2;c.numFrames=32;c.sampleRate=44100;c.transport.bpm=100;c.transport.tempoValid=true;c.transport.playing=true;c.transport.ppqValid=true;
 p->set(crate::PatternFollow,1);settle();
 for(int page=0;page<2;++page){c.transport.playing=true;command(page?crate::FillPage:crate::BreakPageCmd0+4);const int active=page?crate::FillEditor:crate::BreakEditor;check(p->getBool(active),"editor opens");
  for(int round=0;round<8;++round){c.numMidiEvents=0;c.midi=nullptr;c.transport.ppqPos=3.999;p->process(c);settle();check(p->getBool(active),"end-of-cycle playback preserves editor");
   auto note=mpc::MidiEvent::noteOn(0,round%2?24:26,100);c.transport.ppqPos=0;c.midi=&note;c.numMidiEvents=1;p->process(c);for(int wait=0;wait<500&&p->getInt(65)!=(round%2?1:2);++wait)std::this_thread::sleep_for(std::chrono::milliseconds(1));settle();check(p->getBool(active),"loop-start MIDI unexpectedly closed current editor");check(p->getInt(65)==(round%2?1:2),"MIDI sound selection still follows notes");
  }
  c.midi=nullptr;c.numMidiEvents=0;c.transport.playing=false;p->process(c);settle();check(p->getBool(active),"transport stop preserves editor");p->reset();settle();check(p->getBool(active),"transport reset preserves editor");
  command(crate::GrooveHome);check(!p->getBool(crate::BreakEditor)&&!p->getBool(crate::FillEditor),"explicit Groove navigation closes editor");
 }
 std::vector<uint8_t>state;p->beginHostSave();state=p->internalSaveState();p->endHostSave();command(crate::BreakPageCmd0+4);check(p->loadState(state.data(),state.size()),"preset recall succeeds");check(!p->getBool(crate::BreakEditor)&&!p->getBool(crate::FillEditor)&&p->getInt(crate::View)==0,"preset load still starts at MAIN");p.reset();crate::fs::remove_all(root);std::cout<<checks<<" MIDI/loop/stop/reset/editor navigation checks passed\n";return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';crate::fs::remove_all(root);return 1;}}
