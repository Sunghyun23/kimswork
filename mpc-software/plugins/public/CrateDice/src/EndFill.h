// Original bounded end-of-cycle fill generator. Worker only. MIT.
#pragma once
#include "PadPattern.h"
namespace crate {
struct EndFillSettings {int length=0,amount=0,target=2;uint32_t seed=1;};
inline bool fillAux(Role r){return r==Role::ClosedHat||r==Role::OpenHat||r==Role::Hat||r==Role::Perc||r==Role::Tom||r==Role::Clap||r==Role::Snap||r==Role::Ride;}
// Replace eligible target attacks only. Kicks, locked lanes and the cycle length stay intact.
inline int applyEndFill(PerformancePattern&p,const EndFillSettings&s,const std::array<Role,16>&roles,uint16_t eligible){
 if(s.length<=0||p.bars<1)return 0;
 std::array<int,16>pads{};int count=0;uint16_t targets=0;
 for(int i=0;i<16;++i){bool snare=roles[i]==Role::Snare,aux=fillAux(roles[i]);if((eligible&(1u<<i))&&((s.target!=1&&snare)||(s.target!=0&&aux))){pads[count++]=i;targets|=uint16_t(1u<<i);}}
 if(!count)return 0;
 const double length=s.length==1?.5:s.length==2?1.:2.,end=p.bars*4.,start=end-length;
 int kept=0;for(int i=0;i<p.count;++i){const auto&h=p.hits[i];if(h.beat<start||h.beat>=end||!(targets&(1u<<h.lane)))p.hits[kept++]=h;}p.count=kept;
 const int slots=int(length*8),amount=std::clamp(s.amount,0,2);const int desired=std::min(slots,amount==0?(length>1?3:2):amount==1?(length>1?6:length<1?3:4):(length>1?10:slots));
 std::array<int,16>points{};points[0]=0;points[1]=slots-1;uint32_t rng=s.seed;std::array<int,14>middle{};for(int i=0;i<slots-2;++i)middle[i]=i+1;
 for(int i=slots-3;i>0;--i)std::swap(middle[i],middle[patternDraw(rng)%uint32_t(i+1)]);
 for(int i=2;i<desired;++i)points[i]=middle[i-2];std::sort(points.begin(),points.begin()+desired);
 int previous=-1,added=0;for(int i=0;i<desired&&p.count<int(p.hits.size());++i){int choice=int(patternDraw(rng)%uint32_t(count));if(count>1&&pads[choice]==previous)choice=(choice+1)%count;int pad=pads[choice];previous=pad;
  double beat=start+points[i]*.125;float velocity=(i==0?94:i==desired-1?105:i%2?49:73)+float(int(patternDraw(rng)%15)-7);PatternHit h{beat,pad,std::clamp(velocity/127.f,.15f,1.f)};
  int bar=int(beat/4),step=int(std::fmod(beat,4.)*4+1.e-8);h.gridBar=uint8_t(bar);h.key=uint16_t(pad*64+(bar%4)*16+step+((i%8)<<10));p.hits[p.count++]=h;++added;
 }
 std::sort(p.hits.begin(),p.hits.begin()+p.count,[](const auto&a,const auto&b){return a.beat<b.beat;});return added;
}
}
