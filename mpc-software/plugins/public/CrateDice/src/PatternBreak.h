// Deterministic musical gaps. Construction/filtering is worker-side only. MIT.
#pragma once
#include "PadPattern.h"
namespace crate {
struct BreakPlan {
 std::array<uint16_t,12> muted{};uint16_t targets=65535;int bars=1;bool enabled=false;
 uint16_t at(double beat)const{if(!enabled||!std::isfinite(beat)||beat<0)return 0;double local=std::fmod(beat,bars*4.);int bar=std::clamp(int(local/4.),0,bars-1),step=std::clamp(int(std::fmod(local,4.)*4+1.e-9),0,15);return muted[bar]&(1u<<step)?targets:0;}
};
inline BreakPlan applyBreakTrack(PerformancePattern&pattern,const std::array<uint16_t,4>&steps,int bars,bool on,bool filterHits=true){
 BreakPlan plan;plan.bars=pattern.bars;bool any=false;bars=std::clamp(bars,1,4);for(int bar=0;bar<bars;++bar)any|=steps[bar]!=0;if(!on||!any)return plan;
 const int oldBars=pattern.bars,oldCount=pattern.count;plan.bars=std::max(oldBars,bars);plan.enabled=true;
 for(int offset=oldBars;offset<plan.bars;offset+=oldBars)for(int i=0;i<oldCount;++i){auto h=pattern.hits[i];h.beat+=offset*4.;if(h.beat>=plan.bars*4.)continue;h.gridBar=uint8_t(hitGridBar(pattern.hits[i])+offset);if(pattern.count<int(pattern.hits.size()))pattern.hits[pattern.count++]=h;}
 pattern.bars=plan.bars;for(int bar=0;bar<plan.bars;++bar)plan.muted[bar]=steps[bar%bars];if(filterHits){int kept=0;for(int i=0;i<pattern.count;++i)if(!plan.at(pattern.hits[i].beat))pattern.hits[kept++]=pattern.hits[i];pattern.count=kept;}return plan;
}
inline std::array<uint16_t,4> randomBreakTrack(int bars,int gap,int count,bool randomPosition,uint32_t seed){
 std::array<uint16_t,4>mask{};bars=std::clamp(bars,1,4);gap=std::clamp(gap,1,4);count=std::clamp(count,1,bars);std::array<int,4>order{{0,1,2,3}};uint32_t rng=seed;
 if(randomPosition)for(int i=bars-1;i>0;--i)std::swap(order[i],order[patternDraw(rng)%uint32_t(i+1)]);
 for(int n=0;n<count;++n){int bar=randomPosition?order[n]:std::max(0,bars-1-n*(bars/count));int start=randomPosition?1+int(patternDraw(rng)%uint32_t(16-gap)):16-gap;for(int i=0;i<gap;++i)mask[bar]|=uint16_t(1u<<(start+i));}return mask;
}
// Gate after each pad's processing, before room send. Existing room tails survive.
// A two millisecond ramp avoids a hard discontinuity; voices keep advancing.
struct BreakGate {
 std::array<float,16> gain{};bool transitioning=false;
 BreakGate(){reset();}void reset(){gain.fill(1);transitioning=false;}
 const std::array<float,16>* tick(uint16_t mask,double sampleRate){if(!mask&&!transitioning)return nullptr;float step=float(1./(.002*std::max(8000.,sampleRate)));transitioning=false;for(int i=0;i<16;++i){float target=(mask&(1u<<i))?0:1;gain[i]+=std::clamp(target-gain[i],-step,step);transitioning|=gain[i]<1;}return &gain;}
};
}
