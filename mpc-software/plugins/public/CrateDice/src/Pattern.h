// Musical one-bar generator adapted from Groove Dice OneBarLoop.inc / VelocityPattern.h.
// Original kimswork code, MIT. Fixed storage; no RT allocation or global random state.
#pragma once
#include <array>
#include <algorithm>
#include <cstdint>
#include "Repeat.h"
namespace crate {
struct PatternSettings {std::array<int,4> rules{{2,2,2,1}};int division=3;float swing=15,humanize=0,accent=100;uint32_t seed=1;};
struct PatternHit {double beat=0;int lane=0;float velocity=0;int chance=100;uint16_t key=0;bool edited=false;uint8_t gridBar=255;};
// gridBar255 marks old/unaddressed hits. Lower10 key bits are the logical
// pad/local-bar/cell address; upper bits identify a sub-hit, never its timing.
inline int hitGridBar(const PatternHit&h){return h.gridBar<12?int(h.gridBar):std::clamp(int(h.beat/4),0,11);}
inline int hitGridStep(const PatternHit&h){return h.gridBar<12?int(h.key%16):std::clamp(int(std::fmod(h.beat,4.)*4+1.e-8),0,15);}
struct Pattern {std::array<PatternHit,128> hits{};int count=0;};
inline Pattern makePattern(const PatternSettings&s){
 Pattern p;uint32_t state=s.seed?s.seed:1;auto draw=[&](){state^=state<<13;state^=state>>17;state^=state<<5;return state;};
 auto add=[&](int tick,int lane,int velocity){if(p.count>=128||tick<0||tick>=3840)return;double beat=tick/960.;if((tick/240)%2)beat+=std::clamp(s.swing,0.f,65.f)*.00165; PatternHit h{beat,lane,float(velocity)/127.f};h.gridBar=0;h.key=uint16_t(lane*64+tick/240);p.hits[size_t(p.count++)]=h;};
 static constexpr int motifs[][6]={{0,6,10,-1,-1,-1},{0,7,10,14,-1,-1},{0,3,8,11,-1,-1},{0,6,9,14,-1,-1},{0,7,10,-1,-1,-1},{0,3,6,10,15,-1}};
 if(s.rules[0]){auto&m=motifs[draw()%6];int cap=s.rules[0]==1?2:s.rules[0]==2?4:6;for(int j=0;j<cap&&m[j]>=0;++j){int step=m[j];if(step!=4&&step!=12)add(step*240,0,step==0?105:step==8?84:70);}}
 if(s.rules[1]){add(960,1,100);add(2880,1,104);if(s.rules[1]>=2)add((draw()%2?720:2640),1,31);if(s.rules[1]>=3)add(3360,1,39);}
 if(s.rules[2]){const double stride=repeatBeats(s.division)*960.;int n=0;for(double tick=0;tick<3840-1.e-6;tick+=stride,++n){if(s.rules[2]==1&&(n%2))continue;static constexpr int accent[]={90,45,68,40};add(int(tick+.5),2,accent[(int(tick)/240)%4]);}if(s.rules[2]>=3&&stride>=240)add(3720,2,37);}
 if(s.rules[3]){int shift=int(draw()%3)*240;add(1440+shift,3,60);if(s.rules[3]>=2)add(3360,3,49);if(s.rules[3]>=3){add(720,3,42);add(2400,3,55);}}
 for(int i=0;i<p.count;++i){auto&h=p.hits[size_t(i)];float human=std::clamp(s.humanize,0.f,100.f)*.01f;double jitter=(int(draw()%2001)-1000)*.00002*human;h.beat=std::clamp(h.beat+jitter,0.,3.999);float flat=h.lane==2?.65f:h.lane==3?.47f:.8f;h.velocity=std::clamp(flat+(h.velocity-flat)*std::clamp(s.accent,0.f,100.f)*.01f+(int(draw()%101)-50)*.001f*human,.05f,1.f);}
 std::sort(p.hits.begin(),p.hits.begin()+p.count,[](auto&a,auto&b){return a.beat<b.beat;});return p;
}
} // namespace crate
