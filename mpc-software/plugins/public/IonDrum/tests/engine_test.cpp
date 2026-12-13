#define ION_TEST
#include "../src/IONDRUM.cpp"
#include <cassert>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <new>
static thread_local bool audioGuard=false;
static std::atomic<unsigned>allocations{0};
void*operator new(std::size_t n){if(audioGuard)++allocations;if(void*p=std::malloc(n))return p;throw std::bad_alloc();}
void operator delete(void*p)noexcept{std::free(p);}
void*operator new[](std::size_t n){return ::operator new(n);}
void operator delete[](void*p)noexcept{std::free(p);}
static void block(IONDRUM&p,int frames,const mpc::MidiEvent*events=nullptr,int count=0,float*peak=nullptr){
 float l[512]{},r[512]{};float*out[]={l,r};mpc::ProcessContext c;c.outputs=out;c.numOutputs=2;c.numFrames=frames;c.midi=events;c.numMidiEvents=count;
 audioGuard=true;p.process(c);audioGuard=false;
 for(int i=0;i<frames;++i){assert(std::isfinite(l[i])&&std::isfinite(r[i]));assert(std::fabs(l[i])<=1.001f&&std::fabs(r[i])<=1.001f);if(peak)*peak=std::max(*peak,std::max(std::fabs(l[i]),std::fabs(r[i])));}
}
int main(){
 auto p=std::make_unique<IONDRUM>();p->prepare(44100,512);
 assert(p->numParams()==IONDRUM::Total);assert(p->param(0).id=="master");
 // All C-major notes and independent chromatic map address all pads exactly once.
 int notes[]={24,26,28,29,31,33,35,36,38,40,41,43,45,47,48,50};for(int i=0;i<16;++i){assert(IONDRUM::notePad(notes[i])==i);assert(IONDRUM::notePad(72+i)==i);}assert(IONDRUM::notePad(23)==-1);
 // Selected editor proxies modify only that pad/operator; changing selection never overwrites sound.
 p->set(IONDRUM::Selected,5);float old=p->get(IONDRUM::at(0,ion::Tone));p->set(IONDRUM::MacroBase+ion::Tone,71);assert(p->get(IONDRUM::at(5,ion::Tone))==71);assert(p->get(IONDRUM::at(0,ion::Tone))==old);
 p->set(IONDRUM::SelectedOp,4);p->set(IONDRUM::OpBase+ion::Ratio,3.5f);assert(std::fabs(p->get(IONDRUM::at(5,ion::op(4,ion::Ratio)))-3.5f)<.0001f);
 p->set(IONDRUM::Selected,0);p->set(IONDRUM::Selected,5);assert(p->get(IONDRUM::MacroBase+ion::Tone)==71);
 // Independent pad, macro and operator locks; mix/role unchanged by every randomization.
 p->set(IONDRUM::at(2,28),1);p->set(IONDRUM::at(0,16+ion::Tone),1);p->set(IONDRUM::at(1,ion::opLock(2,ion::Ratio)),1);
 auto before=p->defaults();p->randomize(-1);auto after=p->defaults();int changed=0;
 for(int pad=0;pad<16;++pad){for(int f=12;f<=29;++f)assert(before[IONDRUM::at(pad,f)]==after[IONDRUM::at(pad,f)]);for(int f=0;f<ion::Stride;++f){int i=IONDRUM::at(pad,f);if(pad==2)assert(before[i]==after[i]);if(before[i]!=after[i])++changed;}}
 assert(changed>100);assert(before[IONDRUM::at(0,ion::Tone)]==after[IONDRUM::at(0,ion::Tone)]);assert(before[IONDRUM::at(1,ion::op(2,ion::Ratio))]==after[IONDRUM::at(1,ion::op(2,ion::Ratio))]);
 // Undo restores its changes; deliberate later edits survive undo.
 p->undo();for(int i=IONDRUM::DataBase;i<p->numParams();++i)assert(std::fabs(p->get(i)-before[i])<.002f);
 p->randomize(0);p->set(IONDRUM::at(0,ion::Pitch),17);p->undo();assert(std::fabs(p->get(IONDRUM::at(0,ion::Pitch))-17)<.001f);
 // Repeated candidate generation and dense six-operator audio; no allocation in process.
 float maxPeak=0;auto start=std::chrono::steady_clock::now();
 for(int seed=0;seed<160;++seed){for(int pad=0;pad<16;++pad)p->set(IONDRUM::MaterialBase+pad,float(seed%3));p->randomize(-1);for(int pad=0;pad<16;++pad)p->refresh(pad);
  mpc::MidiEvent ev[16];for(int pad=0;pad<16;++pad)ev[pad]=mpc::MidiEvent::noteOn(0,notes[pad],48+(pad*5)%80,pad);
  for(int b=0;b<20;++b)block(*p,b%2?512:32,b==0?ev:nullptr,b==0?16:0,&maxPeak);
 }
 assert(maxPeak>.02f);assert(allocations.load()==0);
 auto stop=std::chrono::steady_clock::now();std::cout<<"160 dense Dice/audio cycles: "<<std::chrono::duration<double>(stop-start).count()<<"s, peak "<<maxPeak<<", realtime allocations "<<allocations<<"\n";
 // Each factory pad produces an audible one-shot; velocity affects level.
 p->beginRestore();p->setProgram(0);p->endRestore();p->prepare(44100,512);
 for(int pad=0;pad<16;++pad){p->reset();float peak=0;auto ev=mpc::MidiEvent::noteOn(0,notes[pad],105);for(int b=0;b<40;++b)block(*p,512,b==0?&ev:nullptr,b==0?1:0,&peak);assert(peak>.0005f);}
 float low=0,high=0;auto ev=mpc::MidiEvent::noteOn(0,24,35);p->reset();for(int b=0;b<20;++b)block(*p,512,b==0?&ev:nullptr,b==0?1:0,&low);ev=mpc::MidiEvent::noteOn(0,24,120);p->reset();for(int b=0;b<20;++b)block(*p,512,b==0?&ev:nullptr,b==0?1:0,&high);assert(high>low*1.5f);
 // Host-style state load suppresses Dice/preview command replay and proxy overwrite.
 p->set(IONDRUM::Selected,7);auto state=p->internalSaveState();p->randomize(-1);p->beginRestore();assert(p->internalLoadState(state.data(),state.size()));p->endRestore();assert(state==p->internalSaveState());
 p->reset();for(int b=0;b<64;++b)block(*p,128);
 p->startWorker();
 // Worker stress: coalesced requests while the audio callback continues.
 for(int i=0;i<300;++i){p->set(IONDRUM::DiceKit,float(i%2));p->set(IONDRUM::Selected,float(i%16));auto ev2=mpc::MidiEvent::noteOn(0,notes[i%16],96);block(*p,128,&ev2,1);}
 assert(allocations.load()==0);std::cout<<"PASS mapping, editor, scopes, locks, undo, velocity, finite output, state and worker stress\n";
}
