#include "../src/CrateDice.cpp"
#include <iostream>
static void u16(std::ofstream&f,uint16_t n){f.put(char(n));f.put(char(n>>8));}
static void u32(std::ofstream&f,uint32_t n){u16(f,uint16_t(n));u16(f,uint16_t(n>>16));}
int main(){const auto dir=crate::fs::temp_directory_path()/("crate-sampler-"+std::to_string(std::random_device{}()));crate::fs::create_directories(dir);
try{
 auto wav=dir/"tone.wav";{std::ofstream f(wav,std::ios::binary);f<<"RIFF";u32(f,36+44100*2);f<<"WAVEfmt ";u32(f,16);u16(f,1);u16(f,1);u32(f,44100);u32(f,88200);u16(f,2);u16(f,16);f<<"data";u32(f,88200);for(int i=0;i<44100;++i)u16(f,uint16_t(int16_t(std::sin(i*.05)*12000)));}
 auto kit=crate::emptyKit();for(auto&pad:kit.pads)pad.sample=wav;crate::saveKit(kit,dir/"Test.cdkit");setenv("CRATE_DICE_KIT",(dir/"Test.cdkit").c_str(),1);
 CrateDice instrument;instrument.internalSetSampleRate(44100);instrument.internalSetBlockSize(256);instrument.internalResume();
 std::array<float,256> left{},right{};float* outputs[]={left.data(),right.data()};mpc::ProcessContext context;context.outputs=outputs;context.numOutputs=2;context.numFrames=256;context.sampleRate=44100;
 int checks=0;auto check=[&](bool v,const char*message){if(!v)throw std::runtime_error(message);++checks;};
 auto play=[&](int velocity,int offset){instrument.reset();left.fill(0);right.fill(0);auto note=mpc::MidiEvent::noteOn(0,24,velocity,offset);context.midi=&note;context.numMidiEvents=1;instrument.process(context);double energy=0;for(float n:left){check(std::isfinite(n),"finite audio");energy+=n*n;}return energy;};
 constexpr int expected[]={24,26,28,29,31,33,35,36,38,40,41,43,45,47,48,50};
 for(int n=0;n<16;++n){check(crate::padForNote(expected[n],0)==n,"A-bank C Major pad order");check(crate::padForNote(36+n,1)==n,"legacy chromatic pad order");}
 check(crate::padForNote(23,0)==-1&&crate::padForNote(25,0)==-1&&crate::padForNote(52,0)==-1,"unassigned C Major notes ignored");
 const auto soft=play(32,0),loud=play(127,0);check(loud>soft*10&&soft>0,"velocity scales sample");play(100,64);bool silent=true;for(int i=0;i<64;++i)silent&=left[i]==0;check(silent,"MIDI sample offset");
 instrument.reset();left.fill(0);right.fill(0);auto invalid=mpc::MidiEvent::noteOn(0,100,127);context.midi=&invalid;context.numMidiEvents=1;instrument.process(context);double sum=0;for(float n:left)sum+=std::abs(n);check(sum==0,"out of range notes ignored");
 std::array<float,65> stable{};for(int i=0;i<65;++i)stable[i]=instrument.get(i);std::vector<uint8_t> saved=instrument.internalSaveState();instrument.set(1,-30);check(instrument.internalLoadState(saved.data(),saved.size()),"host state accepted");for(int i=0;i<65;++i)check(instrument.get(i)==stable[i],"audible pad parameters restore independently of transient UI refresh");
 instrument.set(66,1);std::this_thread::sleep_for(std::chrono::milliseconds(30));auto first=instrument.internalSaveState();instrument.set(66,0);std::this_thread::sleep_for(std::chrono::milliseconds(30));check(instrument.get(66)==0,"command receives both toggle edges");
 check(instrument.info().uniqueId==MPC_FOURCC('K','5','b','r'),"permanent UID");
 std::cout<<checks<<" sampler checks passed\n";crate::fs::remove_all(dir);return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';crate::fs::remove_all(dir);return 1;}}
