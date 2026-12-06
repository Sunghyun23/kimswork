// Crate Dice: bounded one-shot sampler. Catalog/decode/randomization run off audio thread.
#include "mpc_plugin.h"
#include "dsp/wav.h"
#include "Core.h"
#include <atomic>
#include <chrono>
#include <memory>
#include <mutex>
#include <thread>
namespace {
constexpr int stride=4, selectParam=65, rollParam=66, reloadParam=68;
struct Bank {crate::Kit kit;std::array<dsp::WavData,16> wav;};
struct Voice {double head=0;float velocity=0,env=0;bool active=false;};
mpc::PluginInfo identity(){mpc::PluginInfo i;i.name="Crate Dice";i.vendor="kim";i.uniqueId=MPC_FOURCC('K','5','b','r');i.version=100;i.isInstrument=true;i.numInputs=0;i.numOutputs=2;i.wantsMidi=true;return i;}
}
class CrateDice final:public mpc::Plugin {
    std::mutex control;
    crate::Catalog catalog;
    std::vector<crate::Source> sources;
    crate::Kit model=crate::emptyKit();
    std::unique_ptr<Bank> owner;
    std::vector<std::unique_ptr<Bank>> retired;
    std::atomic<Bank*> published{nullptr},hazard{nullptr};
    Bank* audioBank=nullptr;
    std::array<Voice,16> voices{};
    std::atomic<unsigned> commands{0};
    std::array<std::atomic<bool>,3> commandLevel{};
    std::atomic<bool> finish{false};
    std::thread worker;
    uint32_t sequence=0;
    std::string status="No library loaded";
    std::string kitPath()const {if(const char*v=std::getenv("CRATE_DICE_KIT"))return v;return mpc::contentPath("Kit.cdkit");}
    void readSources(){
        sources.clear();std::ifstream f(mpc::contentPath("Sources.txt"));std::string line;
        while(sources.size()<32&&std::getline(f,line)){if(!line.empty()&&line.back()=='\r')line.pop_back();if(!line.empty()&&line.front()!='#')sources.push_back({line,true});}
        catalog=crate::scan(sources);
    }
    void publish(){
        auto next=std::make_unique<Bank>();next->kit=model;size_t remaining=128*1024*1024;
        int loaded=0;
        for(int i=0;i<16;++i)if(!model.pads[i].sample.empty()){
            const auto& file=model.pads[i].sample;std::error_code ec;auto bytes=crate::fs::file_size(file,ec);
            if(ec||bytes>16*1024*1024||bytes>remaining)continue;
            // Bound decoded memory before using the SDK loader (malformed channel/rate metadata too).
            std::vector<uint8_t> raw;if(!mpc::readFile(file.string(),raw))continue;
            dsp::WavData wav;if(!dsp::parseWav(raw,wav)||wav.numChannels()>2||wav.sampleRate<8000||wav.sampleRate>192000||wav.numFrames()>size_t(wav.sampleRate*16))continue;
            bool finite=true;for(const auto&channel:wav.channels)for(float value:channel)if(!std::isfinite(value))finite=false;if(!finite)continue;
            size_t decoded=wav.numFrames()*size_t(wav.numChannels())*sizeof(float);if(decoded>remaining)continue;
            remaining-=decoded;next->wav[i]=std::move(wav);++loaded;
        }
        if(owner)retired.push_back(std::move(owner));owner=std::move(next);
        published.store(owner.get(),std::memory_order_seq_cst);
        const auto* inUse=hazard.load(std::memory_order_seq_cst);
        retired.erase(std::remove_if(retired.begin(),retired.end(),[&](const auto&b){return b.get()!=inUse;}),retired.end());
        status=std::to_string(loaded)+" pads ready; "+std::to_string(catalog.samples.size())+" catalog files";
    }
    void run(){while(!finish.load()){
        if(commands.load()){std::lock_guard<std::mutex> lock(control);const unsigned work=commands.exchange(0);try{
            if(work&4){readSources();if(crate::fs::is_regular_file(kitPath()))model=crate::loadKit(kitPath());}

            for(int i=0;i<16;++i){auto& pad=model.pads[i];pad.level=get(1+i*stride);pad.tune=get(2+i*stride);pad.decay=get(3+i*stride);pad.locked=getBool(4+i*stride);}
            if(work&2)for(int i=0;i<16;++i)set(4+i*stride,0);
            if(work&1){const auto report=crate::roll(model,catalog,++sequence);(void)report;}
            publish();
        }catch(const std::exception&e){status=e.what();}}
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }}
public:
    CrateDice():Plugin(identity()){
        addParam(mpc::floatParam("master","Master",-60,0,-6,"dB",1));
        for(int i=0;i<16;++i){const auto n=std::to_string(i+1);addParam(mpc::floatParam(("level_"+n).c_str(),("Level "+n).c_str(),-60,6,-6,"dB",1));addParam(mpc::floatParam(("tune_"+n).c_str(),("Tune "+n).c_str(),-24,24,0,"st",1));addParam(mpc::floatParam(("decay_"+n).c_str(),("Decay "+n).c_str(),5,16000,2000,"ms",0));addParam(mpc::boolParam(("lock_"+n).c_str(),("Lock "+n).c_str(),false));}
        addParam(mpc::intParam("selected_pad","Selected Pad",1,16,1));
        addParam(mpc::boolParam("roll_kit","Roll Kit",false));addParam(mpc::boolParam("unlock_all","Unlock All",false));addParam(mpc::boolParam("reload_library","Reload",false));
        readSources();if(crate::fs::is_regular_file(kitPath())){try{model=crate::loadKit(kitPath());for(int i=0;i<16;++i){set(1+i*stride,model.pads[i].level);set(2+i*stride,model.pads[i].tune);set(3+i*stride,model.pads[i].decay);set(4+i*stride,model.pads[i].locked?1:0);}}catch(const std::exception&e){status=e.what();}}
        publish();std::vector<float> init;for(int i=0;i<numParams();++i)init.push_back(get(i));addProgram("Empty Kit",init);
        worker=std::thread([this]{run();});
    }
    ~CrateDice()override{finish.store(true);if(worker.joinable())worker.join();}
    void parameterChanged(int i,float value)override{if(i<rollParam||i>reloadParam)return;const bool next=value>=.5f;if(commandLevel[size_t(i-rollParam)].exchange(next)!=next)commands.fetch_or(1u<<unsigned(i-rollParam));}
    void reset()override{for(auto&v:voices)v.active=false;}
    void saveExtraState(std::vector<uint8_t>& out)override{
        std::lock_guard<std::mutex> lock(control);std::ostringstream s;
        auto saved=model;for(int i=0;i<16;++i){saved.pads[i].level=get(1+i*stride);saved.pads[i].tune=get(2+i*stride);saved.pads[i].decay=get(3+i*stride);saved.pads[i].locked=getBool(4+i*stride);}
        crate::encodeKit(saved,s);const auto str=s.str();out.assign(str.begin(),str.end());
    }
    void loadExtraState(const uint8_t*data,size_t size)override{
        if(size>262144)return;std::lock_guard<std::mutex> lock(control);try{std::istringstream in(std::string(reinterpret_cast<const char*>(data),size));model=crate::decodeKit(in);commands.store(8);}catch(const std::exception&e){status=e.what();commands.store(0);}
    }
    bool formatValue(int i,float value,std::string&out)override{
        if(i!=selectParam)return false;std::lock_guard<std::mutex> lock(control);const int pad=mpc::clamp(int(std::lround(value))-1,0,15);out=std::to_string(pad+1)+" "+crate::names[int(model.pads[pad].role)]+": "+(model.pads[pad].sample.empty()?"Empty":model.pads[pad].sample.stem().string());return true;
    }
    void process(mpc::ProcessContext& c)override{
        Bank*bank;do{bank=published.load(std::memory_order_seq_cst);hazard.store(bank,std::memory_order_seq_cst);}while(bank!=published.load(std::memory_order_seq_cst));
        if(bank!=audioBank){reset();audioBank=bank;}
        if(!bank){hazard.store(nullptr,std::memory_order_seq_cst);return;}
        std::array<double,16> increment;std::array<float,16> gain,decay;
        for(int p=0;p<16;++p){increment[p]=bank->wav[p].sampleRate/c.sampleRate*std::pow(2.,get(2+p*stride)/12.);gain[p]=std::pow(10.f,get(1+p*stride)/20.f);decay[p]=std::exp(-6.907755f/(get(3+p*stride)*.001f*float(c.sampleRate)));}
        const float master=std::pow(10.f,get(0)/20.f);int midi=0;
        for(int frame=0;frame<c.numFrames;++frame){
            while(midi<c.numMidiEvents&&c.midi[midi].sampleOffset<=frame){const auto&e=c.midi[midi++];
                if(e.isAllNotesOff())reset();
                if(e.isNoteOn()&&e.note()>=36&&e.note()<52){const int pad=e.note()-36;const int choke=bank->kit.pads[pad].choke;if(choke)for(int j=0;j<16;++j)if(bank->kit.pads[j].choke==choke)voices[j].active=false;voices[pad]={0,e.velocity()/127.f,1,true};}
            }
            float left=0,right=0;
            for(int p=0;p<16;++p){auto&v=voices[p];if(!v.active)continue;const auto&w=bank->wav[p];const size_t index=size_t(v.head);if(index>=w.numFrames()||v.env<.00005f){v.active=false;continue;}
                const auto next=std::min(index+1,w.numFrames()-1);const float fract=float(v.head-index);const float edge=std::min(1.f,float(v.head/32.))*std::min(1.f,float((w.numFrames()-v.head)/64.));const float amp=v.velocity*v.env*gain[p]*master*edge;
                const auto&l=w.channels[0];const auto&r=w.channels[w.numChannels()>1?1:0];left+=(l[index]+(l[next]-l[index])*fract)*amp;right+=(r[index]+(r[next]-r[index])*fract)*amp;v.head+=increment[p];v.env*=decay[p];
            }
            c.outputs[0][frame]=mpc::clamp(left,-1.f,1.f);c.outputs[1][frame]=mpc::clamp(right,-1.f,1.f);
        }
        hazard.store(nullptr,std::memory_order_seq_cst);
    }
};
MPC_PLUGIN_ENTRY(CrateDice)
