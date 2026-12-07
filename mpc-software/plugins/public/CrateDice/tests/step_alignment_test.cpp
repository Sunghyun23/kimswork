#include "../src/StepEditor.h"
#include <iostream>
#include <memory>
#include <stdexcept>
int main(){try{int checks=0;auto check=[&](bool ok,const char*s){if(!ok)throw std::runtime_error(s);++checks;};static_assert(sizeof(crate::PatternHit)==24,"logical addressing must not grow realtime hit storage");
 for(unsigned seed=1;seed<=256;++seed)for(float swing:{0.f,35.f,65.f}){
  crate::PatternSettings g;g.rules={0,1,0,0};g.seed=seed;g.swing=swing;g.humanize=100;auto raw=crate::makePattern(g);crate::PerformancePattern p;for(int i=0;i<raw.count;++i)p.hits[p.count++]=raw.hits[i];check(crate::visibleStep(p,1,0,4,100).on&&crate::visibleStep(p,1,0,12,100).on,"humanized backbeat stays in steps5/13");check(!crate::visibleStep(p,1,0,3,100).on&&!crate::visibleStep(p,1,0,11,100).on,"early backbeat must not move to preceding cells");
  std::array<uint32_t,1024>edits{};std::array<int,16>lengths;lengths.fill(1);edits[64+4]=1;crate::applyEdits(p,edits,lengths,2,100);check(p.count==1&&crate::hitGridStep(p.hits[0])==12,"erasing logical step5 removes the early snare, not a neighboring step");
 }
 for(double bpm:{40.,64.,100.,240.})for(int bars:{1,2,4})for(int step:{0,15})for(int nudge:{-50,50}){
  crate::PerformancePattern p;p.bars=bars;std::array<uint32_t,1024>edits{};std::array<int,16>lengths;lengths.fill(bars);edits[step]=crate::packStep({true,89,nudge,50,5});crate::applyEdits(p,edits,lengths,1,bpm);auto cell=crate::visibleStep(p,0,0,step,bpm);check(cell.on&&cell.velocity==89&&cell.nudge==nudge&&cell.ratchet==5,"wrapped/ratcheted notes retain original cell, primary velocity and signed nudge");for(int i=0;i<p.count;++i)check(crate::playChance(p.hits[i],7,31)==crate::playChance(p.hits[0],7,31),"all ratchets share a single chance decision");
 }
 std::array<crate::PadPatternSetting,16>s;std::array<crate::Role,16>roles;roles.fill(crate::Role::Perc);roles[0]=crate::Role::Kick;roles[1]=crate::Role::Snare;for(int i=0;i<16;++i){s[i].enabled=true;s[i].seed=73+i;s[i].bars=i%3==0?4:i%3==1?2:1;s[i].division=7;s[i].density=100;s[i].roll=100;}crate::PatternSettings g;g.swing=65;g.humanize=100;auto p=std::make_unique<crate::PerformancePattern>();auto scratch=std::make_unique<crate::OneBarPerformancePattern>();
 for(bool mode:{false,true}){crate::makePadPatternInto(*p,g,s,roles,65535,mode,*scratch);for(int i=0;i<p->count;++i){auto&h=p->hits[i];int bar=crate::hitGridBar(h),cell=crate::hitGridStep(h);check(bar>=0&&bar<p->bars&&cell>=0&&cell<16,"all generated hits have valid logical coordinates across mixed lane lengths");check(crate::visibleStep(*p,h.lane,bar,cell,64).on,"each hit appears in its addressed display cell");}}
 std::cout<<checks<<" logical-step alignment/erase/wrap/ratchet checks passed\n";return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
