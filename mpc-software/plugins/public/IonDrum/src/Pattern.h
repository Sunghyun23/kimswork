// Original bounded generator: worker builds; audio consumes atomic snapshots.
#pragma once
#include "FMEngine.h"
#include <atomic>
#include <vector>
namespace ion {
constexpr int PatternSteps=128;
struct PatternSettings {
 int bars=1,style=0,division=1;float velocityVariation=12,velocity=90,accent=22;
 std::array<float,4>density{{45,35,50,25}};std::array<int,16>roles{};std::array<uint32_t,16>seeds{};
};
struct PatternData {
 int bars=1;std::array<uint8_t,16*PatternSteps>velocity{};
 bool operator==(const PatternData&o)const{return bars==o.bars&&velocity==o.velocity;}
};
inline PatternData generatePattern(const PatternSettings&s){
 PatternData out;out.bars=std::clamp(s.bars,1,4);std::array<int,16>lane{};
 int kick=-1,snare=-1;for(int p=0;p<16;++p){if(s.roles[p]==0&&kick<0)kick=p;if(s.roles[p]==1&&snare<0)snare=p;}
 for(int p=0;p<16;++p){int role=std::clamp(s.roles[p],0,12),group=role==0?0:(role==1||role==7||role==8?1:(role>=2&&role<=5?2:3));lane[p]=group;
  mpc::dsp::Xorshift32 rng{s.seeds[p]+uint32_t(p+1)*7919u};float density=std::clamp(s.density[group],0.f,100.f)/100;
  for(int step=0;step<out.bars*32;++step){int t=step%32;bool anchor=(p==kick&&t==0)||(p==snare&&(s.style==1?t==16:(t==8||t==24)));bool play=anchor,candidate=false;float probability=0;
   if(group==0){candidate=(t%4==0&&t!=8&&t!=24);probability=.52f*density;if(s.style==2&&t%2==0)candidate=t!=8&&t!=24;}
   else if(group==1){candidate=t%4==2;probability=.14f*density;if(p!=snare)probability*=.4f;}
   else if(group==2){int spacing=s.division==0?8:(s.division==1?4:(s.division==2?2:1));candidate=t%spacing==0;probability=density*(role==2?.96f:(role==3?.22f:.10f));}
   else{candidate=s.style==2||t%2==0;probability=.24f*density;}
   if(group==2&&role==3&&t%16!=12)candidate=false;
   if(group==2&&role==2&&t%16==12)candidate=false;
   if(group==3&&(t/2)%6!=p%6)candidate=false;
   if(candidate&&rng.nextFloat()<probability)play=true;
   if(play){float strong=t%8==0?1:(t%4==0?.70f:(t%2==0?.38f:.18f));int i=p*PatternSteps+step;
    out.velocity[i]=uint8_t(std::clamp(int(s.velocity-s.accent*(1-strong)+(rng.nextFloat()-.5f)*s.velocityVariation),20,120));
    rng.next(); // Preserve the random stream of previously saved pattern seeds.
   }
  }
 }
 return out;
}
struct AtomicPattern {
 std::atomic<unsigned>revision{0};std::atomic<int>bars{1};std::array<std::atomic<uint8_t>,16*PatternSteps>velocity{};
 void publish(const PatternData&d){revision.fetch_add(1);bars.store(d.bars);for(int i=0;i<16*PatternSteps;++i){velocity[i].store(d.velocity[i]);}revision.fetch_add(1,std::memory_order_release);}
 bool read(PatternData&out,unsigned&last)const{unsigned r=revision.load(std::memory_order_acquire);if((r&1)||r==last)return false;PatternData d;d.bars=bars.load();for(int i=0;i<16*PatternSteps;++i){d.velocity[i]=velocity[i].load();}if(revision.load(std::memory_order_acquire)!=r)return false;out=d;last=r;return true;}
};
inline double patternBeat(int step,float swing){
 // Move the offbeat eighth note and subdivide both halves evenly.
 // This leaves downbeats fixed and preserves the order of 1/32 hits.
 int within=step%8;
 double delay=std::clamp(swing,0.f,65.f)*.0025;
 return step*.125+delay*(within<=4?within:8-within)*.25;
}
inline std::vector<uint8_t> patternMidi(const PatternData&d,float swing,double bpm,int noteBase=36){
 struct Event{int tick,note,velocity;bool on;};std::vector<Event>events;
 for(int p=0;p<16;++p)for(int s=0;s<d.bars*32;++s){int i=p*PatternSteps+s;if(d.velocity[i]){int tick=std::clamp(int(std::llround(patternBeat(s,swing)*960)),0,d.bars*3840-2);events.push_back({tick,noteBase+p,d.velocity[i],true});events.push_back({std::min(tick+60,d.bars*3840-1),noteBase+p,0,false});}}
 std::sort(events.begin(),events.end(),[](const Event&a,const Event&b){if(a.tick!=b.tick)return a.tick<b.tick;if(a.on!=b.on)return !a.on;return a.note<b.note;});
 std::vector<uint8_t>track;auto vlq=[&](int n){uint8_t b[5];int k=0;b[k++]=n&127;while((n>>=7))b[k++]=(n&127)|128;while(k)track.push_back(b[--k]);};
 int us=int(60000000/std::clamp(bpm,30.,240.));track.insert(track.end(),{0,255,81,3,uint8_t(us>>16),uint8_t(us>>8),uint8_t(us),0,255,88,4,4,2,24,8});int prev=0;
 for(auto&e:events){vlq(e.tick-prev);prev=e.tick;track.insert(track.end(),{uint8_t(e.on?0x99:0x89),uint8_t(e.note),uint8_t(e.velocity)});}vlq(d.bars*3840-prev);track.insert(track.end(),{255,47,0});
 std::vector<uint8_t>out={'M','T','h','d',0,0,0,6,0,0,0,1,3,192,'M','T','r','k'};uint32_t n=uint32_t(track.size());for(int shift:{24,16,8,0})out.push_back(uint8_t(n>>shift));out.insert(out.end(),track.begin(),track.end());return out;
}
}
