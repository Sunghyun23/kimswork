#include "../src/EndFill.h"
#include "../src/PatternBreak.h"
#include <iostream>
#include <memory>
#include <stdexcept>
int main(){int checks=0;auto ck=[&](bool v){++checks;if(!v)throw std::runtime_error("END FILL check "+std::to_string(checks));};
 auto p=std::make_unique<crate::PerformancePattern>();std::array<crate::Role,16>roles{};roles.fill(crate::Role::Unknown);roles[0]=crate::Role::Kick;roles[1]=crate::Role::Snare;roles[2]=crate::Role::ClosedHat;roles[3]=crate::Role::Perc;
 for(int bars:{1,2,3,4,6,12})for(int len=0;len<4;++len)for(int amount=0;amount<3;++amount)for(int target=0;target<3;++target)for(int seed=1;seed<80;++seed){
  p->bars=bars;p->count=0;for(int bar=0;bar<bars;++bar)for(int step=0;step<16;++step)for(int pad=0;pad<4;++pad){crate::PatternHit h{bar*4+step*.25,pad,.7f};h.gridBar=uint8_t(bar);h.key=uint16_t(pad*64+(bar%4)*16+step);p->hits[p->count++]=h;}
  int original=p->count;auto before=std::make_unique<crate::PerformancePattern>(*p);int added=crate::applyEndFill(*p,{len,amount,target,uint32_t(seed)},roles,15);ck(p->bars==bars);ck(len?added>=2:added==0);if(!len){ck(p->count==original);continue;}
  const double start=bars*4.-(len==1?.5:len==2?1.:2.);int kicks=0;double last=-1;for(int i=0;i<p->count;++i){auto h=p->hits[i];ck(std::isfinite(h.beat)&&h.beat>=last&&h.beat<bars*4.);last=h.beat;ck(h.velocity>0&&h.velocity<=1);ck(h.lane>=0&&h.lane<4);if(!h.lane)++kicks;ck(crate::hitGridBar(h)==int(h.beat/4));}
  ck(kicks==bars*16);for(int i=0;i<before->count;++i){auto h=before->hits[i];if(h.beat>=start)continue;bool found=false;for(int n=0;n<p->count;++n)if(p->hits[n].beat==h.beat&&p->hits[n].lane==h.lane)found=true;ck(found);}
  auto repeat=std::make_unique<crate::PerformancePattern>(*before);crate::applyEndFill(*repeat,{len,amount,target,uint32_t(seed)},roles,15);ck(repeat->count==p->count);for(int i=0;i<p->count;++i)ck(repeat->hits[i].beat==p->hits[i].beat&&repeat->hits[i].lane==p->hits[i].lane&&repeat->hits[i].velocity==p->hits[i].velocity);
 }
 // No missing/locked candidates can delete notes. Kicks never become fill targets.
 p->bars=1;p->count=1;p->hits[0]={3.75,1,.8f};ck(crate::applyEndFill(*p,{2,2,2,17},roles,1)==0&&p->count==1);
 std::array<uint16_t,4>mute{};mute[3]=0xc000;p->bars=3;p->count=1;p->hits[0]={11.75,1,.8f};auto plan=crate::applyBreakTrack(*p,mute,4,true,false);ck(p->bars==12);crate::applyEndFill(*p,{3,2,2,41},roles,15);int kept=0;for(int i=0;i<p->count;++i)if(!plan.at(p->hits[i].beat))p->hits[kept++]=p->hits[i];p->count=kept;for(int i=0;i<p->count;++i)ck(!plan.at(p->hits[i].beat));
 std::cout<<checks<<" END FILL length/density/target/seed/kick/precedence checks passed\n";
}
