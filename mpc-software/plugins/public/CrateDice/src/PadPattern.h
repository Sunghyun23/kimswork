// Role-aware 16-pad pattern generation. Shared by audio, display and MIDI export. MIT.
#pragma once
#include "Core.h"
#include "Pattern.h"
#include <numeric>
inline int cratePatternBars(int index){return index==3?3:1<<std::clamp(index,0,2);}
namespace crate {
struct PadPatternSetting {bool enabled=false,locked=false;int rule=2,division=3;uint32_t seed=1;int bars=1;int density=60,roll=20;uint16_t ownerMask=0;bool ownSeed=false;bool diceVariation=false;};
struct PerformancePattern {std::array<PatternHit,24576> hits{};int count=0;int bars=1;};
struct OneBarPerformancePattern {std::array<PatternHit,2048> hits{};int count=0;std::array<uint16_t,16> ownerMasks{};};
inline uint32_t patternDraw(uint32_t&state){if(!state)state=1;state^=state<<13;state^=state>>17;state^=state<<5;return state;}
inline bool rhythmAnchor(Role role){return role==Role::Kick||role==Role::Snare;}
inline void makeOneBarPadPatternInto(OneBarPerformancePattern&out,const PatternSettings&global,const std::array<PadPatternSetting,16>&input,const std::array<Role,16>&roles,uint16_t available,bool sixteen){
 out.count=0;auto settings=input;
 if(!sixteen){std::array<bool,4>found{};for(int pad=0;pad<16;++pad){auto r=roles[pad];int group=r==Role::Kick?0:r==Role::Snare?1:(r==Role::ClosedHat||r==Role::Hat)?2:r==Role::Perc?3:-1;settings[pad].enabled=group>=0&&!found[size_t(group)]&&(available&(1u<<pad))&&global.rules[size_t(group)]>0;if(group>=0&&(available&(1u<<pad)))found[size_t(group)]=true;settings[pad].rule=group>=0?global.rules[size_t(group)]:0;settings[pad].seed=(input[pad].locked||input[pad].ownSeed)?input[pad].seed:global.seed;settings[pad].division=input[pad].division;}}
 auto active=[&](int pad){return settings[pad].enabled&&settings[pad].rule>0&&(available&(1u<<pad))&&roles[pad]!=Role::Loop;};
 // Preserve captured locked windows even when Dice changes active instruments.
 // Assign at least one compatible grid cell before distributing spare cells.
 std::array<int,16>aux{},owner{},slots{};std::array<uint16_t,16>grid{};owner.fill(-1);out.ownerMasks.fill(0);int auxCount=0;uint32_t poolSeed=0x763aa259u;
 for(int pad=0;pad<16;++pad)if(active(pad)&&!rhythmAnchor(roles[pad])){aux[auxCount++]=pad;poolSeed^=uint32_t(pad+1)*7919u+uint32_t(roles[pad])*101u;for(double beat=0;beat<4.-1e-8;beat+=repeatBeats(settings[pad].division))grid[pad]|=uint16_t(1u<<std::clamp(int(beat*4+1e-8),0,15));}
 for(int i=0;i<16;++i)slots[i]=i;for(int i=15;i>0;--i)std::swap(slots[i],slots[patternDraw(poolSeed)%uint32_t(i+1)]);
 for(int i=0;i<auxCount;++i){int pad=aux[i];if(settings[pad].ownerMask)for(int cell=0;cell<16;++cell)if((settings[pad].ownerMask&(1u<<cell))&&owner[cell]<0)owner[cell]=pad;}
 auto scarcity=[&](int pad){int n=0;for(int cell=0;cell<16;++cell)if(grid[pad]&(1u<<cell))++n;return n;};
 std::sort(aux.begin(),aux.begin()+auxCount,[&](int a,int b){return scarcity(a)==scarcity(b)?a<b:scarcity(a)<scarcity(b);});
 for(int i=0;i<auxCount;++i){int pad=aux[i];if(settings[pad].ownerMask)continue;for(int cell:slots)if(owner[cell]<0&&(grid[pad]&(1u<<cell))){owner[cell]=pad;break;}}
 int next=0;for(int cell:slots)if(owner[cell]<0)for(int attempt=0;attempt<auxCount;++attempt){int pad=aux[(next+attempt)%auxCount];if(!(settings[pad].ownerMask)&&(grid[pad]&(1u<<cell))){owner[cell]=pad;next=(next+attempt+1)%auxCount;break;}}
 for(int cell=0;cell<16;++cell)if(owner[cell]>=0)out.ownerMasks[owner[cell]]|=uint16_t(1u<<cell);
 auto append=[&](double beat,int pad,float velocity,int cell,int sub=0){if(out.count<int(out.hits.size())){PatternHit h{std::clamp(beat,0.,3.999999),pad,std::clamp(velocity,.05f,1.f)};h.gridBar=0;h.key=uint16_t(pad*64+cell+(sub<<10));out.hits[out.count++]=h;}};
 for(int pad=0;pad<16;++pad){if(!active(pad))continue;const int first=out.count;const auto&s=settings[pad];auto role=roles[pad];uint32_t random=s.seed*2654435761u+uint32_t(pad*7919+17);int rule=std::clamp(s.rule,1,3);float human=std::clamp(global.humanize,0.f,100.f)*.01f,accent=std::clamp(global.accent,0.f,100.f)*.01f;
  auto shapedVelocity=[&](float v,float flat){return std::clamp(flat+(v-flat)*accent+(int(patternDraw(random)%101)-50)*.001f*human,.05f,1.f);};
  if(role==Role::Kick){
   append(0,pad,shapedVelocity((105+patternDraw(random)%11)/127.f,.8f),0);
   std::array<int,12>candidates{{2,3,5,6,7,8,9,10,11,13,14,15}};for(int i=11;i>0;--i)std::swap(candidates[i],candidates[patternDraw(random)%uint32_t(i+1)]);
   int count=rule==1?1:rule==2?2+int(patternDraw(random)%2):4+int(patternDraw(random)%2);
   for(int i=0;i<count;++i){int step=candidates[i];double swing=step%2?std::clamp(global.swing,0.f,65.f)*.00165:0;double jitter=(int(patternDraw(random)%2001)-1000)*.00002*human;append(step*.25+swing+jitter,pad,shapedVelocity((step==8?90:65+patternDraw(random)%28)/127.f,.8f),step);}
  }else if(role==Role::Snare){PatternSettings local=global;local.rules.fill(0);local.rules[1]=rule;local.seed=random;auto phrase=makePattern(local);for(int i=0;i<phrase.count;++i)append(phrase.hits[i].beat,pad,phrase.hits[i].velocity,hitGridStep(phrase.hits[i]));
  }else{
   // Explicit user division is the candidate grid for every auxiliary role.
   // Density selects a subset of available private grid points; roll expands it.
   std::array<double,128>points{};int count=0;const double division=repeatBeats(s.division);
   for(double beat=0;beat<4.-1e-8&&count<128;beat+=division){int cell=std::clamp(int(beat*4+1e-8),0,15);if(owner[cell]==pad)points[count++]=beat;}
   for(int i=count-1;i>0;--i)std::swap(points[i],points[patternDraw(random)%uint32_t(i+1)]);
   int desired=std::clamp(int(std::lround(count*std::clamp(s.density,0,100)/100.)),0,count);
   bool hat=role==Role::ClosedHat||role==Role::Hat||role==Role::Ride;
   for(int i=0;i<desired;++i){double nominal=points[i];int cell=std::clamp(int(nominal*4+1e-8),0,15);double lower=std::max(cell*.25+.005,nominal),upper=std::min((cell+1)*.25-.005,nominal+division-.005);if(upper<lower)upper=lower;
    int burst=1;int cap=std::min(rule+1,1+int((upper-lower)/(1./96)));if(cap>=2&&patternDraw(random)%100<uint32_t(std::clamp(s.roll,0,100)))burst=2+int(patternDraw(random)%uint32_t(cap-1));
    double span=burst>1?(upper-lower)*double(burst-1)/burst:0;double jitter=(int(patternDraw(random)%2001)-1000)*.00002*human;double start=std::clamp(nominal+(cell%2?std::clamp(global.swing,0.f,65.f)*.00165:0)+jitter,lower,upper-span);
    for(int hit=0;hit<burst;++hit){float v=(hat?(cell%4==0?85:55):(role==Role::FX||role==Role::Texture?48:65))+float(int(patternDraw(random)%31)-15);if(hit)v*=hit%2?.58f:.76f;append(start+(burst>1?span*hit/(burst-1):0),pad,shapedVelocity(v/127.f,hat?.6f:.47f),cell,hit);}
   }
  }
  // Individual Dice adds an explicit phrase contour, instead of pretending that
  // a new velocity seed can change a fully occupied grid or fixed 2/4 backbeat.
  // Defaults false, so existing saved rhythms retain their original generation.
  if(s.diceVariation&&role==Role::Snare){
   std::array<int,8> candidates{{3,7,10,14,15,2,6,11}};for(int i=7;i>0;--i)std::swap(candidates[i],candidates[patternDraw(random)%uint32_t(i+1)]);
   for(int cell:candidates){bool occupied=false;for(int i=first;i<out.count;++i)occupied|=hitGridStep(out.hits[i])==cell;if(occupied)continue;double swing=cell%2?std::clamp(global.swing,0.f,65.f)*.00165:0;append(cell*.25+swing,pad,(25+patternDraw(random)%11)/127.f,cell);break;}
  }else if(s.diceVariation&&!rhythmAnchor(role)&&s.density>0){
   std::array<int,16> cells{};int cellCount=0;for(int i=first;i<out.count;++i){int cell=hitGridStep(out.hits[i]);if(std::find(cells.begin(),cells.begin()+cellCount,cell)==cells.begin()+cellCount)cells[cellCount++]=cell;}
   if(cellCount==1&&out.count>first){if(out.count-first>1){int remove=first+int(patternDraw(random)%uint32_t(out.count-first));for(int i=remove;i+1<out.count;++i)out.hits[i]=out.hits[i+1];--out.count;}else out.hits[first].beat=cells[0]*.25+.005+double(patternDraw(random)%4)*.06;}
   else if(cellCount>1){std::sort(cells.begin(),cells.begin()+cellCount);int total=0;for(int i=0;i<cellCount;++i)total+=cells[i]%4?3:1;int pick=int(s.seed%uint32_t(total)),chosen=cells[0];for(int i=0;i<cellCount;++i){int weight=cells[i]%4?3:1;if(pick<weight){chosen=cells[i];break;}pick-=weight;}int kept=first;for(int i=first;i<out.count;++i)if(hitGridStep(out.hits[i])!=chosen)out.hits[kept++]=out.hits[i];out.count=kept;}
  }
 }
 std::sort(out.hits.begin(),out.hits.begin()+out.count,[](const auto&a,const auto&b){return a.beat<b.beat;});
}
inline OneBarPerformancePattern makeOneBarPadPattern(const PatternSettings&g,const std::array<PadPatternSetting,16>&s,const std::array<Role,16>&r,uint16_t a,bool sixteen){OneBarPerformancePattern out;makeOneBarPadPatternInto(out,g,s,r,a,sixteen);return out;}
// Repeat each lane at its own length, extending short lanes to the longest active lane.
inline void makePadPatternInto(PerformancePattern&out,const PatternSettings&global,const std::array<PadPatternSetting,16>&settings,const std::array<Role,16>&roles,uint16_t available,bool sixteen,OneBarPerformancePattern&phrase,int minimumBars=1){
 out.count=0;out.bars=std::clamp(minimumBars,1,4);
 std::array<int,16> lengths{};std::array<bool,16> enabled{};
 std::array<bool,4> found{};
 for(int pad=0;pad<16;++pad){auto r=roles[pad];int group=r==Role::Kick?0:r==Role::Snare?1:(r==Role::ClosedHat||r==Role::Hat)?2:r==Role::Perc?3:-1;
  enabled[pad]=(available&(1u<<pad))&&(sixteen?(settings[pad].enabled&&settings[pad].rule>0&&r!=Role::Loop):(group>=0&&!found[size_t(group)]&&global.rules[size_t(group)]>0));
  if(!sixteen&&group>=0&&(available&(1u<<pad)))found[size_t(group)]=true;
  lengths[pad]=std::clamp(settings[pad].bars,1,4);if(enabled[pad])out.bars=std::max(out.bars,lengths[pad]);
 }
 for(int bar=0;bar<out.bars;++bar){auto local=settings;
  // A lane's local bar determines its seed, so a short phrase repeats exactly.
  for(int pad=0;pad<16;++pad)if(bar%lengths[pad])local[pad].seed+=uint32_t(bar%lengths[pad])*104729u;
  if(sixteen){makeOneBarPadPatternInto(phrase,global,local,roles,available,true);for(int i=0;i<phrase.count;++i){auto h=phrase.hits[i];h.beat+=bar*4.;h.gridBar=uint8_t(bar);h.key=uint16_t((h.key&0xfc00u)+h.lane*64+(bar%lengths[h.lane])*16+hitGridStep(h));if(out.count<int(out.hits.size()))out.hits[out.count++]=h;}}
  else {for(int pad=0;pad<16;++pad)if(enabled[pad]){auto g=global;if(bar%lengths[pad])g.seed+=uint32_t(bar%lengths[pad])*104729u;makeOneBarPadPatternInto(phrase,g,local,roles,available,false);for(int i=0;i<phrase.count;++i)if(phrase.hits[i].lane==pad){auto h=phrase.hits[i];h.beat+=bar*4.;h.gridBar=uint8_t(bar);h.key=uint16_t((h.key&0xfc00u)+h.lane*64+(bar%lengths[h.lane])*16+hitGridStep(h));if(out.count<int(out.hits.size()))out.hits[out.count++]=h;}}}
 }
 std::sort(out.hits.begin(),out.hits.begin()+out.count,[](auto&a,auto&b){return a.beat<b.beat;});return;
}
// Convenience wrapper for offline tools; realtime callers supply preallocated scratch.
inline void makePadPatternInto(PerformancePattern&out,const PatternSettings&g,const std::array<PadPatternSetting,16>&s,const std::array<Role,16>&r,uint16_t a,bool sixteen){OneBarPerformancePattern scratch;makePadPatternInto(out,g,s,r,a,sixteen,scratch);}
inline PerformancePattern makePadPattern(const PatternSettings&g,const std::array<PadPatternSetting,16>&s,const std::array<Role,16>&r,uint16_t a,bool sixteen){PerformancePattern out;makePadPatternInto(out,g,s,r,a,sixteen);return out;}
} // namespace crate
