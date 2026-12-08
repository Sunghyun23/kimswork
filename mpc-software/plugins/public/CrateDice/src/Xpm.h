// Native drum-program exporter. Original implementation, MIT.
// Decay, Normalize, Filter and pad Distortion are printed to PCM. Level/Pan/Tune/choke remain native.
// Baked distortion captures full-velocity timbre; later native velocity/tuning act after the printed FX.
#pragma once
#include "Core.h"
#include "Fx.h"
#include "dsp/wav.h"
#include <cstring>
namespace crate {
inline std::string xml(const std::string& s){std::string out;for(char c:s){switch(c){case '&':out+="&amp;";break;case '<':out+="&lt;";break;case '>':out+="&gt;";break;case '"':out+="&quot;";break;case '\'':out+="&apos;";break;default:if(static_cast<unsigned char>(c)>=32||c=='\n'||c=='\t')out+=c;}}return out;}
inline std::string fileName(std::string s){for(char&c:s)if(static_cast<unsigned char>(c)<32||std::string("/\\:*?\"<>|").find(c)!=std::string::npos)c='_';while(!s.empty()&&(s.back()=='.'||s.back()==' '))s.pop_back();if(s.empty()||s=="."||s=="..")s="Crate Kit";if(s.size()>96)s.resize(96);return s;}
inline fs::path uniquePath(const fs::path& folder,const std::string& name,const std::string& extension="") {auto stem=fileName(name);for(int i=0;i<10000;++i){auto path=folder/(stem+(i?" "+std::to_string(i+1):"")+extension);if(!fs::exists(path))return path;}throw std::runtime_error("Too many matching names");}
inline void pcm24(const fs::path& path,const dsp::WavData& wav,float decayMs,bool normalize=false,float filter=0,float distortion=0,float levelDb=0,int distortionMode=0){
    std::ofstream out(path,std::ios::binary);if(!out)throw std::runtime_error("Cannot create exported WAV");
    auto u16=[&](uint16_t n){out.put(char(n));out.put(char(n>>8));};auto u32=[&](uint32_t n){u16(uint16_t(n));u16(uint16_t(n>>16));};
    const auto ch=uint16_t(wav.numChannels());const auto bytes=uint32_t(wav.numFrames()*ch*3);out.write("RIFF",4);u32(36+bytes+(bytes&1));out.write("WAVEfmt ",8);u32(16);u16(1);u16(ch);u32(uint32_t(wav.sampleRate));u32(uint32_t(wav.sampleRate)*ch*3);u16(ch*3);u16(24);out.write("data",4);u32(bytes);
    float peak=0;for(const auto&c:wav.channels)for(float v:c)peak=std::max(peak,std::abs(v));const float gain=normalize?normalGain(peak):1.f;
    std::array<float,2> filtered{};const float coefficient=padFilterCoefficient(filter,wav.sampleRate),d=std::clamp(distortion,0.f,100.f)*.01f;
    DistortionStage shape;shape.begin(d,distortionMode,true);
    const float driveGain=d>0?std::pow(10.f,levelDb/20.f):1.f;
    const double factor=std::exp(-6.907755278982137/(decayMs*.001*wav.sampleRate));double envelope=1;
    for(size_t i=0;i<wav.numFrames();++i){const double edge=std::min(1.,double(i)/32.)*std::min(1.,double(wav.numFrames()-i)/64.);
        for(size_t c=0;c<wav.channels.size();++c){const double value=wav.channels[c][i];if(!std::isfinite(value)||std::abs(value)>1.00001)throw std::runtime_error("WAV has non-finite or out-of-range audio");float input=float(value*envelope*edge)*driveGain;filtered[c]+=coefficient*(input-filtered[c]);}
        float left=filtered[0]*gain,right=filtered[ch-1]*gain;shape.process(left,right,d,0);
        for(size_t c=0;c<wav.channels.size();++c){const double processed=(c?right:left)/driveGain;const auto sample=int32_t(std::lround(std::clamp(processed,-1.,1.)*8388607.));out.put(char(sample));out.put(char(sample>>8));out.put(char(sample>>16));}
        envelope*=factor;
    }
    if(bytes&1)out.put(0);out.flush();if(!out)throw std::runtime_error("Export WAV write failed");
}
// Duration is not a format limit: long one-shots remain valid within the byte budget.
// Preflight channels/decoded size before the SDK parser allocates sample buffers.
inline dsp::WavData boundedWav(const fs::path& file,size_t memoryBudget=128*1024*1024){
    const auto name=file.filename().string();std::error_code ec;const auto size=fs::file_size(file,ec);
    if(ec)throw std::runtime_error("Missing sample: "+name);
    if(size>16*1024*1024)throw std::runtime_error("Sample exceeds 16 MiB file limit: "+name);
    std::vector<uint8_t> bytes;if(!mpc::readFile(file.string(),bytes))throw std::runtime_error("Cannot read sample: "+name);
    auto bad=[&](){return std::runtime_error("Invalid WAV encoding: "+name);};
    if(bytes.size()<12||std::memcmp(bytes.data(),"RIFF",4)||std::memcmp(bytes.data()+8,"WAVE",4))throw bad();
    auto u16=[&](size_t p){return uint32_t(bytes[p])|(uint32_t(bytes[p+1])<<8);};
    auto u32=[&](size_t p){return u16(p)|(u16(p+2)<<16);};
    uint32_t format=0,channels=0,rate=0,bits=0;size_t audioBytes=0;
    for(size_t pos=12;pos+8<=bytes.size();){const size_t n=u32(pos+4),body=pos+8,available=bytes.size()-body;
        if(n>available)throw bad();
        if(!std::memcmp(bytes.data()+pos,"fmt ",4)&&n>=16){format=u16(body);channels=u16(body+2);rate=u32(body+4);bits=u16(body+14);if(format==0xfffe&&n>=26)format=u16(body+24);}
        else if(!std::memcmp(bytes.data()+pos,"data",4)){audioBytes=n;break;}
        pos=body+n+(n&1);
    }
    if(channels<1||channels>2)throw std::runtime_error("WAV must be mono or stereo: "+name);
    if(rate<8000||rate>192000)throw std::runtime_error("WAV rate must be 8-192 kHz: "+name);
    if(!((format==1&&(bits==8||bits==16||bits==24||bits==32))||(format==3&&bits==32)))throw bad();
    const size_t frameBytes=(bits/8)*channels,frames=audioBytes/frameBytes;
    if(!frames||audioBytes%frameBytes)throw bad();
    if(frames>memoryBudget/(channels*sizeof(float)))throw std::runtime_error("Kit exceeds 128 MiB sample memory: "+name);
    dsp::WavData wav;if(!dsp::parseWav(bytes,wav))throw bad();return wav;
}
inline std::string sampleIdentity(const dsp::WavData& wav,const Pad& pad,int index){
    uint64_t hash=14695981039346656037ull;auto byte=[&](uint8_t b){hash^=b;hash*=1099511628211ull;};
    auto word=[&](uint32_t n){for(int i=0;i<4;++i)byte(uint8_t(n>>(i*8)));};word(uint32_t(wav.sampleRate));word(uint32_t(wav.numFrames()));word(uint32_t(wav.numChannels()));uint32_t bits;std::memcpy(&bits,&pad.decay,4);word(bits);byte(pad.normalize?1:0);byte(uint8_t(pad.distortionMode));for(float value:{pad.filter,pad.distortion,pad.distortion>0?pad.level:0.f}){std::memcpy(&bits,&value,4);word(bits);}
    for(const auto&channel:wav.channels)for(float value:channel){std::memcpy(&bits,&value,4);word(bits);}
    std::string role=names[int(pad.role)];role.erase(std::remove(role.begin(),role.end(),' '),role.end());std::ostringstream text;text<<role<<index+1<<'_'<<std::hex<<std::setfill('0')<<std::setw(16)<<hash;return text.str();
}
inline fs::path exportXpm(const Kit& kit,const fs::path& destination,float masterDb=-6){
    validate(kit);if(!std::isfinite(masterDb)||masterDb<-60||masterDb>6)throw std::runtime_error("Invalid master level");
    if(fs::exists(destination))throw std::runtime_error("Export folder exists");auto stage=destination;stage+=".writing";if(fs::exists(stage))throw std::runtime_error("Export staging already exists");if(!fs::create_directory(stage))throw std::runtime_error("Export staging is busy");
    try{
        std::array<size_t,16> frames{};std::array<std::string,16> sampleNames{};size_t total=0;int assigned=0;
        for(int i=0;i<16;++i)if(!kit.pads[i].sample.empty()){
            auto wav=boundedWav(kit.pads[i].sample,128*1024*1024-total);total+=wav.numFrames()*size_t(wav.numChannels())*sizeof(float);if(total>128*1024*1024)throw std::runtime_error("Kit exceeds sample budget");
            const auto name=sampleIdentity(wav,kit.pads[i],i);pcm24(stage/(name+".wav"),wav,kit.pads[i].decay,kit.pads[i].normalize,kit.pads[i].filter,kit.pads[i].distortion,kit.pads[i].level,kit.pads[i].distortionMode);sampleNames[i]=name;frames[i]=wav.numFrames();++assigned;
        }
        if(!assigned)throw std::runtime_error("Assign samples before exporting");
        auto output=stage/(fileName(kit.name)+".xpm");std::ofstream out(output);if(!out)throw std::runtime_error("Cannot write XPM");
        auto element=[&](const char*name,const auto&value){out<<'<'<<name<<'>'<<value<<"</"<<name<<">\n";};
        out<<"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<MPCVObject><Version><File_Version>2.1</File_Version><Application>MPC-V</Application><Application_Version>3.10.1</Application_Version><Platform>Linux</Platform></Version>\n<Program type=\"Drum\">\n";
        element("ProgramName",xml(kit.name));element("Volume",std::pow(10.,masterDb/20.));element("Pan",.5);element("Mute","False");element("Solo","False");element("Program_Polyphony",0);out<<"<Instruments>\n";
        for(int pad=0;pad<128;++pad){const bool exists=pad<16&&!sampleNames[pad].empty();const auto settings=pad<16?kit.pads[pad]:Pad{};out<<"<Instrument number=\""<<pad+1<<"\">\n";
            element("Volume",std::pow(10.,settings.level/20.));element("Pan",(settings.pan+100)/200.);element("Mute","False");element("Solo","False");element("FilterType",2);element("Cutoff",1);element("Resonance",0);element("FilterEnvAmt",0);element("VolumeAttack",0);element("VolumeDecay",1);element("VolumeSustain",1);element("VolumeRelease",0);element("VolumeADEnvelope","False");element("VelocitySensitivity",1);element("TuneCoarse",0);element("TuneFine",0);element("Mono","True");element("Polyphony",1);element("ZonePlay",1);element("MuteGroup",settings.choke);element("TriggerMode",0);element("WarpEnable","False");out<<"<Layers>\n";
            for(int layer=1;layer<=4;++layer){const bool active=exists&&layer==1;out<<"<Layer number=\""<<layer<<"\">\n";element("Active",active?"True":"False");element("Volume",1);element("Pan",.5);const int coarse=int(settings.tune);element("TuneCoarse",coarse);element("TuneFine",int(std::lround((settings.tune-coarse)*100)));element("VelStart",0);element("VelEnd",127);element("RootNote",36+pad);element("KeyTrack","False");element("SampleName",active?sampleNames[pad]:"");element("SampleFile",active?sampleNames[pad]+".wav":"");element("SliceIndex",129);element("SliceStart",0);element("SliceEnd",active?frames[pad]:0);element("SampleStart",0);element("SampleEnd",active?frames[pad]:0);element("Direction",0);element("SliceLoop",0);out<<"</Layer>\n";}
            out<<"</Layers></Instrument>\n";
        }
        out<<"</Instruments><PadNoteMap>\n";for(int i=1;i<=128;++i)out<<"<PadNote number=\""<<i<<"\"><Note>"<<35+i<<"</Note></PadNote>\n";out<<"</PadNoteMap><PadGroupMap>\n";for(int i=1;i<=128;++i)out<<"<PadGroup number=\""<<i<<"\"><Group>0</Group></PadGroup>\n";out<<"</PadGroupMap></Program></MPCVObject>\n";out.flush();if(!out)throw std::runtime_error("XPM write failed");out.close();fs::rename(stage,destination);return destination/output.filename();
    }catch(...){std::error_code ec;fs::remove_all(stage,ec);throw;}
}
} // namespace crate
