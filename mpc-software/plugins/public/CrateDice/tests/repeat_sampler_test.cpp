#include "../src/CrateDice.cpp"
#include <iostream>
static void w16(std::ofstream&f,uint16_t n){f.put(char(n));f.put(char(n>>8));}static void w32(std::ofstream&f,uint32_t n){w16(f,uint16_t(n));w16(f,uint16_t(n>>16));}
int main(){auto dir=crate::fs::temp_directory_path()/("crate-repeat-audio-"+std::to_string(std::random_device{}()));crate::fs::create_directories(dir);int checks=0;
 try{auto file=dir/"pulse.wav";{std::ofstream f(file,std::ios::binary);f<<"RIFF";w32(f,36+2048);f<<"WAVEfmt ";w32(f,16);w16(f,1);w16(f,1);w32(f,44100);w32(f,88200);w16(f,2);w16(f,16);f<<"data";w32(f,2048);for(int i=0;i<1024;++i)w16(f,12000);}
 auto kit=crate::emptyKit();for(auto&pad:kit.pads)pad.sample=file;crate::saveKit(kit,dir/"Pulse.cdkit");setenv("CRATE_DICE_KIT",(dir/"Pulse.cdkit").c_str(),1);
 auto check=[&](bool ok,const char*msg){if(!ok)throw std::runtime_error(msg);++checks;};
 for(double sr:{44100.,48000.,96000.})for(int division:{6,7,8}){
  CrateDice p;p.internalSetSampleRate(sr);p.internalSetBlockSize(512);p.internalResume();p.set(crate::RepeatEnabled,1);p.set(crate::RepeatRate,float(division));p.set(crate::RepeatAccent,0);p.set(crate::RepeatHumanize,0);const double period=crate::repeatBeats(division)*sr*.5;const int off=int(std::ceil(period*2))+113,total=int(period*4)+2048;int cursor=0,block=0;bool previous=false;std::vector<int> starts;
  while(cursor<total){static constexpr int sizes[]={32,257,96,511};const int count=std::min(sizes[block++%4],total-cursor);std::array<float,512> l{},r{};float*outputs[]={l.data(),r.data()};std::array<mpc::MidiEvent,2> events;int n=0;if(cursor<=13&&13<cursor+count)events[size_t(n++)]=mpc::MidiEvent::noteOn(0,36,100,13-cursor);if(cursor<=off&&off<cursor+count)events[size_t(n++)]=mpc::MidiEvent::noteOff(0,36,off-cursor);
   mpc::ProcessContext c;c.outputs=outputs;c.numOutputs=2;c.numFrames=count;c.sampleRate=sr;c.transport.bpm=120;c.transport.tempoValid=true;c.midi=events.data();c.numMidiEvents=n;p.process(c);
   for(int i=0;i<count;++i){check(std::isfinite(l[size_t(i)])&&std::isfinite(r[size_t(i)]),"finite repeated audio");const bool audible=std::abs(l[size_t(i)])>1.e-7f;if(audible&&!previous)starts.push_back(cursor+i);previous=audible;}cursor+=count;
  }
  check(starts.size()==3,"initial note plus exactly two held repeats; no hits after release");for(int i=0;i<3;++i)check(std::abs(starts[size_t(i)]-(14+int(std::ceil(period*i))))<=1,"sample offset and sync survive variable blocks/rates");
 }
 std::cout<<checks<<" repeat sampler assertions across9 rate/division cases passed\n";crate::fs::remove_all(dir);return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';crate::fs::remove_all(dir);return 1;}}
