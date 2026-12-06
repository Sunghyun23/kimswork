#include "../src/Pattern.h"
#include <iostream>
#include <stdexcept>
int main(){int checks=0;auto check=[&](bool ok,const char*msg){if(!ok)throw std::runtime_error(msg);++checks;};try{
 for(int seed=1;seed<=1024;++seed)for(int division=0;division<15;++division){crate::PatternSettings s;s.seed=seed;s.division=division;s.rules={{3,3,3,3}};auto p=crate::makePattern(s);check(p.count<=128&&p.count>0,"bounded count");double previous=-1;bool two=false,four=false,kick=false;for(int i=0;i<p.count;++i){auto&h=p.hits[i];check(h.beat>=previous&&h.beat>=0&&h.beat<4,"sorted in bar");check(h.velocity>0&&h.velocity<=1,"finite bounded velocities");if(h.lane==0){check(h.beat!=1&&h.beat!=3,"kick avoids snare backbeat");kick|=h.beat==0;}if(h.lane==1){two|=h.beat==1;four|=h.beat==3;}previous=h.beat;}check(kick&&two&&four,"downbeat and two-four remain musical");auto again=crate::makePattern(s);check(again.count==p.count,"deterministic count");for(int i=0;i<p.count;++i)check(p.hits[i].beat==again.hits[i].beat&&p.hits[i].velocity==again.hits[i].velocity,"identical one-bar repeats");}
 crate::PatternSettings s;s.rules.fill(0);check(crate::makePattern(s).count==0,"all rules off");s.rules={{2,2,2,1}};auto a=crate::makePattern(s);s.seed=2;auto b=crate::makePattern(s);bool differs=a.count!=b.count;for(int i=0;i<std::min(a.count,b.count);++i)differs|=a.hits[i].beat!=b.hits[i].beat||a.hits[i].lane!=b.hits[i].lane;check(differs,"dice changes phrase");
 std::cout<<checks<<" pattern checks passed\n";return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
