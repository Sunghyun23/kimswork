#include "../src/CrateDice.cpp"
#include <iostream>
#include <set>
static void w16(std::ofstream&f,uint16_t n){f.put(char(n));f.put(char(n>>8));}static void w32(std::ofstream&f,uint32_t n){w16(f,uint16_t(n));w16(f,uint16_t(n>>16));}
static void makeWav(const crate::fs::path& file){crate::fs::create_directories(file.parent_path());std::ofstream f(file,std::ios::binary);f<<"RIFF";w32(f,36+2048);f<<"WAVEfmt ";w32(f,16);w16(f,1);w16(f,1);w32(f,44100);w32(f,88200);w16(f,2);w16(f,16);f<<"data";w32(f,2048);for(int i=0;i<1024;++i)w16(f,uint16_t(int16_t(std::sin(i*.1)*12000)));}
int main(){auto root=crate::fs::temp_directory_path()/("crate-workspace-"+std::to_string(std::random_device{}()));crate::fs::create_directories(root/"Plugin/Content");root=crate::fs::canonical(root);setenv("MPC_PLUGIN_FOLDER",(root/"Plugin").c_str(),1);setenv("CRATE_DICE_ROOT",root.c_str(),1);unsetenv("CRATE_DICE_KIT");unsetenv("CRATE_DICE_TEST_MODE");unsetenv("CRATE_DICE_METADATA");
 try{int checks=0;auto check=[&](bool yes,const char*s){if(!yes)throw std::runtime_error(s);++checks;};
 for(auto name:{"kick_01","kick_02","snare_01","snare_02","closed_hat_01","open_hat_01","hat_01","clap_01","snap_01","perc_01","perc_02","perc_03","perc_04","fx_01","texture_01","sub_01","crash_01"})makeWav(root/"Source"/(std::string(name)+".wav"));
 crate::fs::create_directories(root/"Plugin/Content/QA");std::ofstream(root/"Plugin/Content/QA/MidiSelection.enabled");
 CrateDice p;auto wait=[&](auto test,const char*s){for(int i=0;i<250;++i){if(test())return;std::this_thread::sleep_for(std::chrono::milliseconds(8));}throw std::runtime_error(std::string(s)+" | "+p.displayText(crate::Status)+" | "+p.displayText(crate::Path0)+" | "+p.displayText(crate::Row0)+" | "+p.displayText(crate::Row0+1));};auto press=[&](int id){p.set(id,p.getBool(id)?0:1);std::this_thread::sleep_for(std::chrono::milliseconds(32));};
 press(crate::Roots);wait([&]{return p.getInt(crate::View)==1;},"folder view");press(crate::OpenRow0);wait([&]{return p.displayText(crate::Path0).find(root.string().substr(0,20))!=std::string::npos;},"enter root");
 // At this point folders are Plugin, Source; select Source (second row).
 press(crate::OpenRow0+1);press(crate::UseFolder);wait([&]{return p.getInt(crate::View)==2&&p.displayText(crate::SourceInfo).find("1 active")!=std::string::npos;},"source registered");check(true,"add source");
 press(crate::Close);press(66);wait([&]{std::vector<uint8_t>b;p.saveExtraState(b);std::istringstream in(std::string(b.begin(),b.end()));return !crate::decodeKit(in).pads[0].sample.empty();},"roll assigns samples");check(true,"roll");
 std::vector<uint8_t> before;p.saveExtraState(before);std::istringstream in(std::string(before.begin(),before.end()));auto k=crate::decodeKit(in);p.set(4,1);press(66);std::vector<uint8_t> after;p.saveExtraState(after);std::istringstream in2(std::string(after.begin(),after.end()));auto locked=crate::decodeKit(in2);check(k.pads[0].sample==locked.pads[0].sample,"locked kick preserved");
 // An unlock must reach the randomizer as well as the saved kit state.
 for(int cycle=0;cycle<3;++cycle){
  p.set(4,0);press(66);
  wait([&]{std::vector<uint8_t>b;p.saveExtraState(b);std::istringstream src(std::string(b.begin(),b.end()));auto current=crate::decodeKit(src);return !current.pads[0].locked&&current.pads[0].sample!=locked.pads[0].sample;},"unlocked kick rolls again");
  check(true,"lock off restores sample randomization");
  std::vector<uint8_t>b;p.saveExtraState(b);std::istringstream src(std::string(b.begin(),b.end()));locked=crate::decodeKit(src);
  p.set(4,1);press(66);std::vector<uint8_t>c;p.saveExtraState(c);std::istringstream src2(std::string(c.begin(),c.end()));auto held=crate::decodeKit(src2);check(held.pads[0].locked&&held.pads[0].sample==locked.pads[0].sample,"relocked kick remains fixed");
 }
 p.set(crate::Q0+1,-12);wait([&]{return std::abs(p.get(1)+12)<.01;},"Q-Link level routing");check(true,"QLink level");
 p.set(crate::QB0,7);p.set(crate::QB0+2,80);wait([&]{return p.getInt(crate::RepeatRate)==7&&p.get(crate::RepeatAccent)==25;},"Q-Link B repeat routing");check(true,"repeat rate routes to selected pad; groove controls inactive");
 press(crate::SaveOpen);wait([&]{return p.getInt(crate::View)==5;},"save view");press(crate::NameClear);press(crate::Key0);press(crate::Key0);wait([&]{return p.displayText(crate::KitTitle)=="AA";},"repeated keyboard characters");check(true,"name AA");
 p.set(crate::IncludeSamples,1);press(crate::SaveNow);wait([&]{return crate::fs::exists(root/"Plugin/Content/Kits/AA/Kit.cdkit");},"portable save");check(p.getInt(crate::View)==0,"save returns main");
 press(crate::SaveOpen);press(crate::SaveNow);check(p.getInt(crate::View)==5,"overwrite requires second save");press(crate::SaveNow);wait([&]{return p.getInt(crate::View)==0;},"portable overwrite");check(crate::fs::exists(root/"Plugin/Content/Kits/.History/AA/Kit.cdkit"),"previous portable kit preserved");
 press(crate::ExportOpen);press(crate::ExportNow);wait([&]{return crate::fs::exists(root/"Plugin/Content/Exports/AA/AA.xpm");},"XPM export");check(true,"XPM file exists");
 dsp::WavData wav;auto expected=crate::sampleIdentity(crate::boundedWav(locked.pads[0].sample),locked.pads[0],0)+".wav";check(dsp::loadWav((root/"Plugin/Content/Exports/AA"/expected).string(),wav),"export WAV parses");check(wav.numFrames()==1024,"export length");
 // Register a second folder and disable it; recall must retain both choices.
 makeWav(root/"Source2/kick_03.wav");
 press(crate::Roots);press(crate::OpenRow0);press(crate::OpenRow0+2);press(crate::UseFolder);
 wait([&]{return p.getInt(crate::View)==2;},"second source added");press(crate::OpenRow0+1);press(crate::Close);
 // Loading a collected kit must keep the full registered randomization library.
 auto portable=crate::loadKit(root/"Plugin/Content/Kits/AA/Kit.cdkit");
 auto collectedKick=portable.pads[0].sample;portable.pads[0].source=portable.sources[0].path;
 crate::saveKit(portable,root/"Plugin/Content/Kits/AA/Kit.cdkit",true);
 press(crate::LoadOpen);wait([&]{return p.getInt(crate::View)==4;},"load kit browser");
 press(crate::OpenRow0);press(crate::OpenRow0+1);wait([&]{return p.getInt(crate::View)==0;},"load portable kit");
 std::vector<uint8_t> loadedBytes;p.saveExtraState(loadedBytes);std::istringstream loadedStream(std::string(loadedBytes.begin(),loadedBytes.end()));auto loaded=crate::decodeKit(loadedStream);
 check(loaded.sources.size()==2&&loaded.sources[0].path==root/"Source"&&loaded.sources[0].enabled&&loaded.sources[1].path==root/"Source2"&&!loaded.sources[1].enabled,"portable kit load preserves registered library");
 check(loaded.pads[0].sample==collectedKick,"portable kit still plays copied dependencies");
 check(loaded.pads[0].source.empty(),"foreign collected source restriction cleared");
 p.set(4,0);press(66);wait([&]{std::vector<uint8_t>b;p.saveExtraState(b);std::istringstream in(std::string(b.begin(),b.end()));return crate::decodeKit(in).pads[0].sample.parent_path()==root/"Source";},"roll uses preserved full library");check(true,"unlock roll returns to original candidate pool");
 {setenv("CRATE_DICE_KIT",(root/"Plugin/Content/Kits/AA/Kit.cdkit").c_str(),1);CrateDice fresh;
  std::vector<uint8_t>b;fresh.saveExtraState(b);std::istringstream in(std::string(b.begin(),b.end()));auto boot=crate::decodeKit(in);
  check(boot.sources.size()==1&&boot.sources[0].path==root/"Plugin/Content/Kits/AA/Samples","fresh library bootstraps collected samples");unsetenv("CRATE_DICE_KIT");}
 auto chunk=p.internalSaveState();press(crate::LibraryOpen);wait([&]{return p.getInt(crate::View)==2;},"pre-restore command level");p.set(crate::View,7);p.loadState(chunk.data(),chunk.size());wait([&]{return p.getInt(crate::View)==0;},"reload main");check(true,"restore starts main");
 // Browsing Q-Link2 must not alter the selected pad's level.
 press(crate::LibraryOpen);wait([&]{return p.getInt(crate::View)==2;},"post-restore library command retained");auto level=p.get(1);p.set(crate::Q0+1,-30);std::this_thread::sleep_for(std::chrono::milliseconds(32));check(p.get(1)==level,"browser inactive QLink protects sound");
 auto accent=p.get(crate::RepeatAccent);p.set(crate::QB0+2,10);std::this_thread::sleep_for(std::chrono::milliseconds(32));check(p.get(crate::RepeatAccent)==accent,"browser inactive Repeat bank protects settings");
 // Selecting an existing generated note must not silently turn it into a manual override.
 p.set(crate::PatternMode,1);p.set(65,2);std::this_thread::sleep_for(std::chrono::milliseconds(40));press(crate::EditorTap0);check(p.getInt(65)==1&&p.getInt(crate::EditorData0)==0,"selecting generated downbeat does not create a manual step");
 // MIDI input selects the editor lane/page without creating steps. Generated
 // preview/repeat hits do not masquerade as fresh physical pad selections.
 {std::array<float,32> left{},right{};float* out[]={left.data(),right.data()};
  for(int pad=0;pad<16;++pad){auto note=mpc::MidiEvent::noteOn(0,crate::noteForPad(pad,0),100);mpc::ProcessContext c;c.outputs=out;c.numOutputs=2;c.numFrames=32;c.sampleRate=44100;c.midi=&note;c.numMidiEvents=1;p.process(c);wait([&]{return p.getInt(65)==pad+1&&p.getInt(crate::EditorPage)==pad/4;},"physical pad selects exact lane and page");check(true,"physical pad selection");}
  for(int i=0;i<1024;++i)check(p.getInt(crate::EditorData0+i)==0,"pad selection never writes a step");
  wait([&]{std::ifstream f(root/"Plugin/Content/QA/MidiSelection.txt");std::string text((std::istreambuf_iterator<char>(f)),{});return text.find("last_note=50 channel=0 mapped_pad=16 mailbox_pad=16 selected_pad=16 page=4")!=std::string::npos;},"MIDI capture records raw input and final selection");check(true,"optional worker-only MIDI capture");
  p.set(65,6);wait([&]{return p.getInt(crate::EditorPage)==1;},"touch select pad six");press(crate::EditorRowSelect0+2);check(p.getInt(65)==7,"row title selects without note creation");
  p.set(crate::PatternPreview,1);mpc::ProcessContext c;c.outputs=out;c.numOutputs=2;c.numFrames=32;c.sampleRate=44100;p.process(c);std::this_thread::sleep_for(std::chrono::milliseconds(40));check(p.getInt(65)==7,"generated hits do not change editor selection");p.set(crate::PatternPreview,0);
 }
 // Pattern Dice is independent of kit Dice; locked pad rhythm seeds survive.
 p.set(crate::PatternMode,1);for(int pad=0;pad<16;++pad){int id=crate::PatternPad0+pad*5;p.set(id,pad==0||pad==1||pad==15?1:0);p.set(id+3,99);}p.set(crate::PatternPad0+1,1);
 std::vector<uint8_t>beforePattern;p.saveExtraState(beforePattern);press(crate::PatternRoll);wait([&]{return p.getInt(crate::PatternPad0+8)==100;},"16 pad Dice");
 check(p.getInt(crate::PatternPad0+3)==99&&p.getInt(crate::PatternPad0+78)==100,"pattern locks protect only locked pad seeds");std::vector<uint8_t>afterPattern;p.saveExtraState(afterPattern);check(beforePattern==afterPattern,"pattern Dice preserves kit assignments and sample locks");
 p.set(65,16);std::this_thread::sleep_for(std::chrono::milliseconds(30));p.setNormalised(crate::PatternQA0,1);p.set(crate::PatternDivisionProxy,7);p.set(crate::PatternEnabledProxy,0);
 wait([&]{return p.getInt(crate::PatternPad0+77)==3&&p.getInt(crate::PatternPad0+79)==7&&!p.getBool(crate::PatternPad0+75);},"selected last pad proxies");check(true,"16-pad rule/division/on proxies route to selected pad");
 p.set(crate::PatternPad0+75,.00001f);p.set(crate::PatternPad0+76,.00001f);
 wait([&]{return p.get(crate::PatternEnabledProxy)==0&&p.get(crate::PatternLockProxy)==0;},"boolean proxy normalization");check(true,"tiny host boolean values normalize to exact OFF");
 p.set(crate::PatternLengthProxy,2);wait([&]{return p.getInt(crate::PatternLength0+15)==2;},"selected length routing");check(p.getInt(crate::PatternLength0)==0,"length edit does not change another pad");
 auto patternState=p.internalSaveState();p.set(crate::PatternMode,0);p.set(crate::PatternPad0+3,3);p.loadState(patternState.data(),patternState.size());wait([&]{return p.getInt(crate::PatternMode)==1&&p.getInt(crate::PatternPad0+3)==99;},"16 pad project recall");check(true,"pattern mode and pad seeds recall");check(p.getInt(crate::PatternLength0+15)==2,"individual lengths recall");
 p.set(crate::PatternMode,0);check(p.getInt(crate::PatternDivision)==3,"mode switch preserves four-part division");

 p.set(crate::PatternMode,1);p.set(crate::EditorPage,0);wait([&]{return p.getInt(65)==1;},"move editor to first page");p.set(crate::EditorPage,3);wait([&]{return p.getInt(65)==13;},"editor page selects visible lane");press(crate::EditorTap0+3*16+4);
 int address=crate::EditorData0+15*64+4;wait([&]{return p.getInt(65)==16&&p.getInt(address)>1;},"touch adds step to upper pad");check(true,"touch maps page four row four to pad16");press(crate::EditorTap0+3*16+4);check(p.getInt(address)==1,"second touch removes selected note");press(crate::EditorTap0+3*16+4);
 p.set(crate::EditorVelocity,40);p.set(crate::EditorNudge,-12);p.set(crate::EditorChance,24);p.set(crate::EditorRatchet,3);wait([&]{auto v=crate::unpackStep(uint32_t(p.getInt(address)));return v.on&&v.velocity==40&&v.nudge==-12&&v.chance==24&&v.ratchet==3;},"four Q-Link edits preserved together");check(true,"Q-Link edits velocity nudge chance and ratchet");
 p.set(crate::EditorRowLength0+3,2);wait([&]{return p.getInt(crate::PatternLength0+15)==2;},"row length routes");press(crate::EditorCopy);p.set(crate::PatternBar,1);std::this_thread::sleep_for(std::chrono::milliseconds(40));press(crate::EditorPaste);check(p.getInt(address+16)==p.getInt(address),"copy paste into another bar");press(crate::EditorClear);check(p.getInt(address+16)==1&&p.getInt(address)>1,"clear only selected lane bar");
 p.set(crate::EditorRowLock0+3,1);std::this_thread::sleep_for(std::chrono::milliseconds(30));press(crate::PatternRoll);check(p.getInt(address)>1,"locked lane manual edits survive Dice");p.set(crate::EditorRowLock0+3,0);std::this_thread::sleep_for(std::chrono::milliseconds(30));press(crate::PatternRoll);check(p.getInt(address)==0,"unlocked Dice regenerates manual lane");
 p.set(address,float(crate::packStep({true,77,-20,62,4})));std::this_thread::sleep_for(std::chrono::milliseconds(40));auto editedState=p.internalSaveState();p.set(address,1);p.loadState(editedState.data(),editedState.size());wait([&]{return crate::unpackStep(uint32_t(p.getInt(address))).velocity==77;},"edited phrase recall");check(p.getInt(crate::PatternLength0+15)==2,"edited phrase length recalls");

 p.set(65,9);wait([&]{return p.getBool(crate::SelectedAux)&&p.getInt(crate::EditorPage)==2;},"select percussion density");p.set(crate::PatternDensityProxy,35);p.set(crate::PatternRollProxy,70);p.set(crate::PatternDivisionProxy,9);wait([&]{return p.getInt(crate::PatternDensity0+16)==35&&p.getInt(crate::PatternDensity0+17)==70&&p.getInt(crate::PatternPad0+44)==9;},"manual lane controls route");check(p.getInt(crate::EditorBank)==2&&std::abs(p.getNormalised(crate::EditorBank)-2.f/3)<1e-6,"C bank shows correctly with four editor bank choices");
 p.set(crate::PatternTempo,64);press(crate::PatternRoll);check(p.getInt(crate::PatternDensity0+16)==35&&p.getInt(crate::PatternDensity0+17)==70&&p.getInt(crate::PatternPad0+44)==9,"Dice and slow BPM preserve explicit density roll division");auto densityState=p.internalSaveState();p.set(crate::PatternDensity0+16,0);p.loadState(densityState.data(),densityState.size());check(p.getInt(crate::PatternDensity0+16)==35&&p.getInt(crate::PatternDensity0+17)==70,"manual density and roll persist in host state");p.set(65,1);wait([&]{return !p.getBool(crate::SelectedAux);},"kick uses anchor controls");auto anchorDensity=p.get(crate::PatternDensity0);p.set(crate::PatternDensityProxy,3);check(p.get(crate::PatternDensity0)==anchorDensity,"auxiliary density knob does not edit kick");

 // Dice chooses the active instrumentation; anchors remain on, empty pads stay out.
 p.set(crate::PatternMode,1);for(int pad=0;pad<16;++pad){p.set(crate::PatternPad0+pad*5+1,0);p.set(crate::PatternPad0+pad*5,0);}std::this_thread::sleep_for(std::chrono::milliseconds(40));
 std::set<uint16_t>activeSets;for(int dice=0;dice<24;++dice){press(crate::PatternRoll);check(p.getBool(crate::PatternPad0)&&p.getBool(crate::PatternPad0+5),"Dice enables primary kick and snare");check(int(p.getBool(crate::PatternPad0+10))+int(p.getBool(crate::PatternPad0+30))==1,"Dice keeps one loaded timekeeper");std::vector<uint8_t>bytes;p.saveExtraState(bytes);std::istringstream input(std::string(bytes.begin(),bytes.end()));auto kit=crate::decodeKit(input);uint16_t active=0;for(int pad=0;pad<16;++pad)if(p.getBool(crate::PatternPad0+pad*5)){active|=uint16_t(1u<<pad);check(!kit.pads[pad].sample.empty()&&kit.pads[pad].role!=crate::Role::Loop,"random instrumentation excludes missing or loop samples");}check(__builtin_popcount(unsigned(active))<=5,"unlocked grooves use anchors keeper and at most two spices");activeSets.insert(active);}check(activeSets.size()>8,"Dice varies active instrumentation rather than fixed four pads");
 p.set(crate::PatternPad0+8*5,1);p.set(crate::PatternPad0+8*5+1,1);std::this_thread::sleep_for(std::chrono::milliseconds(50));auto heldSeed=p.getInt(crate::PatternPad0+8*5+3),heldMask=p.getInt(crate::PatternOwner0+8);for(int n=0;n<8;++n){press(crate::PatternRoll);check(p.getBool(crate::PatternPad0+8*5)&&p.getInt(crate::PatternPad0+8*5+3)==heldSeed&&p.getInt(crate::PatternOwner0+8)==heldMask,"locked active lane preserves enabled seed and ownership");}
 p.set(crate::PatternPad0+9*5,0);p.set(crate::PatternPad0+9*5+1,1);std::this_thread::sleep_for(std::chrono::milliseconds(40));press(crate::PatternRoll);check(!p.getBool(crate::PatternPad0+9*5),"locked disabled lane stays off");auto windowState=p.internalSaveState();p.set(crate::PatternOwner0+8,0);p.loadState(windowState.data(),windowState.size());check(p.getInt(crate::PatternOwner0+8)==heldMask,"locked ownership survives project recall");
 std::cout<<checks<<" workspace checks passed\n";crate::fs::remove_all(root);return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<" (fixture "<<root<<")\n";crate::fs::remove_all(root);return 1;}}
