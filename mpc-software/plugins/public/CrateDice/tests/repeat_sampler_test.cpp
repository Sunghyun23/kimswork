#include "../src/CrateDice.cpp"
#include <iostream>
static void w16(std::ofstream&f,uint16_t n){f.put(char(n));f.put(char(n>>8));}static void w32(std::ofstream&f,uint32_t n){w16(f,uint16_t(n));w16(f,uint16_t(n>>16));}
int main(){auto dir=crate::fs::temp_directory_path()/("crate-repeat-audio-"+std::to_string(std::random_device{}()));crate::fs::create_directories(dir);int checks=0;
 try{auto file=dir/"pulse.wav";{std::ofstream f(file,std::ios::binary);f<<"RIFF";w32(f,36+2048);f<<"WAVEfmt ";w32(f,16);w16(f,1);w16(f,1);w32(f,44100);w32(f,88200);w16(f,2);w16(f,16);f<<"data";w32(f,2048);for(int i=0;i<1024;++i)w16(f,12000);}
 auto kit=crate::emptyKit();for(auto&pad:kit.pads)pad.sample=file;crate::saveKit(kit,dir/"Pulse.cdkit");setenv("CRATE_DICE_KIT",(dir/"Pulse.cdkit").c_str(),1);
 auto check=[&](bool ok,const char*msg){if(!ok)throw std::runtime_error(msg);++checks;};
 for(double sr:{44100.,48000.,96000.})for(int division:{6,7,8}){
  CrateDice p;p.internalSetSampleRate(sr);p.internalSetBlockSize(512);p.internalResume();p.set(crate::RepeatEnabled,1);p.set(crate::RepeatRate,float(division));p.set(crate::RepeatAccent,0);p.set(crate::RepeatHumanize,0);const double period=crate::repeatBeats(division)*sr*.5;const int off=int(std::ceil(period*2))+113,total=int(period*4)+2048;int cursor=0,block=0;bool previous=false;std::vector<int> starts;
  while(cursor<total){static constexpr int sizes[]={32,257,96,511};const int count=std::min(sizes[block++%4],total-cursor);std::array<float,512> l{},r{};float*outputs[]={l.data(),r.data()};std::array<mpc::MidiEvent,2> events;int n=0;if(cursor<=13&&13<cursor+count)events[size_t(n++)]=mpc::MidiEvent::noteOn(0,24,100,13-cursor);if(cursor<=off&&off<cursor+count)events[size_t(n++)]=mpc::MidiEvent::noteOff(0,24,off-cursor);
   mpc::ProcessContext c;c.outputs=outputs;c.numOutputs=2;c.numFrames=count;c.sampleRate=sr;c.transport.bpm=120;c.transport.tempoValid=true;c.midi=events.data();c.numMidiEvents=n;p.process(c);
   for(int i=0;i<count;++i){check(std::isfinite(l[size_t(i)])&&std::isfinite(r[size_t(i)]),"finite repeated audio");const bool audible=std::abs(l[size_t(i)])>1.e-7f;if(audible&&!previous)starts.push_back(cursor+i);previous=audible;}cursor+=count;
  }
  check(starts.size()==3,"initial note plus exactly two held repeats; no hits after release");for(int i=0;i<3;++i)check(std::abs(starts[size_t(i)]-(14+int(std::ceil(period*i))))<=1,"sample offset and sync survive variable blocks/rates");
 }
 // A1 repeats while A2 stays one-shot. Activity follows actual note input.
 {CrateDice p;p.internalSetSampleRate(44100);p.internalSetBlockSize(512);p.internalResume();p.set(crate::PadRepeat0,1);p.set(crate::PadRepeat0+1,6);p.set(crate::PadRepeat0+5,0);
  auto render=[&](int note){std::vector<int> starts;bool previous=false;int cursor=0;while(cursor<18000){int count=std::min(257,18000-cursor);std::array<float,512>l{},r{};float*out[]={l.data(),r.data()};auto event=mpc::MidiEvent::noteOn(0,note,100);mpc::ProcessContext c;c.outputs=out;c.numOutputs=2;c.numFrames=count;c.sampleRate=44100;c.transport.bpm=120;c.midi=&event;c.numMidiEvents=cursor==0?1:0;p.process(c);for(int i=0;i<count;++i){bool on=std::abs(l[i])>1.e-7f;if(on&&!previous)starts.push_back(cursor+i);previous=on;}cursor+=count;}return starts;};
  auto one=render(24);check(one.size()==4,"A1 initial plus three repeats");p.reset();auto two=render(26);check(two.size()==1,"A2 remains one-shot while A1 repeat is on");
  std::this_thread::sleep_for(std::chrono::milliseconds(25));check(p.getBool(crate::Activity0+1),"MIDI pad strike reaches UI activity");std::this_thread::sleep_for(std::chrono::milliseconds(180));check(!p.getBool(crate::Activity0+1),"activity clears after strike");
  p.set(65,2);std::this_thread::sleep_for(std::chrono::milliseconds(30));check(!p.getBool(crate::RepeatEnabled),"selected A2 proxy is off");p.set(crate::RepeatEnabled,1);p.set(crate::RepeatRate,3);p.set(65,1);std::this_thread::sleep_for(std::chrono::milliseconds(30));check(p.getInt(crate::RepeatRate)==6&&p.getBool(crate::RepeatEnabled),"A1 keeps its own repeat rate");
  std::vector<uint8_t>bytes;p.saveExtraState(bytes);std::istringstream stream(std::string(bytes.begin(),bytes.end()));auto saved=CrateDice::decodeStateKit(std::string(std::istreambuf_iterator<char>(stream),{}));check(saved.pads[0].repeat&&saved.pads[0].repeatRate==6&&saved.pads[1].repeat&&saved.pads[1].repeatRate==3,"kit saves individual repeat settings");
 }
 // Preview: two sparse kick hits per bar, no duplicate or dropped boundary hits.
 {CrateDice p;p.internalSetSampleRate(44100);p.internalSetBlockSize(512);p.internalResume();p.set(crate::PatternMode,0);p.set(crate::PatternRule0,1);for(int i=1;i<4;++i)p.set(crate::PatternRule0+i,0);p.set(crate::PatternSwing,0);p.set(crate::PatternTempo,120);p.set(crate::PatternFollow,0);p.set(crate::PatternPreview,1);p.set(crate::PatternRoll,1);p.beginHostSave();p.endHostSave();
  int cursor=0,block=0;bool previous=false;std::vector<int> starts;while(cursor<176400){int count=std::min(block++%2?257:511,176400-cursor);std::array<float,512>l{},r{};float*out[]={l.data(),r.data()};mpc::ProcessContext c;c.outputs=out;c.numOutputs=2;c.numFrames=count;c.sampleRate=44100;p.process(c);for(int i=0;i<count;++i){bool on=std::abs(l[i])>1.e-7f;if(on&&!previous)starts.push_back(cursor+i);previous=on;}cursor+=count;}
  check(starts.size()==4,"one-bar pattern repeats exactly twice");check(starts[2]-starts[0]==88200&&starts[3]-starts[1]==88200,"pattern timing survives variable blocks");p.set(crate::PatternPreview,0);check(p.getInt(crate::PatternSeed)==2,"preview does not change phrase seed after explicit Roll");
 }
 std::cout<<checks<<" repeat sampler assertions across9 rate/division cases passed\n";crate::fs::remove_all(dir);return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';crate::fs::remove_all(dir);return 1;}}
