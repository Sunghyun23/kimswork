// Role-aware 16-pad pattern generation. Shared by audio, display and MIDI export. MIT.
#pragma once
#include "Core.h"
#include "Pattern.h"
namespace crate {
struct PadPatternSetting {bool enabled=false,locked=false;int rule=2,division=3;uint32_t seed=1;int bars=1;};
struct PerformancePattern {std::array<PatternHit,8192> hits{};int count=0;int bars=1;};
struct OneBarPerformancePattern {std::array<PatternHit,2048> hits{};int count=0;};
inline OneBarPerformancePattern makeOneBarPadPattern(const PatternSettings&global,const std::array<PadPatternSetting,16>&settings,const std::array<Role,16>&roles,uint16_t available,bool sixteen){
 OneBarPerformancePattern out;
 auto append=[&](double beat,int pad,float velocity){if(out.count<int(out.hits.size()))out.hits[size_t(out.count++)]={beat,pad,velocity};};
 if(!sixteen){auto four=makePattern(global);std::array<int,4>pads{{-1,-1,-1,-1}};for(int i=0;i<16;++i){auto r=roles[i];int group=r==Role::Kick?0:r==Role::Snare?1:(r==Role::ClosedHat||r==Role::Hat)?2:r==Role::Perc?3:-1;if(group>=0&&pads[size_t(group)]<0&&(available&(1u<<i)))pads[size_t(group)]=i;}for(int i=0;i<four.count;++i){auto&h=four.hits[i];int pad=pads[size_t(h.lane)];if(pad>=0)append(h.beat,pad,h.velocity);}return out;}
 for(int pad=0;pad<16;++pad){const auto&setting=settings[size_t(pad)];auto role=roles[size_t(pad)];if(!setting.enabled||setting.rule==0||!(available&(1u<<pad))||role==Role::Loop)continue;
  PatternSettings local=global;local.rules.fill(0);local.seed=setting.seed*2654435761u+uint32_t(pad*7919+17);local.division=setting.division;
  int group=role==Role::Kick||role==Role::Sub?0:role==Role::Snare||role==Role::Clap||role==Role::Snap?1:role==Role::ClosedHat||role==Role::Hat||role==Role::Ride?2:3;
  local.rules[size_t(group)]=setting.rule;
  if(role==Role::Ride)local.division=setting.rule>=3?3:0;
  auto phrase=makePattern(local);
  if(role==Role::OpenHat||role==Role::Crash||role==Role::FX||role==Role::Texture||role==Role::Tom){
   phrase.count=0;auto add=[&](double beat,float velocity){phrase.hits[size_t(phrase.count++)]={beat,3,velocity};};
   if(role==Role::OpenHat){add(3.5,.64f);if(setting.rule>=2)add(.5,.55f);if(setting.rule>=3)add(2.5,.5f);}
   else if(role==Role::Crash){add(0,.65f);if(setting.rule>=3)add(3.5,.4f);}
   else if(role==Role::Tom){add(3.5,.6f);if(setting.rule>=2)add(3.25,.48f);if(setting.rule>=3)add(3.75,.7f);}
   else if(role==Role::FX){add((setting.seed+pad)%4,.42f);if(setting.rule>=3)add(3.5,.3f);}
   else {add(0,.32f);if(setting.rule>=3)add(2,.24f);}
   uint32_t random=local.seed;for(int i=0;i<phrase.count;++i){auto&h=phrase.hits[i];random^=random<<13;random^=random>>17;random^=random<<5;double human=global.humanize*.01;h.beat=std::clamp(h.beat+(int(random%2001)-1000)*.00002*human,0.,3.999);h.velocity=std::clamp(h.velocity+float((int(random%101)-50)*.001*human),.05f,1.f);}
  }
  for(int i=0;i<phrase.count;++i){auto&h=phrase.hits[i];float gain=role==Role::Clap?.72f:role==Role::Snap?.55f:1.f;append(h.beat,pad,h.velocity*gain);}
 }
 std::sort(out.hits.begin(),out.hits.begin()+out.count,[](auto&a,auto&b){return a.beat<b.beat;});return out;
}
// Repeat each lane at its own length, extending short lanes to the longest active lane.
inline void makePadPatternInto(PerformancePattern&out,const PatternSettings&global,const std::array<PadPatternSetting,16>&settings,const std::array<Role,16>&roles,uint16_t available,bool sixteen){
 out.count=0;out.bars=1;
 std::array<int,16> lengths{};std::array<bool,16> enabled{};
 std::array<bool,4> found{};
 for(int pad=0;pad<16;++pad){auto r=roles[pad];int group=r==Role::Kick?0:r==Role::Snare?1:(r==Role::ClosedHat||r==Role::Hat)?2:r==Role::Perc?3:-1;
  enabled[pad]=(available&(1u<<pad))&&(sixteen?(settings[pad].enabled&&settings[pad].rule>0&&r!=Role::Loop):(group>=0&&!found[size_t(group)]&&global.rules[size_t(group)]>0));
  if(!sixteen&&group>=0&&(available&(1u<<pad)))found[size_t(group)]=true;
  lengths[pad]=settings[pad].bars==4?4:settings[pad].bars==2?2:1;if(enabled[pad])out.bars=std::max(out.bars,lengths[pad]);
 }
 for(int bar=0;bar<out.bars;++bar){auto local=settings;
  // A lane's local bar determines its seed, so a short phrase repeats exactly.
  for(int pad=0;pad<16;++pad)if(bar%lengths[pad])local[pad].seed+=uint32_t(bar%lengths[pad])*104729u;
  if(sixteen){auto phrase=makeOneBarPadPattern(global,local,roles,available,true);for(int i=0;i<phrase.count;++i){auto h=phrase.hits[i];h.beat+=bar*4.;if(out.count<int(out.hits.size()))out.hits[out.count++]=h;}}
  else {for(int pad=0;pad<16;++pad)if(enabled[pad]){auto g=global;if(bar%lengths[pad])g.seed+=uint32_t(bar%lengths[pad])*104729u;auto phrase=makeOneBarPadPattern(g,local,roles,available,false);for(int i=0;i<phrase.count;++i)if(phrase.hits[i].lane==pad){auto h=phrase.hits[i];h.beat+=bar*4.;if(out.count<int(out.hits.size()))out.hits[out.count++]=h;}}}
 }
 std::sort(out.hits.begin(),out.hits.begin()+out.count,[](auto&a,auto&b){return a.beat<b.beat;});return;
}
inline PerformancePattern makePadPattern(const PatternSettings&g,const std::array<PadPatternSetting,16>&s,const std::array<Role,16>&r,uint16_t a,bool sixteen){PerformancePattern out;makePadPatternInto(out,g,s,r,a,sixteen);return out;}
} // namespace crate
