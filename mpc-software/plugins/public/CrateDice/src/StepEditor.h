// Fixed-size step overrides. 0 keeps generator detail, 1 mutes a cell. MIT.
#pragma once
#include "PadPattern.h"
#include <cmath>
namespace crate {
inline constexpr int editorSteps=1024;
inline constexpr int ratchets[]={1,2,3,4,6,8};
struct StepValue {bool on=false;int velocity=96,nudge=0,chance=100,ratchet=0;};
inline uint32_t packStep(const StepValue&s){if(!s.on)return 1;return 2u+uint32_t(std::clamp(s.velocity,1,127)-1)+(uint32_t(std::clamp(s.nudge,-50,50)+50)<<7)+(uint32_t(std::clamp((s.chance+1)/2,0,50))<<14)+(uint32_t(std::clamp(s.ratchet,0,5))<<20);}
inline StepValue unpackStep(uint32_t v){StepValue s;if(v<2)return s;v-=2;s.on=true;s.velocity=int(v&127)+1;s.nudge=int((v>>7)&127)-50;s.chance=int((v>>14)&63)*2;s.ratchet=int((v>>20)&7);s.velocity=std::clamp(s.velocity,1,127);s.nudge=std::clamp(s.nudge,-50,50);s.chance=std::clamp(s.chance,0,100);s.ratchet=std::clamp(s.ratchet,0,5);return s;}
inline int localStepIndex(int pad,int bar,int step,int bars){return pad*64+(bar%bars)*16+step;}
inline bool playChance(const PatternHit&h,int cycle,uint32_t seed){if(h.chance>=100)return true;if(h.chance<=0)return false;uint32_t x=seed^uint32_t((h.key&1023u)*7919+17)^uint32_t(cycle)*2654435761u;x^=x<<13;x^=x>>17;x^=x<<5;return x%100<uint32_t(h.chance);}
inline StepValue visibleStep(const PerformancePattern&p,int pad,int bar,int step,double bpm){StepValue s;int count=0;double first=0;bool primary=false;for(int i=0;i<p.count;++i){const auto&h=p.hits[i];if(h.lane==pad&&hitGridBar(h)==bar&&hitGridStep(h)==step){bool isPrimary=(h.key>>10)==0;if(!count||(!primary&&isPrimary)){s.on=true;s.velocity=std::clamp(int(std::lround(h.velocity*127)),1,127);s.chance=h.chance;first=h.beat;primary=isPrimary;}++count;}}if(count){double origin=bar*4.+step*.25,delta=first-origin,cycle=p.bars*4.;if(delta>cycle*.5)delta-=cycle;if(delta<-cycle*.5)delta+=cycle;s.nudge=std::clamp(int(std::lround(delta*60000./std::clamp(bpm,40.,240.))),-50,50);for(int i=0;i<6;++i)if(ratchets[i]<=count)s.ratchet=i;}return s;}

inline void applyEdits(PerformancePattern&out,const std::array<uint32_t,editorSteps>&edits,const std::array<int,16>&lengths,uint16_t enabled,double bpm,const PatternSettings*groove=nullptr){int oldCount=out.count;out.count=0;
 for(int i=0;i<oldCount;++i){auto h=out.hits[i];int pad=h.lane,bar=hitGridBar(h),step=hitGridStep(h);if(!edits[size_t(localStepIndex(pad,bar,step,lengths[pad]))]&&out.count<int(out.hits.size()))out.hits[out.count++]=h;}
 for(int pad=0;pad<16;++pad)if(enabled&(1u<<pad))for(int bar=0;bar<out.bars;++bar)for(int step=0;step<16;++step){auto raw=edits[size_t(localStepIndex(pad,bar,step,lengths[pad]))];if(raw<2)continue;auto s=unpackStep(raw);double grooveOffset=0;float velocity=s.velocity/127.f;if(groove){uint32_t x=groove->seed^uint32_t(pad*64+(bar%lengths[pad])*16+step+1)*7919u;x^=x<<13;x^=x>>17;x^=x<<5;float human=std::clamp(groove->humanize,0.f,100.f)*.01f;grooveOffset=(step%2?std::clamp(groove->swing,0.f,65.f)*.00165:0)+(int(x%2001)-1000)*.00002*human;velocity=std::clamp(.75f+(velocity-.75f)*std::clamp(groove->accent,0.f,100.f)*.01f+(int(x%101)-50)*.001f*human,.05f,1.f);}for(int r=0;r<ratchets[s.ratchet]&&out.count<int(out.hits.size());++r){double beat=bar*4.+step*.25+grooveOffset+s.nudge*std::clamp(bpm,40.,240.)/60000.+r*.25/ratchets[s.ratchet];beat=std::fmod(beat+out.bars*4.,out.bars*4.);PatternHit h{beat,pad,velocity};h.edited=true;h.gridBar=uint8_t(bar);h.chance=s.chance;h.key=uint16_t(pad*64+(bar%lengths[pad])*16+step+(r<<10));out.hits[out.count++]=h;}}
 std::sort(out.hits.begin(),out.hits.begin()+out.count,[](const auto&a,const auto&b){return a.beat<b.beat;});}
inline PerformancePattern editPattern(const PerformancePattern&base,const std::array<uint32_t,editorSteps>&edits,const std::array<int,16>&lengths,uint16_t enabled,double bpm){auto out=base;applyEdits(out,edits,lengths,enabled,bpm);return out;}
inline PerformancePattern bakeChance(const PerformancePattern&p,uint32_t seed){PerformancePattern out;out.bars=p.bars;for(int i=0;i<p.count;++i)if(playChance(p.hits[i],0,seed))out.hits[out.count++]=p.hits[i];return out;}
} // namespace crate
