// Regress the former 50KB nested render stack and dense live knob updates.
#include "../src/CrateDice.cpp"
#include <iostream>
struct RenderTest {CrateDice* plugin;int checks=0;bool failed=false;};
static void* runRender(void* pointer){auto&test=*static_cast<RenderTest*>(pointer);auto&p=*test.plugin;std::array<float,512>left{},right{};float*out[]={left.data(),right.data()};mpc::ProcessContext c;c.outputs=out;c.numOutputs=2;c.sampleRate=44100;c.transport.bpm=64;c.transport.tempoValid=true;
 for(int block=0;block<1200;++block){c.numFrames=std::array<int,4>{{32,96,257,511}}[block%4];
  // These are real external parameter edits, not private generator inputs.
  int pad=block%16;p.set(crate::PatternPad0+pad*5+4,float(block%15));p.set(crate::PatternDensity0+pad*2,float(block%101));p.set(crate::PatternDensity0+pad*2+1,float((block*7)%101));p.set(crate::PatternLength0+pad,float(block%3));p.set(crate::PatternMode,float(block%2));p.set(crate::PatternTempo,float(40+block%201));p.set(crate::PatternSwing,float(block%66));
  auto note=mpc::MidiEvent::noteOn(0,crate::noteForPad(pad,0),100,13);c.midi=&note;c.numMidiEvents=1;p.process(c);
  for(int frame=0;frame<c.numFrames;++frame){if(!std::isfinite(left[frame])||!std::isfinite(right[frame])||std::abs(left[frame])>1||std::abs(right[frame])>1)test.failed=true;++test.checks;}
  // Reuse the cache, then force host-style reset and regeneration periodically.
  c.numMidiEvents=0;p.process(c);if(block%31==0)p.reset();
 }return nullptr;}
int main(){auto root=crate::fs::temp_directory_path()/("crate-stack-"+std::to_string(std::random_device{}()));crate::fs::create_directories(root);setenv("CRATE_DICE_METADATA","1",1);setenv("MPC_PLUGIN_FOLDER",root.c_str(),1);unsetenv("CRATE_DICE_KIT");
 try{auto wav=root/"pulse.wav";{std::ofstream f(wav,std::ios::binary);auto word=[&](uint32_t value,int bytes){for(int i=0;i<bytes;++i)f.put(char(value>>(i*8)));};f<<"RIFF";word(36+2048,4);f<<"WAVEfmt ";word(16,4);word(1,2);word(1,2);word(44100,4);word(88200,4);word(2,2);word(16,2);f<<"data";word(2048,4);for(int i=0;i<1024;++i)word(12000,2);}auto kit=crate::emptyKit();for(auto&pad:kit.pads)pad.sample=wav;crate::saveKit(kit,root/"Kit.cdkit");setenv("CRATE_DICE_KIT",(root/"Kit.cdkit").c_str(),1);
 auto plugin=std::make_unique<CrateDice>();plugin->internalSetSampleRate(44100);plugin->internalSetBlockSize(512);plugin->internalResume();plugin->set(crate::PatternPreview,1);for(int pad=0;pad<16;++pad){plugin->set(crate::PatternPad0+pad*5,1);plugin->set(crate::PatternPad0+pad*5+2,3);plugin->set(crate::PatternLength0+pad,2);for(int step=0;step<64;++step)plugin->set(crate::EditorData0+pad*64+step,float(crate::packStep({true,100,0,100,5})));}
 RenderTest test{plugin.get()};pthread_attr_t attr;pthread_attr_init(&attr);if(pthread_attr_setstacksize(&attr,32768))throw std::runtime_error("cannot set32KiB stack");pthread_t thread;int error=pthread_create(&thread,&attr,runRender,&test);pthread_attr_destroy(&attr);if(error)throw std::runtime_error("cannot create render thread");pthread_join(thread,nullptr);if(test.failed)throw std::runtime_error("non-finite or unbounded audio");std::cout<<"32KiB render stack: "<<test.checks<<" finite samples;1200 live-edit blocks and1200 cached blocks passed\n";crate::fs::remove_all(root);return 0;}catch(const std::exception&e){std::cerr<<e.what()<<'\n';crate::fs::remove_all(root);return 1;}}
