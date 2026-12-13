#define ION_TEST
#include "../src/IONDRUM.cpp"
#include <cassert>
#include <iostream>
int main(){
 std::array<float,2049>sine;for(int i=0;i<=2048;++i)sine[i]=std::sin(i*mpc::dsp::kTwoPi/2048);
 for(int rolePad:{0,8,12,13}){auto r=ion::initial(rolePad);std::array<double,3>energy{};std::array<float,3>signature{};
  for(int m=0;m<3;++m){ion::Voice v;v.start(ion::compile(r,44100,m),.8f,44100);for(int f=0;f<44100;++f){float y=v.next(sine);assert(std::isfinite(y)&&std::fabs(y)<=1.01f);energy[m]+=y*y;if(f==777)signature[m]=y;}assert(energy[m]>.00001);}
  assert(std::fabs(energy[0]-energy[1])>.00001&&std::fabs(energy[0]-energy[2])>.00001);
 }
 auto p=std::make_unique<IONDRUM>();p->set(IONDRUM::MaterialEdit,1);assert(p->getInt(IONDRUM::MaterialBase)==1);p->set(IONDRUM::Selected,12);p->set(IONDRUM::MaterialEdit,2);p->randomize(-1);assert(p->getInt(IONDRUM::MaterialBase)==1&&p->getInt(IONDRUM::MaterialBase+12)==2);
 p->set(IONDRUM::Selected,0);p->set(IONDRUM::at(0,ion::Noise),0);p->prepare(44100,256);ion::Raw raw;for(int f=0;f<ion::Stride;++f)raw[f]=p->get(IONDRUM::at(0,f));auto rendered=ion::renderPad(raw,127,-6,true,1);
 for(int block=0;block<24;++block){float l[256]{},r[256]{};float*o[]={l,r};auto note=mpc::MidiEvent::noteOn(0,24,127);mpc::ProcessContext c;c.outputs=o;c.numOutputs=2;c.numFrames=256;c.midi=block==0?&note:nullptr;c.numMidiEvents=block==0?1:0;p->process(c);for(int i=0;i<256;++i){int f=block*256+i;assert(std::fabs(l[i]-rendered.left[f])<1e-6);}}
 p->set(IONDRUM::SelectedOp,4);p->set(IONDRUM::OpBase+ion::Enabled,1);assert(p->getBool(IONDRUM::OpEnabledView+4));p->set(IONDRUM::OpBase+ion::Enabled,0);assert(!p->getBool(IONDRUM::OpEnabledView+4));
 auto saved=p->internalSaveState();p->beginRestore();p->internalLoadState(saved.data(),saved.size());p->endRestore();assert(saved==p->internalSaveState());
 std::cout<<"PASS distinct material models, finite decay, proxy/canonical mapping, Dice model preservation, Rubber live/export parity, state\n";
}
