// Sample-accurate held-note repeat. No allocations, locks, host calls or I/O. MIT.
#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace crate {
struct RepeatDivision {const char* name; double beats;};
inline constexpr std::array<RepeatDivision,15> repeatDivisions={{{"1/4",1.},{"1/4T",2./3},{"1/4 DOT",1.5},{"1/8",.5},{"1/8T",1./3},{"1/8 DOT",.75},{"1/16",.25},{"1/16T",1./6},{"1/16 DOT",.375},{"1/32",.125},{"1/32T",1./12},{"1/32 DOT",.1875},{"1/64",.0625},{"1/64T",1./24},{"1/64 DOT",.09375}}};
struct RepeatSettings {int division=6;float swing=0,accent=25,humanize=0;};
inline double repeatBeats(int division){return repeatDivisions[size_t(std::clamp(division,0,14))].beats;}
class HeldRepeat {
    struct Hold {uint16_t channels=0;float velocity=0;double age=0,nominal=0,next=0,base=.25;uint32_t step=0;};
    std::array<Hold,16> holds{};uint32_t randomState=0x73a91e45;
    float random(){randomState^=randomState<<13;randomState^=randomState>>17;randomState^=randomState<<5;return float(randomState>>8)/8388607.5f-1.f;}
    static double interval(double base,float swing,uint32_t step){return base*(1.+((step&1)?-1.:1.)*std::clamp(double(swing),0.,100.)*.0033);}
public:
    void clear(){for(auto&h:holds)h=Hold{};}
    void release(int pad,int channel){if(pad>=0&&pad<16)holds[size_t(pad)].channels&=uint16_t(~(1u<<channel));}
    void press(int pad,int channel,float velocity,const RepeatSettings& settings){
        auto&h=holds[size_t(pad)];const auto mask=uint16_t(h.channels|uint16_t(1u<<channel));h=Hold{};h.channels=mask;h.velocity=std::clamp(velocity,0.f,1.f);h.base=repeatBeats(settings.division);h.next=h.nominal=interval(h.base,settings.swing,0);
    }
    uint32_t tick(double beatIncrement,const RepeatSettings&settings,std::array<float,16>&velocities){std::array<RepeatSettings,16> all;all.fill(settings);return tick(beatIncrement,all,velocities);}
    uint32_t tick(double beatIncrement,const std::array<RepeatSettings,16>&all,std::array<float,16>&velocities){
        uint32_t result=0;
        for(size_t p=0;p<holds.size();++p){auto&h=holds[p];if(!h.channels)continue;const auto&settings=all[p];const double base=repeatBeats(settings.division);
            if(base!=h.base){const double ratio=base/h.base;h.next=h.age+std::max(0.,h.next-h.age)*ratio;h.nominal=h.age+std::max(0.,h.nominal-h.age)*ratio;h.base=base;}
            if(h.age+1.e-10>=h.next){
                ++h.step;static constexpr float accents[]={1.f,.68f,.86f,.62f};const float amount=std::clamp(settings.accent,0.f,100.f)*.01f,human=std::clamp(settings.humanize,0.f,100.f)*.01f;
                const float musical=1.f-amount*(1.f-accents[h.step%4]);const float variation=human>0?1.f+random()*.1f*human:1.f;
                velocities[p]=std::clamp(h.velocity*musical*variation,0.f,1.f);result|=1u<<p;
                h.nominal+=interval(base,settings.swing,h.step);h.next=h.nominal+(human>0?random()*.025*base*human:0.);
                // At least half an interval separates events even after live parameter changes.
                h.next=std::max(h.next,h.age+base*.5);
            }
            h.age+=beatIncrement;
        }return result;
    }
};
} // namespace crate
