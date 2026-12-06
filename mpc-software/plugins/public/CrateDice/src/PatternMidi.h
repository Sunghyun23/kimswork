// Standard MIDI file type0, 960PPQ, one 4/4 bar. Worker-side only. MIT.
#pragma once
#include "Pattern.h"
#include "PadNotes.h"
#include <vector>
#include <fstream>
namespace crate {
template<class Sequence,size_t N>
inline void writePatternMidi(const Sequence&pattern,const std::array<int,N>&pads,int layout,double bpm,const fs::path&file,int bars=1){
 const int endTick=3840*(bars==4?4:bars==2?2:1);
 struct Event {int tick;bool on;int note,velocity;};std::vector<Event> events;
 for(int i=0;i<pattern.count;++i){auto&h=pattern.hits[i];int pad=pads[size_t(h.lane)],note=noteForPad(pad,layout);if(pad<0||note<0)continue;int tick=std::clamp(int(std::lround(h.beat*960)),0,endTick-1);events.push_back({tick,true,note,std::clamp(int(std::lround(h.velocity*127)),1,127)});}
 // Short gates end before the next same-note attack, including dense ratchets.
 std::sort(events.begin(),events.end(),[](const auto&a,const auto&b){return a.tick<b.tick;});std::array<int,128> next;next.fill(endTick);size_t noteCount=events.size();for(size_t i=noteCount;i>0;--i){auto e=events[i-1];int off=std::min(endTick,std::min(e.tick+60,std::max(e.tick+1,next[e.note]-1)));events.push_back({off,false,e.note,0});next[e.note]=e.tick;}
 std::sort(events.begin(),events.end(),[](auto&a,auto&b){if(a.tick!=b.tick)return a.tick<b.tick;return a.on<b.on;});
 std::vector<uint8_t> track;auto byte=[&](int n){track.push_back(uint8_t(n));};auto vlq=[&](int n){uint8_t b[4];int count=0;b[count++]=uint8_t(n&127);while((n>>=7))b[count++]=uint8_t((n&127)|128);while(count)byte(b[--count]);};
 int tempo=int(60000000./std::clamp(bpm,40.,240.));for(int b:{0,255,81,3,(tempo>>16)&255,(tempo>>8)&255,tempo&255,0,255,88,4,4,2,24,8})byte(b);
 int previous=0;for(auto&e:events){vlq(e.tick-previous);byte(e.on?0x99:0x89);byte(e.note);byte(e.velocity);previous=e.tick;}vlq(endTick-previous);byte(255);byte(47);byte(0);
 std::ofstream out(file,std::ios::binary);if(!out)throw std::runtime_error("Cannot write MIDI");auto be=[&](uint32_t n,int bytes){for(int i=bytes-1;i>=0;--i)out.put(char(n>>(8*i)));};out<<"MThd";be(6,4);be(0,2);be(1,2);be(960,2);out<<"MTrk";be(uint32_t(track.size()),4);out.write(reinterpret_cast<const char*>(track.data()),std::streamsize(track.size()));out.flush();if(!out)throw std::runtime_error("MIDI write failed");
}
} // namespace crate
