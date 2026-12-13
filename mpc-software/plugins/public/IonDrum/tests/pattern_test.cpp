#define ION_TEST
#include "../src/IONDRUM.cpp"
#include <cassert>
#include <iostream>
#include <fstream>
int main(){
 ion::PatternSettings s;for(int p=0;p<16;++p){s.roles[p]=int(ion::initial(p)[29]);s.seeds[p]=7919*(p+1);}s.bars=4;
 for(int step=0;step<128;++step){
  assert(ion::patternBeat(step,0)==step/8.);
  assert(ion::patternBeat(step+1,65)>ion::patternBeat(step,65));
  if(step%8==0)assert(ion::patternBeat(step,65)==step/8.);
 }
 auto a=ion::generatePattern(s);assert(a==ion::generatePattern(s));
 for(int bar=0;bar<4;++bar){assert(a.velocity[bar*32]>0);assert(a.velocity[ion::PatternSteps+bar*32+8]>0);assert(a.velocity[ion::PatternSteps+bar*32+24]>0);}
 for(int t=0;t<128;++t)assert(!(a.velocity[4*128+t]&&a.velocity[5*128+t]));
 for(int seed=1;seed<500;++seed){s.seeds[4]=seed;auto b=ion::generatePattern(s);for(int p=0;p<16;++p)for(int t=0;t<128;++t){int i=p*128+t;assert(b.velocity[i]<=120);if(p!=4)assert(a.velocity[i]==b.velocity[i]);}}
 ion::AtomicPattern pub;unsigned revision=0;ion::PatternData out;pub.publish(a);assert(pub.read(out,revision)&&out==a);assert(!pub.read(out,revision));
 auto bytes=ion::patternMidi(a,25,130);assert(bytes.size()>100&&bytes[0]=='M'&&bytes[8]==0&&bytes[11]==1);std::ofstream midi("/tmp/ion-pattern-test.mid",std::ios::binary);midi.write((char*)bytes.data(),bytes.size());
 auto p=std::make_unique<IONDRUM>();p->prepare(44100,512);p->startWorker();std::this_thread::sleep_for(std::chrono::milliseconds(20));
 auto initial=p->defaults();p->set(IONDRUM::PLocks,1);p->set(IONDRUM::PRoll,1);std::this_thread::sleep_for(std::chrono::milliseconds(20));assert(p->get(IONDRUM::PSeeds)==initial[IONDRUM::PSeeds]);assert(p->get(IONDRUM::PSeeds+1)!=initial[IONDRUM::PSeeds+1]);
 p->set(IONDRUM::PUndo,1);std::this_thread::sleep_for(std::chrono::milliseconds(20));for(int n=0;n<16;++n)assert(p->get(IONDRUM::PSeeds+n)==initial[IONDRUM::PSeeds+n]);
 p->set(IONDRUM::PView,1);std::this_thread::sleep_for(std::chrono::milliseconds(10));p->set(IONDRUM::PControls+4,.71f);assert(std::abs(p->get(IONDRUM::PKick)-71)<.01);for(int i=IONDRUM::DataBase;i<IONDRUM::ExportBase;++i)assert(p->get(i)==initial[i]);
 p->set(IONDRUM::PPreview,1);float peak=0;float left[512]{},right[512]{};float*audio[]={left,right};mpc::ProcessContext c;c.outputs=audio;c.numOutputs=2;c.numFrames=512;
 for(int b=0;b<600;++b){p->process(c);for(float v:left){assert(std::isfinite(v));peak=std::max(peak,std::fabs(v));}}assert(peak>.001f);
 auto state=p->internalSaveState();p->beginRestore();assert(p->internalLoadState(state.data(),state.size()));p->endRestore();assert(state==p->internalSaveState());
 std::cout<<"PASS deterministic generation, anchors, independent pad seeds, hat choke, MIDI, locks, undo, sound preservation, live playback, recall\n";
}
