// MPC 3 project writer. Neutral serialization schema authored on a blank QA project.
// No stock sound, third-party effect state or personal project content is embedded. MIT.
#pragma once
#include "Xpm.h"
#include "PadPattern.h"
#include "PatternMidi.h"
#include "ProjectJson.h"
namespace crate {
inline ProjectJson projectEvents(const PerformancePattern& pattern){
    auto events=ProjectJson::array();const int end=pattern.bars*3840;
    for(int i=0;i<pattern.count;++i){const auto& h=pattern.hits[i];if(h.lane<0||h.lane>=16||!std::isfinite(h.beat)||!std::isfinite(h.velocity))throw std::runtime_error("Invalid project note");
        auto event=ProjectJson::parse(R"JSON({"version":2,"time":0,"type":3,"channel":0,"selected":false,"muted":false,"invented":false,"note":{"version":1,"note":36,"velocity":1,"length":60,"probability":100,"ratchet":1,"articulation":197,"EnumCerealisationWrapper(selectedModifierType)":"Tuning (coarse)"}})JSON");
        event["time"]=std::clamp(int(std::lround(h.beat*960)),0,end-1);auto&note=event["note"];note["note"]=36+h.lane;note["velocity"]=double(std::clamp(int(std::lround(h.velocity*127)),1,127))/127.;
        int next=end;for(int k=i+1;k<pattern.count;++k)if(pattern.hits[k].lane==h.lane){next=std::clamp(int(std::lround(pattern.hits[k].beat*960)),0,end);break;}
        const int tick=std::stoi(event["time"].value);note["length"]=std::max(1,std::min(60,next-tick-1));
        for(int k=0;k<16;++k){note["modifierValue"+std::to_string(k)]=k==6?1.:k==0||k==1||k==5?.5:0.;note["modifierActiveState"+std::to_string(k)]=false;}events.items.push_back(std::move(event));
    }return events;
}
inline fs::path exportProject(const Kit& source,const PerformancePattern& pattern,double bpm,const fs::path& destination,float level,const fs::path& schema){
    if(pattern.count<=0||pattern.count>int(pattern.hits.size())||pattern.bars<1||pattern.bars>12||!std::isfinite(bpm)||bpm<40||bpm>240)throw std::runtime_error("Load a kit and generate a pattern first");
    std::ifstream input(schema);if(!input||fs::file_size(schema)>4*1024*1024)throw std::runtime_error("Project schema missing; reinstall complete plugin folder");std::string text((std::istreambuf_iterator<char>(input)),{});auto document=ProjectJson::parse(text);
    if(fs::exists(destination))throw std::runtime_error("Project folder exists");auto stage=destination;stage+=".writing";if(!fs::create_directory(stage))throw std::runtime_error("Project staging already exists");
    try{
        auto kit=source;kit.name=fileName(source.name);const auto name=kit.name;auto data=stage/(name+"_[ProjectData]");exportXpm(kit,data,level);
        auto&root=document["data"];root["masterTempo"]=bpm;root["masterTempoEnabled"]=false;root["currentTrackIndex"]=0;root["currentSequence"]=0;
        auto&track=root["tracks"].at(0);track["name"]=name;track["length"]=pattern.bars*3840;track["lengthFollowsSequenceLength"]=true;
        auto&program=track["program"];program["name"]=name;program["mixable"]["volume"]=std::sqrt(std::pow(10.,level/20.)/2.);program["samples"]=ProjectJson::array();root["samples"]=ProjectJson::array();
        auto base=program["drum"]["instruments"].at(0);auto instruments=ProjectJson::array();
        for(int pad=0;pad<128;++pad){auto inst=base;for(auto&layer:inst["layersv"].items){layer["active"]=false;layer["sampleName"]="";layer["sampleFile"]="";}
            if(pad<16&&!kit.pads[pad].sample.empty()){
                const auto&p=kit.pads[pad];auto wav=boundedWav(p.sample);auto id=sampleIdentity(wav,p,pad);auto file=id+".wav";
                auto sample=ProjectJson::parse(R"JSON({"version":1,"name":"","path":"","loadImpl":0,"metadata":{"tempo":0,"rootNote":60,"tune":0,"key":""}})JSON");sample["name"]=id;sample["path"]=file;root["samples"].items.push_back(sample);program["samples"].items.push_back(sample);
                inst["mixable"]["volume"]=std::sqrt(std::pow(10.,p.level/20.)/2.);inst["mixable"]["pan"]=(p.pan+100.)/200.;inst["coarseTune"]=int(p.tune);inst["fineTune"]=int(std::lround((p.tune-int(p.tune))*100));inst["whichMuteGroup"]=p.choke;inst["triggerMode"]=0;
                auto&layer=inst["layersv"].at(0);layer["active"]=true;layer["sampleName"]=id;layer["sampleFile"]=file;layer["sampleStart"]=0;layer["sampleEnd"]=int(wav.numFrames());layer["sliceInfo"]["Start"]=0;layer["sliceInfo"]["End"]=int(wav.numFrames());layer["sliceIndex"]=129;
                // XPM export already prints Decay/Normalize/Filter/Distortion.
                auto&env=inst["synthSection"]["ampEnvelope"];env["Attack"]["value0"]=0.;env["Sustain"]["value0"]=1.;env["AD"]["value0"]=false;env["OneShot"]["value0"]=true;
            }instruments.items.push_back(std::move(inst));
        }program["drum"]["instruments"]=std::move(instruments);
        const int end=pattern.bars*3840;auto seq=ProjectJson::parse(R"JSON({"key":0,"value":{"version":5,"name":"","bpm":100,"lengthBars":1,"loopStartBar":0,"loopEndBar":1,"loop":true,"tempoEnable":true,"transposition":0,"smpteStart":{"hours":0,"mins":0,"secs":0,"frames":0,"subframes":0},"timeSignatureTrack":{"timeSignatures":[{"beatsPerBar":4,"beatLength":960,"barStart":0}]},"trackClipMaps":[],"seqEventList":{"length":9223372036854775807,"events":[],"version":2,"quantisation":{"version":1,"pulses":0,"swing":0,"strength":1},"numFilterTypes":32},"locators":{"version":1,"positions":[],"names":[],"colours":[]},"lengthPulses":3840,"loopStartPulses":0,"loopEndPulses":3840,"autoSelectTrackIndex":0}})JSON");
        auto&value=seq["value"];value["name"]=name;value["bpm"]=bpm;value["lengthBars"]=pattern.bars;value["loopEndBar"]=pattern.bars;value["lengthPulses"]=end;value["loopEndPulses"]=end;
        for(int i=0;i<6;++i){value["locators"]["positions"].items.push_back(ProjectJson::parse(R"JSON({"bar":-1,"beat":-1,"pulse":-1})JSON"));value["locators"]["names"].items.push_back("");value["locators"]["colours"].items.push_back(0);}
        auto clip=ProjectJson::parse(R"JSON({"key":"","value":{"version":3,"launchQuantisation":1,"startPulses":0,"endPulses":3840,"loopStartPulses":0,"loopEndPulses":3840,"loop":true,"legato":true,"launch":0,"name":"","colour":0,"eventList":{"length":9223372036854775807,"events":[],"version":2,"quantisation":{"version":1,"pulses":0,"swing":0,"strength":1},"numFilterTypes":32},"perClipParameterValues":{"perClipParameterValues":[]},"timeSignatureList":{"timeSignatures":[{"beatsPerBar":4,"beatLength":960,"barStart":0}]}}})JSON");
        clip["key"]=name;auto&cv=clip["value"];cv["name"]=name;cv["endPulses"]=end;cv["loopEndPulses"]=end;cv["eventList"]["events"]=projectEvents(pattern);auto row=ProjectJson::array();row.items.push_back(std::move(clip));value["trackClipMaps"].items.push_back(std::move(row));root["sequences"]=ProjectJson::array();root["sequences"].items.push_back(std::move(seq));
        // Native drum notes use A1-A16=36-51, independent of plugin input layout.
        std::array<int,16> pads{};for(int i=0;i<16;++i)pads[i]=i;writePatternMidi(pattern,pads,1,bpm,data/(name+".mid"),pattern.bars);
        writeProjectGzip("ACVS\n3.10.1.12\nSerialisableProjectData\njson\nLinux\n"+document.dump(),(stage/(name+".xpj")).string());
        std::ofstream readme(stage/"READ ME.txt");readme<<"Open the XPJ in MPC 3. Keep its _[ProjectData] folder beside it.\nEditable native Drum track, samples, BPM and current generated notes. XPM and MIDI are also provided.\nPad FX are printed as for XPM export. Crate Dice master FX and room sends are not recreated as native effects. Use WAV PATTERN + FX for the complete processed sound.\n";readme.flush();if(!readme)throw std::runtime_error("Project instructions write failed");readme.close();
        fs::rename(stage,destination);return destination/(name+".xpj");
    }catch(...){std::error_code ec;fs::remove_all(stage,ec);throw;}
}
} // namespace crate
