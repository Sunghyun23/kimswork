#include "../src/Repeat.h"
#include <vector>
#include <stdexcept>
#include <iostream>
int main(){int checks=0;auto check=[&](bool ok,const char*msg){if(!ok)throw std::runtime_error(msg);++checks;};
 try{constexpr double sr=48000,bpm=120,delta=bpm/60/sr;std::array<float,16> velocities{};
 for(int div=0;div<15;++div){crate::HeldRepeat r;crate::RepeatSettings s;s.division=div;s.accent=0;r.press(0,0,.75f,s);std::vector<int> hits;const int interval=int(std::lround(crate::repeatBeats(div)/delta));for(int i=0;i<=interval*3;++i)if(r.tick(delta,s,velocities)&1)hits.push_back(i);check(hits.size()==3,"three scheduled repeats");for(int n=0;n<3;++n)check(std::abs(hits[size_t(n)]-(n+1)*interval)<=1,"all straight/triplet/dot timing");check(velocities[0]==.75f,"original velocity retained");r.release(0,0);bool silent=true;for(int i=0;i<interval*2;++i)silent&=r.tick(delta,s,velocities)==0;check(silent,"release cancels future hits");}
 crate::HeldRepeat r;crate::RepeatSettings s;s.accent=100;r.press(0,0,1,s);std::vector<float> v;for(int i=0;i<=24000;++i)if(r.tick(delta,s,velocities)&1)v.push_back(velocities[0]);check(v.size()==4&&v[0]<v[1]&&v[2]<v[1]&&v[3]==1,"strong weak medium weak cycle");
 r.clear();r.press(0,0,1,s);r.press(0,1,1,s);r.release(0,0);uint32_t mask=0;for(int i=0;i<=6000;++i)mask|=r.tick(delta,s,velocities);check(mask==1,"another MIDI channel remains held");r.release(0,1);check(r.tick(delta,s,velocities)==0,"all channels released");
 r.clear();s.swing=100;s.accent=0;r.press(0,0,1,s);std::vector<int> swung;for(int i=0;i<=24000;++i)if(r.tick(delta,s,velocities)&1)swung.push_back(i);check(swung.size()==4&&swung[0]>6000&&swung[1]==12000,"swing delays odd hits without changing pair length");
 r.clear();s.swing=0;s.humanize=100;r.press(0,0,.5f,s);std::vector<int> human;bool bounded=true;for(int i=0;i<100000;++i)if(r.tick(delta,s,velocities)&1){human.push_back(i);bounded&=velocities[0]>=.45f&&velocities[0]<=.55f;}check(bounded&&human.size()>10,"humanized velocity bounds");bool jitter=false;for(size_t i=1;i<human.size();++i){const int expected=int(i+1)*6000;check(std::abs(human[i]-expected)<=151,"humanize does not drift from the grid");jitter|=human[i]!=expected;}check(jitter,"humanized timing varies");
 r.clear();check(r.tick(delta,s,velocities)==0,"clear prevents stuck repeats");
 std::cout<<checks<<" repeat timing/hold checks passed\n";return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
