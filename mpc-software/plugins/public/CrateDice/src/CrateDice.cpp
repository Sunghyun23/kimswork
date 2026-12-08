// Crate Dice. UI -> bounded worker mailbox -> immutable audio banks. MIT.
#include "mpc_plugin.h"
#include "Core.h"
#include "AudioMix.h"
#include "Xpm.h"
#include "Project.h"
#include "Browser.h"
#include "PadNotes.h"
#include "Pattern.h"
#include "PatternMidi.h"
#include "PadPattern.h"
#include "StepEditor.h"
#include "PatternBreak.h"
#include "EndFill.h"
#include "HostRecordGate.h"
#include "Parameters.h"
#include <atomic>
#include <chrono>
#include <memory>
#include <mutex>
#include <thread>
#include <pthread.h>
namespace {
constexpr int stride=4, selectParam=65, rollParam=66, reloadParam=68;
thread_local bool internalChange=false;
struct InternalScope{bool old=internalChange;InternalScope(){internalChange=true;}~InternalScope(){internalChange=old;}};
using Bank=crate::AudioBank;
using Voice=crate::AudioVoice;
mpc::PluginInfo identity(){mpc::PluginInfo i;i.name="Crate Dice";i.vendor="kim";i.uniqueId=MPC_FOURCC('K','5','b','r');i.version=901;i.isInstrument=true;i.numInputs=0;i.numOutputs=2;i.wantsMidi=true;return i;}
std::string caption(std::string s,size_t limit=30){if(s.size()<=limit)return s;return s.substr(0,limit/2-2)+"..."+s.substr(s.size()-(limit-limit/2-1));}
}
class CrateDice final:public mpc::Plugin{
    // Only short snapshot/mailbox operations use this mutex. Never held during I/O or audio.
    std::mutex control;
    crate::Kit cachedKit=crate::emptyKit();std::array<std::string,crate::Count> captions{};std::string pendingRestore;std::array<uint32_t,crate::Count> restoreCutoff{};
    std::atomic<bool> restoreReady{false},restoring{false},workerActive{false},finish{false};
    std::array<std::atomic<float>,crate::Count> observedValues{};
    std::array<std::atomic<uint32_t>,crate::Count> events{};std::array<std::atomic<uint32_t>,crate::Count> seen{};
    std::array<std::atomic<bool>,crate::Count> commandLevels{},changed{};std::atomic<bool> pendingNotifications{false};std::atomic_flag flushing=ATOMIC_FLAG_INIT;
    std::array<std::atomic<uintptr_t>,16> renderThreads{};std::atomic<bool> renderOverflow{false};
    crate::Catalog catalog;std::vector<crate::Source> sources;crate::Kit model=crate::emptyKit();crate::Browser browser;
    std::vector<size_t> sampleItems;size_t listPage=0;int view=0,purpose=0;bool dirty=false,saveArmed=false;
    crate::fs::path outputFolder,currentKit;std::string editName="Crate Kit",message="Add a source folder to begin";
    uint32_t sequence=0,revision=0,rhythmDiceSerial=0;std::array<std::atomic<int>,4> editorRequested{};std::array<uint32_t,16> copiedBar{};bool hasCopiedBar=false;
    std::unique_ptr<Bank> owner;std::vector<std::unique_ptr<Bank>> retired;std::atomic<Bank*> published{nullptr},hazard{nullptr};
    Bank* audioBank=nullptr;uint64_t bankRevision=0,audioGeneration=0;std::array<Voice,16> voices{};std::unique_ptr<crate::FxRack> fx=std::make_unique<crate::FxRack>();crate::HeldRepeat repeater;int audioLayout=-1;double previewBeat=0;groove::HostRecordGate recordGate;
    std::array<std::atomic<uint32_t>,16> hitEvents{};std::array<int,16> hitLife{};
    std::unique_ptr<crate::PerformancePattern> audioPattern=std::make_unique<crate::PerformancePattern>(),workerPattern=std::make_unique<crate::PerformancePattern>();
    std::unique_ptr<crate::OneBarPerformancePattern> workerScratch=std::make_unique<crate::OneBarPerformancePattern>();
    std::atomic<uint64_t> patternRevision{1};
    // Coalesce live edits on the worker; the audio thread only reads immutable plans.
    std::array<float,crate::Count> appliedPattern{};
    std::array<bool,crate::Count> liveChanges{};std::atomic<bool> livePending{false};
    std::chrono::steady_clock::time_point nextLiveApply{};
    struct PlaybackPattern { crate::PerformancePattern phrase; uint32_t seed=1; crate::BreakPlan breaks; };
    crate::BreakPlan workerBreaks;crate::BreakGate breakGate;std::atomic<bool> breakActivity{false};
    std::unique_ptr<PlaybackPattern> patternOwner;
    std::vector<std::unique_ptr<PlaybackPattern>> retiredPatterns;
    std::atomic<PlaybackPattern*> publishedPattern{nullptr},patternHazard{nullptr};
    uint64_t publishedPatternRevision=0,publishedPatternBank=0;uint16_t copiedBreak=0;bool hasCopiedBreak=false;
    double publishedPatternBpm=-1;uint64_t patternBuilds=0;
    float applied(int i)const{return appliedPattern[size_t(i)];}
    int appliedInt(int i)const{return int(std::lround(applied(i)));}
    bool appliedBool(int i)const{return applied(i)>=.5f;}
    static bool generatedParameter(int i){return ((i>=crate::FillLength&&i<=crate::FillSeed)||patternParameter(i)||(i>=crate::BreakTrackLength&&i<=crate::BreakTrackPlacement)||i==crate::BreakSeed)&&i!=crate::PatternTempo&&i!=crate::PatternFollow&&i!=crate::PatternPreview&&i!=crate::BreakTrackOn&&!(i>=crate::BreakSteps0&&i<crate::BreakStepsEnd)&&!(i>=crate::EditorData0&&i<crate::EditorDataEnd);}
    static bool liveParameter(int i){
        if(i>=crate::PatternRule0&&i<=crate::PatternSwing)return true;
        if(i==crate::PatternHumanize||i==crate::PatternAccent||i==crate::PatternMode)return true;
        if(i>=crate::PatternPad0&&i<crate::PatternPadEnd){int field=(i-crate::PatternPad0)%5;return field==0||field==2||field==4;}
        return (i>=crate::PatternLength0&&i<crate::PatternLengthEnd)||(i>=crate::PatternDensity0&&i<crate::PatternDensityEnd)||(i>=crate::BreakTrackLength&&i<=crate::BreakTrackPlacement)||(i>=crate::FillLength&&i<=crate::FillTarget);
    }
    bool applyLiveEdits(bool force=false){
        if(!livePending.load()||(!force&&std::chrono::steady_clock::now()<nextLiveApply))return false;
        // Keep other drums' existing timing windows. Changing one division or
        // enabling a lane must not redistribute every auxiliary instrument.
        uiPattern();const auto windows=workerScratch->ownerMasks;
        bool changedPlan=false,breakChanged=false,modeChanged=false;std::array<bool,16> newWindows{};
        for(int i=0;i<crate::Count;++i)if(liveChanges[i]){
            liveChanges[i]=false;if(get(i)==appliedPattern[i])continue;
            changedPlan=true;modeChanged|=i==crate::PatternMode;
            if(i>=crate::PatternPad0&&i<crate::PatternPadEnd){int field=(i-crate::PatternPad0)%5;int pad=(i-crate::PatternPad0)/5;newWindows[pad]|=field==4||((field==0||field==2)&&appliedPattern[i]<=0&&get(i)>0);}
            breakChanged|=i>=crate::BreakTrackLength&&i<=crate::BreakTrackPlacement;
            appliedPattern[i]=get(i);
        }
        livePending.store(false);
        if(!changedPlan)return false;
        for(int pad=0;pad<16;++pad){int ownerId=crate::PatternOwner0+pad;
            auto mask=modeChanged||newWindows[pad]?0:windows[pad];
            appliedPattern[ownerId]=float(mask);put(ownerId,float(mask));
        }
        if(breakChanged){auto mask=crate::randomBreakTrack(cratePatternBars(appliedInt(crate::BreakTrackLength)),appliedInt(crate::BreakTrackGap),appliedInt(crate::BreakTrackCount),appliedInt(crate::BreakTrackPlacement)==1,uint32_t(appliedInt(crate::BreakSeed)));for(int i=0;i<64;++i)put(crate::BreakSteps0+i,(mask[i/16]&(1u<<(i%16)))?1:0);}
        patternRevision.fetch_add(1,std::memory_order_relaxed);
        nextLiveApply=std::chrono::steady_clock::now()+std::chrono::milliseconds(50);
        message="Rhythm updated; seeds kept";return true;
    }
    void commitPattern(int lane=-1){
        for(int i=0;i<crate::Count;++i)if(generatedParameter(i)){
            if((lane>=0||getBool(crate::FillLock))&&(i>=crate::FillLength&&i<=crate::FillSeed))continue;
            if((lane>=0||getBool(crate::BreakTrackLock))&&((i>=crate::BreakTrackLength&&i<=crate::BreakTrackPlacement)||i==crate::BreakSeed))continue;
            int owner=-1;
            if(i>=crate::PatternPad0&&i<crate::PatternPadEnd)owner=(i-crate::PatternPad0)/5;
            if(i>=crate::PatternLength0&&i<crate::PatternLengthEnd)owner=i-crate::PatternLength0;
            if(i>=crate::PatternDensity0&&i<crate::PatternDensityEnd)owner=(i-crate::PatternDensity0)/2;
            if(i>=crate::PatternOwner0&&i<crate::PatternOwnerEnd)owner=i-crate::PatternOwner0;
            if(i>=crate::OwnSeed0&&i<crate::OwnSeedEnd)owner=i-crate::OwnSeed0;
            if(i>=crate::LaneVariation0&&i<crate::LaneVariationEnd)owner=i-crate::LaneVariation0;
            if(lane<0||owner<0||owner==lane)appliedPattern[i]=get(i);
        }
        patternRevision.fetch_add(1,std::memory_order_relaxed);
    }
    uint64_t laneRhythmSignature(int pad){uint64_t h=1469598103934665603ULL;auto&pattern=uiPattern();for(int n=0;n<pattern.count;++n)if(pattern.hits[n].lane==pad){auto tick=uint64_t(std::llround(pattern.hits[n].beat*1000000.));h=(h^tick)*1099511628211ULL;}return h;}
    void publishPlaybackPattern(){
        auto&phrase=uiPattern();const auto rev=workerPatternRevision;
        if(patternOwner&&publishedPatternRevision==rev&&publishedPatternBank==bankRevision&&publishedPatternBpm==workerPatternBpm)return;
        auto next=std::make_unique<PlaybackPattern>();next->phrase=phrase;next->seed=uint32_t(appliedInt(crate::PatternSeed));next->breaks=workerBreaks;
        if(patternOwner)retiredPatterns.push_back(std::move(patternOwner));patternOwner=std::move(next);
        publishedPattern.store(patternOwner.get(),std::memory_order_seq_cst);
        auto*inUse=patternHazard.load(std::memory_order_seq_cst);
        retiredPatterns.erase(std::remove_if(retiredPatterns.begin(),retiredPatterns.end(),[&](const auto&p){return p.get()!=inUse;}),retiredPatterns.end());
        publishedPatternRevision=rev;publishedPatternBank=bankRevision;publishedPatternBpm=workerPatternBpm;
    }
    std::atomic<int> inputSelectedPad{-1};
    std::atomic<uint32_t> midiInputSerial{0},midiInputPacked{0};
    bool diagnosticEnabled=false;std::string diagnosticPrevious;std::vector<std::string> diagnosticLines;
    void diagnosticSnapshot(int receivedPad)noexcept{
        if(!diagnosticEnabled)return;
        try{const auto serial=midiInputSerial.load(std::memory_order_acquire),packed=midiInputPacked.load(std::memory_order_relaxed);
            std::string key=std::to_string(serial)+":"+std::to_string(getInt(selectParam))+":"+std::to_string(getInt(crate::EditorPage))+":"+std::to_string(events[selectParam].load())+":"+std::to_string(seen[selectParam].load());if(key==diagnosticPrevious)return;diagnosticPrevious=key;
            std::string line="note_ons="+std::to_string(serial)+" last_note="+std::to_string(serial?int(packed&255):-1)+" channel="+std::to_string((packed>>8)&15)+" mapped_pad="+std::to_string(int((packed>>16)&255))+" mailbox_pad="+std::to_string(receivedPad+1)+" selected_pad="+std::to_string(selected()+1)+" page="+std::to_string(getInt(crate::EditorPage)+1)+" events="+std::to_string(events[selectParam].load())+" seen="+std::to_string(seen[selectParam].load())+" layout="+std::to_string(getInt(crate::PadLayout))+" revision="+std::to_string(revision);
            if(diagnosticLines.size()==64)diagnosticLines.erase(diagnosticLines.begin());diagnosticLines.push_back(std::move(line));std::ofstream file(mpc::contentPath("QA/MidiSelection.txt"));for(const auto&row:diagnosticLines)file<<row<<'\n';
        }catch(...){diagnosticEnabled=false;}
    }


    static bool patternParameter(int i){return (i>=crate::LaneVariation0&&i<crate::LaneVariationEnd)||i==crate::BreakTrackOn||(i>=crate::BreakSteps0&&i<crate::BreakStepsEnd)||(i>=crate::PatternRule0&&i<=crate::PatternSeed)||i==crate::PatternHumanize||i==crate::PatternAccent||i==crate::PatternMode||(i>=crate::PatternPad0&&i<crate::PatternPadEnd)||(i>=crate::PatternLength0&&i<crate::PatternLengthEnd)||(i>=crate::EditorData0&&i<crate::EditorDataEnd)||(i>=crate::PatternDensity0&&i<crate::PatternDensityEnd)||(i>=crate::PatternOwner0&&i<crate::PatternOwnerEnd)||(i>=crate::OwnSeed0&&i<crate::OwnSeedEnd);}
    uint64_t workerPatternRevision=0,workerBankRevision=0;uint16_t workerAvailable=0;double workerPatternBpm=-1;
    std::atomic<uint32_t> playbackCursor{0};std::atomic<double> lastPatternBpm{100};std::atomic<uint32_t> preview{0};std::thread worker;
    bool testMode=std::getenv("CRATE_DICE_TEST_MODE")!=nullptr;
    crate::fs::path kitPath()const{if(const char*v=std::getenv("CRATE_DICE_KIT"))return v;return mpc::contentPath("Kit.cdkit");}
    crate::fs::path kitFolder()const{return mpc::contentPath("Kits");}
    int selected()const{return mpc::clamp(getInt(selectParam)-1,0,15);}
    void markChanged(int i){changed[size_t(i)].store(true,std::memory_order_relaxed);pendingNotifications.store(true,std::memory_order_release);}
    void put(int i,float value){InternalScope scope;const auto before=getNormalised(i);set(i,value);if(before!=getNormalised(i)){markChanged(size_t(i));if(i==crate::BreakTrackOn||(i>=crate::BreakSteps0&&i<crate::BreakStepsEnd)||(i>=crate::EditorData0&&i<crate::EditorDataEnd))patternRevision.fetch_add(1,std::memory_order_relaxed);}}
    void pullPadValues(){for(int i=0;i<16;++i){auto&p=model.pads[i];p.level=get(1+i*stride);p.tune=get(2+i*stride);p.decay=get(3+i*stride);p.locked=getBool(4+i*stride);p.pan=get(crate::PadFx0+i*4);p.filter=get(crate::PadFx0+i*4+1);p.send=get(crate::PadFx0+i*4+2);p.normalize=getBool(crate::PadFx0+i*4+3);p.distortion=get(crate::PadDist0+i);p.distortionMode=getInt(crate::PadDistMode0+i);p.repeat=getBool(crate::PadRepeat0+i*5);p.repeatRate=getInt(crate::PadRepeat0+i*5+1);p.repeatSwing=get(crate::PadRepeat0+i*5+2);p.repeatAccent=get(crate::PadRepeat0+i*5+3);p.repeatHumanize=get(crate::PadRepeat0+i*5+4);}}
    void pushPadValues(){for(int i=0;i<16;++i){auto&p=model.pads[i];put(1+i*stride,p.level);put(2+i*stride,p.tune);put(3+i*stride,p.decay);put(4+i*stride,p.locked?1:0);put(crate::PadFx0+i*4,p.pan);put(crate::PadFx0+i*4+1,p.filter);put(crate::PadFx0+i*4+2,p.send);put(crate::PadFx0+i*4+3,p.normalize?1:0);put(crate::PadDist0+i,p.distortion);put(crate::PadDistMode0+i,float(p.distortionMode));put(crate::PadRepeat0+i*5,p.repeat?1:0);put(crate::PadRepeat0+i*5+1,float(p.repeatRate));put(crate::PadRepeat0+i*5+2,p.repeatSwing);put(crate::PadRepeat0+i*5+3,p.repeatAccent);put(crate::PadRepeat0+i*5+4,p.repeatHumanize);}}
    void refreshPool(){sampleItems.clear();const auto&p=model.pads[selected()];for(size_t i=0;i<catalog.samples.size();++i){const auto&s=catalog.samples[i];if(crate::loopSample(s)&&!(view==3&&getBool(crate::AllSamples)))continue;if(((view==3&&getBool(crate::AllSamples))||p.role==crate::Role::Unknown||s.role==p.role)&&(p.source.empty()||s.root==p.source))sampleItems.push_back(i);}}
    void scanSources(){
        message="Scanning source folders...";put(crate::Busy,1);publishUI(false);catalog=crate::scan(sources);
        // A saved/manual pad role is an explicit hint for that file, not an acoustic guess.
        for(const auto&p:model.pads)if(!p.sample.empty())for(auto&s:catalog.samples)if(s.path==p.sample&&!crate::loopSample(s))s.role=p.role;
        refreshPool();put(crate::Busy,0);message=std::to_string(catalog.samples.size())+" WAV files indexed";
        if(catalog.truncated)message="Catalog limited to 50,000 files";
        else if(!catalog.errors.empty())message="Indexed with "+std::to_string(catalog.errors.size())+" warnings";
    }
    void readSourceConfig(){std::ifstream f(mpc::contentPath("Sources.txt"));std::string line;while(sources.size()<32&&std::getline(f,line)){if(!line.empty()&&line.back()=='\r')line.pop_back();if(!line.empty()&&line[0]!='#'){std::error_code ec;auto root=crate::fs::canonical(line,ec);if(!ec)sources.push_back({root,true});}}if(!sources.empty())scanSources();}
    void inferSources(){if(!sources.empty())return;if(!model.sources.empty()){sources=model.sources;scanSources();return;}for(const auto&p:model.pads)if(!p.sample.empty()){auto root=p.source.empty()?p.sample.parent_path():p.source;if(std::none_of(sources.begin(),sources.end(),[&](const auto&s){return s.path==root;}))sources.push_back({root,true});if(sources.size()==32)break;}if(!sources.empty())scanSources();}
    void publishBank(){
        message="Loading selected samples...";put(crate::Busy,1);publishUI(false);
        auto next=std::make_unique<Bank>();next->generation=++bankRevision;next->kit=model;size_t remaining=128*1024*1024;int loaded=0,failed=0;
        std::array<float,256> waveform{};
        for(int i=0;i<16&&!finish.load();++i)if(!model.pads[i].sample.empty()){
            try{auto wav=crate::boundedWav(model.pads[i].sample,remaining);const auto bytes=wav.numFrames()*size_t(wav.numChannels())*sizeof(float);if(bytes>remaining)throw std::runtime_error("Kit memory budget");
                bool finite=true;for(const auto&c:wav.channels)for(float v:c)if(!std::isfinite(v))finite=false;if(!finite)throw std::runtime_error("Non-finite sample");
                for(int bin=0;bin<16;++bin){float peak=0;const auto first=wav.numFrames()*size_t(bin)/16,last=wav.numFrames()*size_t(bin+1)/16;for(const auto&channel:wav.channels)for(size_t n=first;n<last;++n)peak=std::max(peak,std::abs(channel[n]));waveform[i*16+bin]=std::min(1.f,peak);next->peaks[i]=std::max(next->peaks[i],peak);}
                remaining-=bytes;next->wav[i]=std::move(wav);++loaded;
            }catch(const std::exception&){++failed;}
        }
        if(owner)retired.push_back(std::move(owner));owner=std::move(next);published.store(owner.get(),std::memory_order_seq_cst);
        const auto*inUse=hazard.load(std::memory_order_seq_cst);retired.erase(std::remove_if(retired.begin(),retired.end(),[&](const auto&b){return b.get()!=inUse;}),retired.end());
        for(int i=0;i<256;++i)put(crate::Wave0+i,(float(int(model.pads[size_t(i/16)].role)*32)+std::round(waveform[size_t(i)]*31.f))/511.f);put(crate::Busy,0);
        message=std::to_string(loaded)+" pads ready"+(failed?" / "+std::to_string(failed)+" unavailable":"");
    }
    crate::MixFx mixSettings()const{return {get(crate::MasterComp),get(crate::MasterDist),get(crate::MasterDust),get(crate::MasterRoom),get(crate::MasterClip),get(0),getInt(crate::MasterDistMode)};}
    void exportAudio(){
        if(!owner||!modelAvailable())throw std::runtime_error("Load samples before exporting WAV");
        put(crate::Busy,1);message="Rendering pattern + FX...";publishUI(false);
        const double sr=44100,bpm=editBpm();auto pattern=std::make_unique<crate::PerformancePattern>(uiPattern());const double beats=pattern->bars*4.;
        if(!pattern->count){put(crate::Busy,0);throw std::runtime_error("No active pattern to export");}
        crate::BreakGate exportGate;const auto exportBreaks=workerBreaks;crate::VoiceControls ctl;std::array<crate::PadFx,16>settings;std::array<Voice,16>renderVoices{};auto renderFx=std::make_unique<crate::FxRack>();renderFx->prepare(sr);
        for(int i=0;i<16;++i){ctl.increment[i]=owner->wav[i].sampleRate/sr*std::pow(2.,get(2+i*stride)/12.);ctl.gain[i]=std::pow(10.f,get(1+i*stride)/20.f);ctl.decay[i]=std::exp(-6.907755f/(get(3+i*stride)*.001f*sr));int id=crate::PadFx0+i*4;settings[i]={get(id),get(id+1),get(id+2),getBool(id+3),get(crate::PadDist0+i),getInt(crate::PadDistMode0+i)};}
        renderFx->begin(settings,owner->peaks,mixSettings());uint32_t seed=uint32_t(appliedInt(crate::PatternSeed));
        crate::fs::create_directories(outputFolder);auto dest=crate::uniquePath(outputFolder,editName,".wav"),stage=dest;stage+=".part";
        try{std::ofstream out(stage,std::ios::binary);if(!out)throw std::runtime_error("Cannot create WAV");auto u16=[&](uint16_t n){out.put(char(n));out.put(char(n>>8));};auto u32=[&](uint32_t n){u16(uint16_t(n));u16(uint16_t(n>>16));};
            size_t frames=size_t(std::ceil(beats*60/bpm*sr));double tail=0;for(int i=0;i<16;++i)if(settings[i].send>0&&get(crate::MasterRoom)>0)tail=4.;for(int i=0;i<16;++i)tail=std::max(tail,std::min(16.,get(3+i*stride)*.001));size_t total=frames+size_t(tail*sr);uint32_t bytes=uint32_t(total*6);out<<"RIFF";u32(36+bytes);out<<"WAVEfmt ";u32(16);u16(1);u16(2);u32(uint32_t(sr));u32(uint32_t(sr)*6);u16(6);u16(24);out<<"data";u32(bytes);int hit=0;
            for(size_t n=0;n<total;++n){double beat=n*bpm/(60*sr);if(n<frames)while(hit<pattern->count&&pattern->hits[hit].beat<=beat+1.e-9){const auto&h=pattern->hits[hit++];if(crate::playChance(h,0,seed))crate::triggerVoice(*owner,renderVoices,h.lane,h.velocity);}float l,r;crate::mixFrame(*owner,renderVoices,ctl,*renderFx,l,r,exportGate.tick(n<frames?exportBreaks.at(beat):0,sr));float fade=std::min(1.f,float(total-n)/441.f);for(float v:{l*fade,r*fade}){int32_t sample=int32_t(std::lround(std::clamp(v,-1.f,1.f)*8388607));out.put(char(sample));out.put(char(sample>>8));out.put(char(sample>>16));}}
            out.flush();if(!out)throw std::runtime_error("WAV write failed");out.close();crate::fs::rename(stage,dest);
        }catch(...){std::error_code ec;crate::fs::remove(stage,ec);put(crate::Busy,0);throw;}
        put(crate::Busy,0);setView(0);message="WAV saved: "+dest.filename().string();
    }
    void setView(int next){view=next;put(crate::View,float(view));saveArmed=false;}
    int qRepeatTarget(int index)const{if(getInt(crate::View)!=0)return -1;return index==0?crate::RepeatRate:crate::PadFx0+selected()*4+index-1;}
    crate::PatternSettings patternSettings()const{crate::PatternSettings s;for(int i=0;i<4;++i)s.rules[i]=appliedInt(crate::PatternRule0+i);s.division=appliedInt(crate::PatternDivision);s.swing=applied(crate::PatternSwing);s.humanize=applied(crate::PatternHumanize);s.accent=applied(crate::PatternAccent);s.seed=uint32_t(appliedInt(crate::PatternSeed));return s;}
    int patternRuleTarget(int index)const{return getInt(crate::PatternMode)==0?crate::PatternRule0+index:index==0?crate::PatternPad0+selected()*5+2:index==1?crate::PatternPad0+selected()*5:index==2?crate::PatternPad0+selected()*5+1:selectParam;}
    int patternDivisionTarget()const{return crate::PatternPad0+selected()*5+4;}
    bool auxiliarySelected()const{return !crate::rhythmAnchor(model.pads[selected()].role)&&model.pads[selected()].role!=crate::Role::Loop;}
    void generatedPattern(crate::PerformancePattern&out,const crate::Kit&kit,uint16_t available,crate::OneBarPerformancePattern&scratch,int minimumBars=1)const{std::array<crate::PadPatternSetting,16> settings;std::array<crate::Role,16> roles;for(int i=0;i<16;++i){int id=crate::PatternPad0+i*5;settings[i]={appliedBool(id),appliedBool(id+1),appliedInt(id+2),appliedInt(id+4),uint32_t(appliedInt(id+3)),cratePatternBars(appliedInt(crate::PatternLength0+i)),appliedInt(crate::PatternDensity0+i*2),appliedInt(crate::PatternDensity0+i*2+1),uint16_t(appliedInt(crate::PatternOwner0+i)),appliedBool(crate::OwnSeed0+i),appliedBool(crate::LaneVariation0+i)};roles[i]=kit.pads[i].role;}crate::makePadPatternInto(out,patternSettings(),settings,roles,available,appliedInt(crate::PatternMode)==1,scratch,minimumBars);}
    void playablePattern(crate::PerformancePattern&base,const crate::Kit&kit,uint16_t available,double bpm,crate::OneBarPerformancePattern&scratch,crate::BreakPlan*breaks=nullptr)const{int breakBars=cratePatternBars(appliedInt(crate::BreakTrackLength));bool anyBreak=false;for(int i=0;i<breakBars*16;++i)anyBreak|=getBool(crate::BreakSteps0+i);int minimumBars=getBool(crate::BreakTrackOn)&&anyBreak?breakBars:1;generatedPattern(base,kit,available,scratch,minimumBars);std::array<uint32_t,1024> edits{};std::array<int,16> lengths{};uint16_t enabled=0;for(int i=0;i<1024;++i)edits[i]=uint32_t(getInt(crate::EditorData0+i));for(int pad=0;pad<16;++pad){lengths[pad]=cratePatternBars(appliedInt(crate::PatternLength0+pad));if(appliedBool(crate::PatternPad0+pad*5)&&appliedInt(crate::PatternPad0+pad*5+2)>0)enabled|=uint16_t(1u<<pad);}auto groove=patternSettings();crate::applyEdits(base,edits,lengths,enabled&available,bpm,&groove);std::array<uint16_t,4> mask{};for(int i=0;i<64;++i)if(getBool(crate::BreakSteps0+i))mask[i/16]|=uint16_t(1u<<(i%16));auto plan=crate::applyBreakTrack(base,mask,cratePatternBars(appliedInt(crate::BreakTrackLength)),getBool(crate::BreakTrackOn),false);std::array<crate::Role,16>roles{};uint16_t fillEligible=enabled&available;for(int pad=0;pad<16;++pad){roles[pad]=kit.pads[pad].role;if(appliedBool(crate::PatternPad0+pad*5+1))fillEligible&=uint16_t(~(1u<<pad));}crate::applyEndFill(base,{appliedInt(crate::FillLength),appliedInt(crate::FillAmount),appliedInt(crate::FillTarget),uint32_t(appliedInt(crate::FillSeed))},roles,fillEligible);if(plan.enabled){int kept=0;for(int i=0;i<base.count;++i)if(!plan.at(base.hits[i].beat))base.hits[kept++]=base.hits[i];base.count=kept;}if(breaks)*breaks=plan;}
    crate::PerformancePattern& uiPattern(){auto rev=patternRevision.load();auto available=modelAvailable();double bpm=editBpm();if(rev!=workerPatternRevision||bankRevision!=workerBankRevision||available!=workerAvailable||bpm!=workerPatternBpm){playablePattern(*workerPattern,model,available,bpm,*workerScratch,&workerBreaks);++patternBuilds;workerPatternRevision=rev;workerBankRevision=bankRevision;workerAvailable=available;workerPatternBpm=bpm;}return *workerPattern;}
    int editAddress(int pad,int step)const{return crate::EditorData0+crate::localStepIndex(pad,getInt(crate::PatternBar),step,cratePatternBars(appliedInt(crate::PatternLength0+pad)));}
    double editBpm()const{return getBool(crate::PatternFollow)?lastPatternBpm.load():get(crate::PatternTempo);}
    crate::StepValue currentStep(int pad,int step){auto raw=uint32_t(getInt(editAddress(pad,step)));if(raw)return crate::unpackStep(raw);auto&phrase=uiPattern();auto value=crate::visibleStep(phrase,pad,getInt(crate::PatternBar),step,editBpm());if(step%2)value.nudge=std::clamp(value.nudge-int(std::lround(applied(crate::PatternSwing)*.00165*60000./editBpm())),-50,50);return value;}
    void enableEditedPad(int pad){put(crate::PatternMode,1);put(crate::PatternPad0+pad*5,1);if(!getInt(crate::PatternPad0+pad*5+2))put(crate::PatternPad0+pad*5+2,2);appliedPattern[crate::PatternMode]=1;appliedPattern[crate::PatternPad0+pad*5]=1;appliedPattern[crate::PatternPad0+pad*5+2]=get(crate::PatternPad0+pad*5+2);patternRevision.fetch_add(1,std::memory_order_relaxed);}
    void editCell(int cell){int pad=getInt(crate::EditorPage)*4+cell/16,step=cell%16;auto value=currentStep(pad,step);bool selectOnly=value.on&&(pad!=selected()||step!=getInt(crate::EditorStep));if(!selectOnly)value.on=!value.on;put(selectParam,float(pad+1));put(crate::EditorStep,float(step));if(!selectOnly){put(editAddress(pad,step),float(crate::packStep(value)));enableEditedPad(pad);}put(crate::EditorBank,0);message=selectOnly?"Step selected - Q-Link A edits this note":value.on?"Step added":"Step erased";}
    uint16_t modelAvailable()const{uint16_t mask=0;for(int i=0;i<16;++i)if(!model.pads[i].sample.empty())mask|=uint16_t(1u<<i);return mask;}
    int qTarget(int index)const{const int current=getInt(crate::View);if(current==0){const int targets[]={crate::SamplePick,crate::DetailLevel,crate::DetailTune,crate::DetailDecay};return targets[index];}if(index==0&&(current==1||current==2||current==3||current==4||current==7||current==8))return crate::BrowserCursor;if((current==5||current==6)&&index<2)return index?crate::NameCharacter:crate::NamePosition;return -1;}
    void syncProxies(){
        const auto&p=model.pads[selected()];for(int j=0;j<5;++j)put(crate::RepeatEnabled+j,get(crate::PadRepeat0+selected()*5+j));put(crate::DetailLevel,get(1+selected()*stride));put(crate::DetailTune,get(2+selected()*stride));put(crate::DetailDecay,get(3+selected()*stride));put(crate::DetailRole,float(int(p.role)));
        int source=0;for(size_t i=0;i<sources.size();++i)if(sources[i].path==p.source)source=int(i)+1;put(crate::DetailSource,float(source));
        int sample=0;for(size_t i=0;i<sampleItems.size();++i)if(catalog.samples[sampleItems[i]].path==p.sample)sample=int(i);put(crate::SamplePick,float(sample));
        for(int q=0;q<4;++q){int target=qTarget(q);if(target>=0){InternalScope scope;const float before=getNormalised(crate::Q0+q);setNormalised(crate::Q0+q,getNormalised(target));if(before!=getNormalised(crate::Q0+q))markChanged(crate::Q0+q);}}
    }
    void syncRepeatProxies(){put(crate::PadDistModeProxy,get(crate::PadDistMode0+selected()));put(crate::PadDistProxy,get(crate::PadDist0+selected()));put(crate::OutputProxy,get(0));put(crate::NormalizeProxy,getBool(crate::PadFx0+selected()*4+3)?1:0);for(int q=0;q<4;++q){int target=qRepeatTarget(q);if(target>=0){InternalScope scope;const float before=getNormalised(crate::QB0+q);setNormalised(crate::QB0+q,getNormalised(target));if(before!=getNormalised(crate::QB0+q))markChanged(crate::QB0+q);}}}
    size_t listCount()const{if(view==1||view==4)return browser.rows.size();if(view==2)return sources.size();if(view==3)return sampleItems.size();if(view==7)return 16;if(view==8)return sources.size()+1;return 0;}
    // Same-page MIDI selection changes no notes, bank or overview. Send only the
    // selected controls/captions; do not rebuild every row and sample caption.
    int grooveRuleTarget(int pad)const{
        if(getInt(crate::PatternMode)==1)return crate::PatternPad0+pad*5+2;
        auto role=model.pads[pad].role;int group=role==crate::Role::Kick?0:role==crate::Role::Snare?1:(role==crate::Role::ClosedHat||role==crate::Role::Hat)?2:role==crate::Role::Perc?3:-1;
        return group<0?-1:crate::PatternRule0+group;
    }
    bool grooveOn(int pad)const{int target=grooveRuleTarget(pad);return target>=0&&(getInt(crate::PatternMode)==0?getInt(target)>0:getBool(crate::PatternPad0+pad*5));}
    void breakUI(){
        int target=grooveRuleTarget(selected());put(crate::GrooveRule,target>=0?get(target):0);
        const int bars=cratePatternBars(appliedInt(crate::BreakTrackLength)),bar=getInt(crate::PatternBar)%bars;
        for(int i=0;i<16;++i)put(crate::BreakCell0+i,getBool(crate::BreakSteps0+bar*16+i)?1:0);
        for(int i=0;i<5;++i)put(crate::BreakPageLit0+i,getBool(crate::FillEditor)?0:getBool(crate::BreakEditor)?(i==4?1:0):(i==0?1:0));
        {std::lock_guard<std::mutex>lock(control);captions[crate::BreakContext]="BREAK / "+std::to_string(bars)+" BAR PHRASE";}
        put(crate::BreakContext,float((revision+1)%1024));
    }
    void rollFill(){
        if(getBool(crate::FillLock))return;
        if(!getInt(crate::FillLength))put(crate::FillLength,2);
        put(crate::FillSeed,float(getInt(crate::FillSeed)%1000000+1));
        for(int i=crate::FillLength;i<=crate::FillSeed;++i)appliedPattern[i]=get(i);
        patternRevision.fetch_add(1,std::memory_order_relaxed);
    }
    void rollBreak(){
        if(getBool(crate::BreakTrackLock))return;
        for(int i=crate::BreakTrackLength;i<=crate::BreakTrackPlacement;++i)appliedPattern[i]=get(i);
        put(crate::BreakSeed,float(getInt(crate::BreakSeed)%1000000+1));appliedPattern[crate::BreakSeed]=get(crate::BreakSeed);
        auto mask=crate::randomBreakTrack(cratePatternBars(appliedInt(crate::BreakTrackLength)),appliedInt(crate::BreakTrackGap),appliedInt(crate::BreakTrackCount),appliedInt(crate::BreakTrackPlacement)==1,uint32_t(appliedInt(crate::BreakSeed)));
        for(int i=0;i<64;++i)put(crate::BreakSteps0+i,(mask[i/16]&(1u<<(i%16)))?1:0);
        put(crate::BreakTrackOn,1);patternRevision.fetch_add(1,std::memory_order_relaxed);
    }
    void publishPatternDraftUI(){breakUI();const int pad=selected();
        for(int i=0;i<4;++i){int target=patternRuleTarget(i);if(target>=0){InternalScope scope;int proxy=crate::PatternQA0+i;auto value=getNormalised(target);if(getNormalised(proxy)!=value){setNormalised(proxy,value);markChanged(proxy);}}}
        put(crate::SelectedAux,auxiliarySelected()?1:0);put(crate::PatternDensityProxy,get(crate::PatternDensity0+pad*2));put(crate::PatternRollProxy,get(crate::PatternDensity0+pad*2+1));put(crate::PatternLengthProxy,get(crate::PatternLength0+pad));put(crate::PatternDivisionProxy,get(patternDivisionTarget()));put(crate::PatternEnabledProxy,grooveOn(pad)?1:0);put(crate::PatternLockProxy,getBool(crate::PatternPad0+pad*5+1)?1:0);syncProxies();syncRepeatProxies();
        auto&phrase=uiPattern();
        {std::lock_guard<std::mutex>lock(control);captions[crate::Status]=livePending.load()?"Updating rhythm...":caption(message);captions[crate::EditorCycle]="CYCLE "+std::to_string(phrase.bars)+" BARS";captions[crate::FillContext]=appliedInt(crate::FillLength)?"FILL: LAST "+std::string(appliedInt(crate::FillLength)==1?"1/2":appliedInt(crate::FillLength)==2?"1":"2")+" BEAT / "+std::to_string(phrase.bars)+" BARS":"APPLIED: END FILL OFF";}
        ++revision;put(crate::EditorCycle,float(phrase.bars));put(crate::FillContext,float(revision%1024));put(crate::Status,float(revision%1024));put(crate::Pulse,float(revision%1024));
    }
    void publishSelectionUI(){breakUI();
        auto&full=uiPattern();int bar=std::min(getInt(crate::PatternBar),full.bars-1),pad=selected(),step=getInt(crate::EditorStep);
        for(int i=0;i<64;++i)put(crate::PatternCell0+i,getInt(crate::EditorPage)*4+i/16==pad&&i%16==step?1:0);
        for(int i=0;i<16;++i)put(crate::PatternSelectedCell0+i,crate::visibleStep(full,pad,bar,i,editBpm()).on?1:0);
        auto raw=uint32_t(getInt(editAddress(pad,step)));auto value=raw?crate::unpackStep(raw):crate::visibleStep(full,pad,bar,step,editBpm());put(crate::EditorVelocity,value.velocity);put(crate::EditorNudge,value.nudge);put(crate::EditorChance,value.chance);put(crate::EditorRatchet,value.ratchet);
        for(int i=0;i<4;++i){int target=patternRuleTarget(i);if(target>=0){InternalScope scope;int proxy=crate::PatternQA0+i;auto value=getNormalised(target);if(getNormalised(proxy)!=value){setNormalised(proxy,value);markChanged(proxy);}}}
        put(crate::SelectedAux,auxiliarySelected()?1:0);put(crate::PatternDensityProxy,get(crate::PatternDensity0+pad*2));put(crate::PatternRollProxy,get(crate::PatternDensity0+pad*2+1));put(crate::PatternLengthProxy,get(crate::PatternLength0+pad));put(crate::PatternDivisionProxy,get(patternDivisionTarget()));put(crate::PatternEnabledProxy,grooveOn(pad)?1:0);put(crate::PatternLockProxy,getBool(crate::PatternPad0+pad*5+1)?1:0);syncProxies();syncRepeatProxies();
        {std::lock_guard<std::mutex>lock(control);captions[crate::SelectedTitle]="PAD "+std::to_string(pad+1)+" / "+crate::names[int(model.pads[pad].role)];captions[crate::SelectedSample]=model.pads[pad].sample.empty()?"No sample assigned":caption(model.pads[pad].sample.stem().string());captions[crate::DetailSource]=model.pads[pad].source.empty()?"ALL ACTIVE SOURCES":caption(model.pads[pad].source.filename().string());captions[crate::EditorContext]="PAD "+std::to_string(pad+1)+" / BAR "+std::to_string(bar%(cratePatternBars(appliedInt(crate::PatternLength0+pad)))+1)+" / STEP "+std::to_string(step+1);}
        ++revision;for(int id:{crate::SelectedTitle,crate::SelectedSample,crate::DetailSource,crate::EditorContext,crate::Pulse})put(id,float(revision%1024));
    }
    void publishUI(bool sync=true){breakUI();
        auto&full=uiPattern();int viewBar=std::min(getInt(crate::PatternBar),full.bars-1);put(crate::PatternBar,viewBar);
        std::array<bool,256> cells{};for(int i=0;i<full.count;++i){auto&h=full.hits[i];if(crate::hitGridBar(h)==viewBar)cells[size_t(h.lane*16+crate::hitGridStep(h))]=true;}
        for(int i=0;i<127;++i)put(crate::PatternMini0+i,(cells[size_t(i*2)]||cells[size_t(i*2+1)])?1:0);for(int i=0;i<16;++i)put(crate::PatternSelectedCell0+i,cells[size_t(selected()*16+i)]?1:0);
        std::array<int,4> lanePads{{-1,-1,-1,-1}};for(int pad=0;pad<16;++pad){auto r=model.pads[pad].role;int lane=r==crate::Role::Kick?0:r==crate::Role::Snare?1:(r==crate::Role::ClosedHat||r==crate::Role::Hat)?2:r==crate::Role::Perc?3:-1;if(lane>=0&&lanePads[size_t(lane)]<0&&(modelAvailable()&(1u<<pad)))lanePads[size_t(lane)]=pad;}
        for(int i=0;i<64;++i){int pad=getInt(crate::EditorPage)*4+i/16;auto v=crate::visibleStep(full,pad,viewBar,i%16,editBpm());put(crate::EditorCell0+i,v.on?v.velocity/127.f:0);put(crate::PatternCell0+i,pad==selected()&&i%16==getInt(crate::EditorStep)?1:0);}
        for(int row=0;row<4;++row){int pad=getInt(crate::EditorPage)*4+row;put(crate::EditorRowLength0+row,get(crate::PatternLength0+pad));put(crate::EditorRowLock0+row,getBool(crate::PatternPad0+pad*5+1)?1:0);}
        auto rawStep=uint32_t(getInt(editAddress(selected(),getInt(crate::EditorStep))));auto stepValue=rawStep?crate::unpackStep(rawStep):crate::visibleStep(full,selected(),viewBar,getInt(crate::EditorStep),editBpm());put(crate::EditorVelocity,float(stepValue.velocity));put(crate::EditorNudge,float(stepValue.nudge));put(crate::EditorChance,float(stepValue.chance));put(crate::EditorRatchet,float(stepValue.ratchet));
        for(int i=0;i<4;++i){int target=patternRuleTarget(i);if(target>=0){InternalScope scope;int proxy=crate::PatternQA0+i;float value=getNormalised(target);if(getNormalised(proxy)!=value){setNormalised(proxy,value);markChanged(proxy);}}}put(crate::SelectedAux,auxiliarySelected()?1:0);put(crate::PatternDensityProxy,get(crate::PatternDensity0+selected()*2));put(crate::PatternRollProxy,get(crate::PatternDensity0+selected()*2+1));put(crate::PatternLengthProxy,get(crate::PatternLength0+selected()));put(crate::PatternDivisionProxy,get(patternDivisionTarget()));put(crate::PatternEnabledProxy,grooveOn(selected())?1:0);put(crate::PatternLockProxy,getBool(crate::PatternPad0+selected()*5+1)?1:0);
        model.sources=sources;if(sync){syncProxies();syncRepeatProxies();}std::array<std::string,crate::Count> text;{int bars=cratePatternBars(appliedInt(crate::BreakTrackLength));text[crate::BreakContext]="BREAK / "+std::to_string(bars)+" BAR PHRASE";}
        for(int row=0;row<4;++row){int pad=getInt(crate::EditorPage)*4+row;text[crate::EditorTitle0+row]=std::to_string(pad+1)+" "+crate::names[int(model.pads[pad].role)];}
        text[crate::EditorContext]="PAD "+std::to_string(selected()+1)+" / BAR "+std::to_string(viewBar%(cratePatternBars(appliedInt(crate::PatternLength0+selected())))+1)+" / STEP "+std::to_string(getInt(crate::EditorStep)+1);text[crate::EditorCycle]="CYCLE "+std::to_string(full.bars)+" BARS";
        text[crate::FillContext]=appliedInt(crate::FillLength)?"FILL: LAST "+std::string(appliedInt(crate::FillLength)==1?"1/2":appliedInt(crate::FillLength)==2?"1":"2")+" BEAT / "+std::to_string(full.bars)+" BARS":"APPLIED: END FILL OFF";
        put(crate::FillContext,float((revision+1)%1024));
        text[crate::KitTitle]=caption((view==5||view==6)?editName:model.name+(dirty?" *":""));
        text[crate::Status]=livePending.load()?"Updating rhythm...":caption(message);
        int active=0,unlocked=0;for(const auto&s:sources)if(s.enabled)++active;for(int i=0;i<16;++i)if(!getBool(4+i*stride))++unlocked;
        text[crate::SourceInfo]=std::to_string(active)+" active / "+std::to_string(sources.size())+" source folders";text[crate::DetailSource]=model.pads[selected()].source.empty()?"ALL ACTIVE SOURCES":caption(model.pads[selected()].source.filename().string());
        text[crate::SelectedTitle]="PAD "+std::to_string(selected()+1)+" / "+crate::names[int(model.pads[selected()].role)];
        text[crate::SelectedSample]=model.pads[selected()].sample.empty()?"No sample assigned":caption(model.pads[selected()].sample.stem().string());
        for(int i=0;i<16;++i){text[crate::Sample0+i]=model.pads[i].sample.empty()?"No sample":caption(model.pads[i].sample.stem().string(),16);text[crate::Role0+i]=std::to_string(i+1)+" "+crate::names[int(model.pads[i].role)];put(crate::RoleFrame0+i,float(int(model.pads[i].role)));}
        const size_t count=listCount();const auto cursor=std::min<size_t>(size_t(std::max(0,getInt(crate::BrowserCursor))),count?count-1:0);listPage=cursor/8;put(crate::CursorRow,float(cursor%8));put(crate::RowCount,float(std::min<size_t>(8,count>listPage*8?count-listPage*8:0)));if(size_t(std::max(0,getInt(crate::BrowserCursor)))!=cursor)put(crate::BrowserCursor,float(cursor));
        const auto current=(view==1||view==4)?(browser.current.empty()?std::string("Storage devices"):browser.current.string()):(view==6?outputFolder.string():(view==5?kitFolder().string():""));
        for(int i=0;i<3;++i)text[crate::Path0+i]=current.size()>size_t(i*30)?current.substr(size_t(i*30),30):" ";
        if(current.size()>90)text[crate::Path2]="..."+current.substr(current.size()-27);
        text[crate::RowPosition]="Page "+std::to_string(listPage+1)+" / "+std::to_string(std::max<size_t>(1,(count+7)/8));
        for(int row=0;row<8;++row){const auto index=listPage*8+size_t(row);std::string label=" ";bool enabled=false;
            if(index<count){if(view==1||view==4){const auto&entry=browser.rows[index];label=std::string(entry.folder?"[+] ":"KIT ")+caption(entry.path.filename().string(),26);}
                if(view==2){const auto&s=sources[index];label=std::string(s.enabled?"ON  ":"OFF ")+caption(s.path.filename().string(),25);enabled=s.enabled;}
                if(view==3)label=caption(catalog.samples[sampleItems[index]].path.stem().string());
                if(view==7)label=crate::names[index];
                if(view==8)label=index?caption(sources[index-1].path.filename().string()):"ALL ACTIVE SOURCES";
            }
            text[crate::Row0+row]=label;put(crate::SourceEnabled0+row,enabled?1:0);
        }
        bool canRoll=!catalog.samples.empty()&&unlocked>0&&!getBool(crate::Busy);put(crate::CanRoll,canRoll?1:0);put(crate::Dirty,dirty?1:0);
        {std::lock_guard<std::mutex> lock(control);captions=std::move(text);cachedKit=model;}
        ++revision;for(int i=crate::KitTitle;i<crate::RowPosition+1;++i)if(i<crate::Wave0||i>=crate::WaveEnd)put(i,float(revision%1024));for(int i=crate::EditorTitle0;i<crate::EditorCycle;++i)put(i,float(revision%1024));put(crate::EditorCycle,float(full.bars));put(crate::Pulse,float(revision%1024));
    }
    void openBrowser(int why){purpose=why;browser.discover();put(crate::BrowserCursor,0);setView(why==1?4:1);message=browser.error;}
    void saveNamed(bool asNew){
        if(testMode){message="File actions isolated in host test";return;}if(view!=5)return;
        pullPadValues();auto saved=model;saved.name=editName;saved.sources=sources;crate::validate(saved);crate::fs::create_directories(kitFolder());
        const auto name=crate::fileName(editName);const bool same=!asNew&&editName==model.name&&!currentKit.empty();
        auto target=same?currentKit:kitFolder()/(name+".cdkit");
        if(getBool(crate::IncludeSamples)){
            auto folder=same&&currentKit.filename()=="Kit.cdkit"?currentKit.parent_path():kitFolder()/name;
            if(asNew)folder=crate::uniquePath(kitFolder(),name);
            if(crate::fs::exists(folder)&&!saveArmed){saveArmed=true;message="Exists. SAVE again to overwrite";return;}
            if(crate::fs::exists(folder)){
                // Prepare every new dependency before moving the existing portable kit.
                auto staged=crate::uniquePath(kitFolder(),name+".new");crate::collectKit(saved,staged);
                auto history=kitFolder()/".History";crate::fs::create_directories(history);auto backup=crate::uniquePath(history,name);
                crate::fs::rename(folder,backup);
                try{crate::fs::rename(staged,folder);}catch(...){crate::fs::rename(backup,folder);std::error_code ec;crate::fs::remove_all(staged,ec);throw;}
            }else crate::collectKit(saved,folder);
            currentKit=folder/"Kit.cdkit";
        }else{
            if(asNew)target=crate::uniquePath(kitFolder(),name,".cdkit");
            if(crate::fs::exists(target)&&!saveArmed){saveArmed=true;message="Exists. SAVE again to overwrite";return;}
            crate::saveKit(saved,target,saveArmed&&!asNew);currentKit=target;
        }
        model.name=saved.name;dirty=false;setView(0);message="Saved "+currentKit.filename().string();
    }
    void loadNamedKit(const crate::fs::path& path){
        auto kit=crate::loadKit(path);
        // A sound-kit recall must not replace the user's randomization library.
        // Collected WAVs are playback dependencies, not a replacement library.
        const bool keptLibrary=!sources.empty();
        model=std::move(kit);currentKit=path;
        if(!keptLibrary)sources=model.sources;
        if(keptLibrary)for(auto& pad:model.pads)if(!pad.source.empty()&&std::none_of(sources.begin(),sources.end(),[&](const auto& source){return source.path==pad.source;}))pad.source.clear();
        model.sources=sources;pushPadValues();
        if(!sources.empty())scanSources();else inferSources();
        refreshPool();publishBank();dirty=false;setView(0);
        message=keptLibrary?"Kit loaded; library kept":"Kit loaded";
    }
    void chooseRow(size_t index){
        const auto count=listCount();if(index>=count)return;put(crate::BrowserCursor,float(index));
        if(view==1||view==4){const auto entry=browser.rows[index];if(entry.folder){browser.open(entry.path,view==4?".cdkit":"");put(crate::BrowserCursor,0);message=browser.error;}
            else if(view==4)loadNamedKit(entry.path);}
        else if(view==2){sources[index].enabled=!sources[index].enabled;scanSources();}
        else if(view==3){model.pads[selected()].sample=catalog.samples[sampleItems[index]].path;catalog.samples[sampleItems[index]].role=model.pads[selected()].role;dirty=true;setView(0);refreshPool();publishBank();preview.fetch_or(1u<<selected());}
        else if(view==7){model.pads[selected()].role=crate::Role(index);model.pads[selected()].choke=(index>=5&&index<=7)?1:0;for(auto&s:catalog.samples)if(s.path==model.pads[selected()].sample)s.role=crate::Role(index);dirty=true;refreshPool();publishBank();setView(0);}
        else if(view==8){model.pads[selected()].source=index?sources[index-1].path:crate::fs::path{};dirty=true;refreshPool();setView(0);}
    }
    void act(int id,bool&bankDirty){
        if(id==rollParam){if(!catalog.samples.empty()){auto report=crate::roll(model,catalog,++sequence);dirty|=report.changed>0;bankDirty|=report.changed>0;message="Rolled "+std::to_string(report.changed)+" / "+std::to_string(report.missing.size())+" missing roles";}else message="Add a source folder first";return;}
        if(id==67){for(int i=0;i<16;++i){model.pads[i].locked=false;put(4+i*stride,0);}message="All pads unlocked";return;}
        if(id==reloadParam||id==crate::Rescan){scanSources();return;}
        if(testMode&&crate::command(id)){message="UI actions isolated in host test";return;}
        if(id==crate::LibraryOpen){setView(2);put(crate::BrowserCursor,0);message="Tap ON/OFF; add more folders";}
        else if(id==crate::LoadOpen){openBrowser(1);std::error_code ec;if(crate::fs::is_directory(kitFolder(),ec)&&browser.allowed(kitFolder()))browser.open(kitFolder(),".cdkit");}
        else if(id==crate::SaveOpen||id==crate::ExportOpen||id==crate::ExportProject||id==crate::ExportWav||id==crate::PatternExport){
            const int format=id==crate::ExportProject?1:id==crate::ExportWav?2:id==crate::PatternExport?3:0;
            put(crate::ExportFormat,float(format));put(crate::ProjectForm,format==1?1:0);pullPadValues();
            editName=format>=2?"Crate Pattern":model.name=="Untitled Kit"?"Crate Kit":model.name;
            setView(id==crate::SaveOpen?5:6);put(crate::NamePosition,float(std::min<size_t>(23,editName.size())));
            message=id==crate::SaveOpen?"Name your kit, then SAVE":"Choose a name and OUTPUT FOLDER, then SAVE";
        }
        else if(id==crate::Close){const bool folderCancel=view==1&&purpose==2;setView(folderCancel?6:0);message=folderCancel?"Folder unchanged":"Ready";}
        else if(id==crate::Roots){if(view==0||view==2)openBrowser(0);else{browser.showRoots();put(crate::BrowserCursor,0);}}
        else if(id==crate::Up){browser.up(view==4?".cdkit":"");put(crate::BrowserCursor,0);}
        else if(id==crate::Previous||id==crate::Next){const auto n=listCount();auto cursor=std::max(0,getInt(crate::BrowserCursor));cursor=mpc::clamp(cursor+(id==crate::Next?8:-8),0,std::max(0,int(n)-1));put(crate::BrowserCursor,float(cursor));}
        else if(id==crate::UseFolder&&view==1&&!browser.current.empty()){
            if(purpose==2){outputFolder=browser.current;setView(6);message="Output folder selected";}
            else{if(sources.size()>=32)throw std::runtime_error("Maximum 32 source folders");auto it=std::find_if(sources.begin(),sources.end(),[&](const auto&s){return s.path==browser.current;});if(it==sources.end())sources.push_back({browser.current,true});else it->enabled=true;scanSources();setView(2);put(crate::BrowserCursor,0);}}
        else if(id==crate::SourceOpen){setView(8);put(crate::BrowserCursor,0);}
        else if(id==crate::SampleOpen){setView(3);refreshPool();put(crate::BrowserCursor,0);message="Samples matching pad role/source";}
        else if(id==crate::Audition){preview.fetch_or(1u<<selected());message="Audition pad "+std::to_string(selected()+1);}
        else if(id==crate::SamplePrevious||id==crate::SampleNext){refreshPool();if(sampleItems.empty()){message="No samples for this role";return;}int current=-1;for(size_t i=0;i<sampleItems.size();++i)if(catalog.samples[sampleItems[i]].path==model.pads[selected()].sample)current=int(i);if(current<0&&id==crate::SamplePrevious)current=0;int next=(current+(id==crate::SampleNext?1:-1)+int(sampleItems.size()))%int(sampleItems.size());model.pads[selected()].sample=catalog.samples[sampleItems[size_t(next)]].path;bankDirty=true;dirty=true;preview.fetch_or(1u<<selected());}
        else if(id==crate::SaveNow||id==crate::SaveAs)saveNamed(id==crate::SaveAs);
        else if(id==crate::Destination)openBrowser(2);
        else if(id==crate::ExportNow&&view==6){
            if(editName.empty())throw std::runtime_error("Enter a file name before saving");
            pullPadValues();applyLiveEdits(true);const int format=getInt(crate::ExportFormat);
            if(format==2){exportAudio();return;}
            crate::fs::create_directories(outputFolder);
            if(format==3){
                std::array<int,16> pads{};for(int n=0;n<16;++n)pads[n]=n;
                auto dest=crate::uniquePath(outputFolder,editName,".mid");workerPatternRevision=0;auto pattern=std::make_unique<crate::PerformancePattern>(uiPattern());
                int kept=0;for(int n=0;n<pattern->count;++n)if(crate::playChance(pattern->hits[n],0,uint32_t(appliedInt(crate::PatternSeed))))pattern->hits[kept++]=pattern->hits[n];pattern->count=kept;
                if(!pattern->count)throw std::runtime_error("No active pattern to export");
                crate::writePatternMidi(*pattern,pads,getInt(crate::PadLayout),editBpm(),dest,pattern->bars);setView(0);message="MIDI saved: "+dest.filename().string();return;
            }
            auto kit=model;kit.name=editName;auto dest=crate::uniquePath(outputFolder,kit.name);crate::fs::path result;
            if(format==1){auto pattern=std::make_unique<crate::PerformancePattern>(uiPattern());int kept=0;for(int n=0;n<pattern->count;++n)if(crate::playChance(pattern->hits[n],0,uint32_t(appliedInt(crate::PatternSeed))))pattern->hits[kept++]=pattern->hits[n];pattern->count=kept;result=crate::exportProject(kit,*pattern,editBpm(),dest,get(0),mpc::contentPath("Project/blank.json"));}
            else result=crate::exportXpm(kit,dest,get(0));
            setView(0);message=std::string(format==1?"Project saved: ":"XPM saved: ")+result.filename().string();
        }
        else if(id==crate::NameBack){if(!editName.empty())editName.pop_back();put(crate::NamePosition,float(std::min<size_t>(23,editName.size())));saveArmed=false;}
        else if(id==crate::NameClear){editName.clear();put(crate::NamePosition,0);saveArmed=false;}
        else if(id==crate::OpenCursor)chooseRow(size_t(std::max(0,getInt(crate::BrowserCursor))));
        else if(id>=crate::OpenRow0&&id<crate::OpenRowEnd)chooseRow(listPage*8+size_t(id-crate::OpenRow0));
        else if(id>=crate::RemoveRow0&&id<crate::RemoveRowEnd&&view==2){const auto index=listPage*8+size_t(id-crate::RemoveRow0);if(index<sources.size()){sources.erase(sources.begin()+int(index));scanSources();put(crate::BrowserCursor,0);message="Source removed; files untouched";}}
        else if(id>=crate::Key0&&id<crate::KeyEnd&&(view==5||view==6)){if(editName.size()<24)editName+=crate::keyboard[id-crate::Key0];put(crate::NamePosition,float(std::min<size_t>(23,editName.size())));saveArmed=false;}
    }
    void run(){
        while(!finish.load()){
            if(restoring.load()){std::this_thread::sleep_for(std::chrono::milliseconds(1));continue;}workerActive.store(true);if(restoring.load()){workerActive.store(false);continue;}
            bool didRestore=false;uint32_t restoredPulse=0;const uint32_t cursor=playbackCursor.load();const bool cursorVisible=cursor&&int((cursor-1)/16)==getInt(crate::PatternBar);put(crate::PatternStep,cursorVisible?float((cursor-1)%16+1):0);put(crate::PatternMiniEnd-1,cursorVisible?1:0);put(crate::BreakActive,breakActivity.load()?1:0);
            for(int i=0;i<16;++i){if(hitEvents[i].exchange(0))hitLife[i]=15;bool active=hitLife[i]>0;if(hitLife[i]>0)--hitLife[i];if(getBool(crate::Activity0+i)!=active)put(crate::Activity0+i,active?1:0);}
            const int playedPad=inputSelectedPad.exchange(-1,std::memory_order_relaxed);
            bool selectionOnly=playedPad>=0&&playedPad!=selected()&&!restoreReady.load();int priorPage=getInt(crate::EditorPage);bool work=restoreReady.load()||selectionOnly,bankDirty=false,poolDirty=false,uiDirty=false,draftOnly=true;
            for(int i=0;i<crate::Count;++i)if(events[i].load()!=seen[i]){work=true;selectionOnly=false;if(liveParameter(i)){liveChanges[i]=true;livePending.store(true);}if(!generatedParameter(i))draftOnly=false;}
            if(work)try{
                if(restoreReady.exchange(false)){didRestore=true;restoredPulse=uint32_t(getInt(crate::Pulse));std::string state;std::array<uint32_t,crate::Count> cutoff;{std::lock_guard<std::mutex> lock(control);state=std::move(pendingRestore);cutoff=restoreCutoff;}model=decodeStateKit(state);sources=model.sources;if(!sources.empty())scanSources();else inferSources();restoreAppliedPattern(state);dirty=false;setView(0);bankDirty=true;poolDirty=true;for(int i=0;i<crate::Count;++i)seen[i]=cutoff[i];}
                if(playedPad>=0&&!didRestore){put(selectParam,float(playedPad+1));put(crate::EditorPage,float(playedPad/4));poolDirty=true;uiDirty=true;}
                pullPadValues();
                for(int i=0;i<crate::Count;++i){auto now=events[i].load();if(now==seen[i])continue;seen[i]=now;uiDirty=true;if(liveParameter(i)){liveChanges[i]=true;livePending.store(true);}
                    if(i>=crate::BreakPageCmd0&&i<crate::BreakPageCmdEnd){int page=i-crate::BreakPageCmd0;put(crate::FillEditor,0);put(crate::BreakEditor,page==4?1:0);if(page<4){put(crate::EditorPage,page);put(selectParam,page*4+1);poolDirty=true;}continue;}
                    if(i==crate::GrooveHome){put(crate::FillEditor,0);put(crate::BreakEditor,0);continue;}
                    if(i==crate::FillPage){put(crate::FillEditor,1);put(crate::BreakEditor,0);continue;}
                    if(i==crate::FillRoll){rollFill();message=getBool(crate::FillLock)?"END FILL locked":"END FILL rolled; drums and BREAK kept";continue;}
                    if(getBool(crate::FillEditor)&&(i==crate::EditorCopy||i==crate::EditorClear||i==crate::EditorPaste)){message="Use END FILL controls and its die";continue;}
                    if(i==crate::BreakRoll){rollBreak();message=getBool(crate::BreakTrackLock)?"BREAK locked":"BREAK lane rolled; drums kept";continue;}
                    if(i>=crate::BreakTap0&&i<crate::BreakTapEnd){int bar=getInt(crate::PatternBar)%cratePatternBars(appliedInt(crate::BreakTrackLength)),target=crate::BreakSteps0+bar*16+i-crate::BreakTap0;put(target,getBool(target)?0:1);put(crate::BreakTrackOn,1);message="BREAK step edited";continue;}
                    if(getBool(crate::BreakEditor)&&(i==crate::EditorCopy||i==crate::EditorClear||i==crate::EditorPaste)){int base=crate::BreakSteps0+(getInt(crate::PatternBar)%cratePatternBars(appliedInt(crate::BreakTrackLength)))*16;if(i==crate::EditorCopy){copiedBreak=0;for(int n=0;n<16;++n)if(getBool(base+n))copiedBreak|=uint16_t(1u<<n);hasCopiedBreak=true;}else if(i==crate::EditorClear||(i==crate::EditorPaste&&hasCopiedBreak)){for(int n=0;n<16;++n)put(base+n,i==crate::EditorPaste&&(copiedBreak&(1u<<n))?1:0);}message="BREAK bar edited; drums kept";continue;}
                    if(i==crate::NormalizeToggle){int id=crate::PadFx0+selected()*4+3;put(id,getBool(id)?0:1);model.pads[selected()].normalize=getBool(id);dirty=true;message=getBool(id)?"Normalize ON (-3 dB peak)":"Normalize OFF";continue;}
                    if(i==crate::ShowExport){setView(9);message="Choose MPC project, XPM, MIDI or WAV";continue;}
                    if(i==crate::ExportWav||i==crate::PatternExport){act(i,bankDirty);continue;}
                    if((i>=crate::PadDistMode0&&i<crate::PadDistModeEnd)||(i>=crate::PadDist0&&i<crate::PadDistEnd)||(i>=crate::PadFx0&&i<crate::PadFxEnd)){dirty=true;continue;}
                    if(i>=crate::SampleRoll0&&i<crate::SampleRollEnd){int pad=i-crate::SampleRoll0;
                        if(model.pads[pad].locked){message="Pad "+std::to_string(pad+1)+" sample locked";continue;}
                        auto report=crate::rollPad(model,catalog,++sequence,pad);dirty|=report.changed>0;bankDirty|=report.changed>0;put(selectParam,pad+1);put(crate::EditorPage,pad/4);poolDirty=true;
                        message="Pad "+std::to_string(pad+1)+(report.changed?" sample changed":report.missing.empty()?" has no different sample":" has no sample candidate");continue;}
                    if(i>=crate::LaneRoll0&&i<crate::LaneRollEnd){int pad=i-crate::LaneRoll0,id=crate::PatternPad0+pad*5;
                        if(getBool(id+1)){message="Pad "+std::to_string(pad+1)+" rhythm locked";continue;}
                        applyLiveEdits(true);const auto before=laneRhythmSignature(pad);
                        for(int step=0;step<64;++step)put(crate::EditorData0+pad*64+step,0);
                        int seed=getInt(crate::PatternMode)==0&&!getBool(crate::OwnSeed0+pad)?getInt(crate::PatternSeed):getInt(id+3);bool changedRhythm=false;
                        put(crate::LaneVariation0+pad,1);
                        for(int attempt=0;attempt<16;++attempt){seed=seed%1000000+1;put(id+3,seed);if(getInt(crate::PatternMode)==0)put(crate::OwnSeed0+pad,1);commitPattern(pad);changedRhythm=laneRhythmSignature(pad)!=before;if(changedRhythm||!getBool(id)||!getInt(id+2)||model.pads[pad].sample.empty())break;}
                        put(selectParam,pad+1);put(crate::EditorPage,pad/4);poolDirty=true;message="Pad "+std::to_string(pad+1)+(changedRhythm?" new rhythm":!getBool(id)?" rhythm OFF":" fixed / masked rhythm");continue;}
                    if(i>=crate::EditorTap0&&i<crate::EditorTapEnd){editCell(i-crate::EditorTap0);continue;}
                    if(i>=crate::EditorRowSelect0&&i<crate::EditorRowSelectEnd){put(selectParam,float(getInt(crate::EditorPage)*4+i-crate::EditorRowSelect0+1));poolDirty=true;continue;}
                    if(i==crate::EditorCopy){for(int step=0;step<16;++step)copiedBar[step]=crate::packStep(currentStep(selected(),step));hasCopiedBar=true;message="Bar copied; choose destination and PASTE";continue;}
                    if(i==crate::EditorPaste){if(hasCopiedBar){for(int step=0;step<16;++step)put(editAddress(selected(),step),float(copiedBar[step]));enableEditedPad(selected());message="Bar pasted";}else message="COPY a bar first";continue;}
                    if(i==crate::EditorClear){for(int step=0;step<16;++step)put(editAddress(selected(),step),1);message="Selected lane bar cleared";continue;}
                    if(i>=crate::EditorVelocity&&i<=crate::EditorRatchet){auto v=currentStep(selected(),getInt(crate::EditorStep));int requested=editorRequested[i-crate::EditorVelocity].load();if(i==crate::EditorVelocity)v.velocity=requested;if(i==crate::EditorNudge)v.nudge=requested;if(i==crate::EditorChance)v.chance=requested;if(i==crate::EditorRatchet)v.ratchet=requested;put(editAddress(selected(),getInt(crate::EditorStep)),float(crate::packStep(v)));put(crate::EditorBank,0);continue;}
                    if(i>=crate::PatternPad0&&i<crate::PatternPadEnd&&(i-crate::PatternPad0)%5<2){if((i-crate::PatternPad0)%5==1){int pad=(i-crate::PatternPad0)/5;if(getBool(i)){if(getInt(crate::PatternMode)==0&&!getBool(crate::OwnSeed0+pad))put(i+2,get(crate::PatternSeed));uiPattern();put(crate::PatternOwner0+pad,float(workerScratch->ownerMasks[pad]));}else put(crate::PatternOwner0+pad,0);}put(i,getBool(i)?1:0);if((i-crate::PatternPad0)%5==1)appliedPattern[i]=get(i);continue;}
                    if(i==selectParam){put(crate::EditorPage,float(selected()/4));poolDirty=true;continue;}
                    if(i==crate::EditorPage){put(selectParam,float(getInt(crate::EditorPage)*4+1));poolDirty=true;continue;}
                    if(i>0&&i<65){dirty=true;continue;}
                    if(i>=crate::PadRepeat0&&i<crate::PadRepeatEnd){dirty=true;message="Pad "+std::to_string((i-crate::PadRepeat0)/5+1)+" repeat updated";continue;}

                    if(i==crate::PatternRoll){
                        for(int pad=0;pad<16;++pad)if(!getBool(crate::PatternPad0+pad*5+1))put(crate::LaneVariation0+pad,0);
                        if(getInt(crate::FillLength)>0)rollFill();
                        if(getBool(crate::BreakTrackOn))rollBreak();
                        if(getInt(crate::PatternMode)==1){
                            // Snapshot old locked ownership before changing the active set.
                            uiPattern();auto masks=workerScratch->ownerMasks;
                            for(int pad=0;pad<16;++pad)if(getBool(crate::PatternPad0+pad*5+1)&&!getInt(crate::PatternOwner0+pad))put(crate::PatternOwner0+pad,float(masks[pad]));
                            uint32_t random=uint32_t(++rhythmDiceSerial)*2654435761u+uint32_t(getInt(crate::PatternSeed));for(int pad=0;pad<16;++pad)random^=uint32_t(getInt(crate::PatternPad0+pad*5+3))*uint32_t(pad*7919+17);std::array<int,16> candidates{};int count=0,kick=-1,snare=-1;
                            for(int pad=0;pad<16;++pad)if(!model.pads[pad].sample.empty()){auto role=model.pads[pad].role;if(role==crate::Role::Kick&&kick<0)kick=pad;if(role==crate::Role::Snare&&snare<0)snare=pad;}
                            for(int pad=0;pad<16;++pad){int id=crate::PatternPad0+pad*5;if(getBool(id+1))continue;bool anchor=pad==kick||pad==snare;put(id,anchor?1:0);put(crate::PatternOwner0+pad,0);if(anchor&&!getInt(id+2))put(id+2,2);if(!anchor&&!model.pads[pad].sample.empty()&&model.pads[pad].role!=crate::Role::Loop&&getInt(id+2)>0)candidates[count++]=pad;}
                            auto keeper=[&](int pad){auto role=model.pads[pad].role;return role==crate::Role::ClosedHat||role==crate::Role::Hat||role==crate::Role::Ride;};
                            int lockedExtras=0;bool heldKeeper=false;for(int pad=0;pad<16;++pad)if(getBool(crate::PatternPad0+pad*5)&&getBool(crate::PatternPad0+pad*5+1)&&pad!=kick&&pad!=snare){++lockedExtras;heldKeeper|=keeper(pad);}
                            std::array<int,16> timekeepers{},spice{};int keepCount=0,spiceCount=0;for(int n=0;n<count;++n){int pad=candidates[n];if(keeper(pad))timekeepers[keepCount++]=pad;else spice[spiceCount++]=pad;}
                            bool addedKeeper=false;if(!heldKeeper&&keepCount&&lockedExtras<3){int pad=timekeepers[crate::patternDraw(random)%uint32_t(keepCount)];put(crate::PatternPad0+pad*5,1);addedKeeper=true;}
                            int budget=std::max(0,3-lockedExtras-int(addedKeeper)),limit=std::min({2,budget,spiceCount});int extra=limit?int(crate::patternDraw(random)%uint32_t(limit+1)):0;if(!heldKeeper&&!addedKeeper&&!lockedExtras&&spiceCount)extra=std::max(1,extra);
                            auto weight=[&](int pad){auto role=model.pads[pad].role;if(role==crate::Role::Perc||role==crate::Role::Tom)return 6;if(role==crate::Role::Clap||role==crate::Role::Snap||role==crate::Role::OpenHat)return 3;return 1;};
                            for(int n=0;n<extra&&spiceCount;++n){int total=0;for(int j=0;j<spiceCount;++j)total+=weight(spice[j]);int pick=int(crate::patternDraw(random)%uint32_t(total)),which=0;while(pick>=weight(spice[which]))pick-=weight(spice[which++]);int pad=spice[which];put(crate::PatternPad0+pad*5,1);spice[which]=spice[--spiceCount];}
                            commitPattern();uiPattern();auto occupied=workerScratch->ownerMasks;
                            for(int n=0;n<count;++n){int pad=candidates[n];if(getBool(crate::PatternPad0+pad*5)&&!crate::rhythmAnchor(model.pads[pad].role)&&!occupied[pad])put(crate::PatternPad0+pad*5,0);}
                        }
                        for(int pad=0;pad<16;++pad)if((getInt(crate::PatternMode)==1||getBool(crate::PatternPad0+pad*5))&&!getBool(crate::PatternPad0+pad*5+1))for(int step=0;step<64;++step)put(crate::EditorData0+pad*64+step,0);
                        if(getInt(crate::PatternMode)==0){put(crate::PatternSeed,float(getInt(crate::PatternSeed)%1000000+1));for(int pad=0;pad<16;++pad)if(!getBool(crate::PatternPad0+pad*5+1))put(crate::OwnSeed0+pad,0);}else for(int pad=0;pad<16;++pad){int id=crate::PatternPad0+pad*5;if(!getBool(id+1))put(id+3,float(getInt(id+3)%1000000+1));}
                        commitPattern();int active=0;for(int pad=0;pad<16;++pad)active+=getBool(crate::PatternPad0+pad*5)?1:0;message="Rolled "+std::to_string(active)+" active pads; kit kept";continue;}

                    if(i==crate::View){view=getInt(crate::View);if(view==7||view==8){put(crate::BrowserCursor,0);}continue;}
                    if(i==crate::BrowserCursor)continue;
                    if(i==crate::AllSamples){put(crate::BrowserCursor,0);poolDirty=true;continue;}
                    if(i==crate::DetailRole){model.pads[selected()].role=crate::Role(getInt(i));dirty=true;poolDirty=true;bankDirty=true;continue;}
                    if(i==crate::DetailSource){auto index=getInt(i);model.pads[selected()].source=index>0&&index<=int(sources.size())?sources[size_t(index-1)].path:crate::fs::path{};dirty=true;poolDirty=true;continue;}
                    if(i==crate::SamplePick){refreshPool();auto index=getInt(i);if(!sampleItems.empty()){index=mpc::clamp(index,0,int(sampleItems.size())-1);model.pads[selected()].sample=catalog.samples[sampleItems[size_t(index)]].path;dirty=true;bankDirty=true;preview.fetch_or(1u<<selected());}continue;}
                    if(i==crate::NameCharacter&&(view==5||view==6)){const auto pos=size_t(std::clamp(getInt(crate::NamePosition),0,23));if(editName.size()<=pos)editName.resize(pos+1,' ');editName[pos]=crate::keyboard[getInt(i)];saveArmed=false;continue;}
                    if(i==crate::ExportProject||(i>=crate::CommandStart&&i<crate::KeyEnd)||(i>=66&&i<=68))act(i,bankDirty);
                }
                if(poolDirty)refreshPool();if(bankDirty){auto result=message;publishBank();message=result;}
                if(didRestore)revision=(restoredPulse+1023)%1024;
                if(uiDirty||bankDirty||poolDirty){if(draftOnly&&!didRestore&&!bankDirty&&!poolDirty)publishPatternDraftUI();else if(selectionOnly&&!didRestore&&priorPage==getInt(crate::EditorPage)&&!bankDirty)publishSelectionUI();else publishUI();}
            }catch(const std::exception&e){put(crate::Busy,0);message=caption(e.what());publishUI();}
            try{if(applyLiveEdits())publishPatternDraftUI();publishPlaybackPattern();}catch(const std::exception&){message="Pattern update failed; previous pattern kept";}
            diagnosticSnapshot(playedPad);workerActive.store(false);std::this_thread::sleep_for(std::chrono::milliseconds(8));
        }
    }
public:
#ifdef CRATE_DICE_PATTERN_TEST
    uint64_t testBuilds()const{return patternBuilds;}
    crate::BreakPlan testBreakPlan()const{return publishedPattern.load()->breaks;}
    uint64_t testFingerprint()const{uint64_t h=1469598103934665603ULL;auto*p=publishedPattern.load();if(!p)return 0;auto add=[&](const void*d,size_t n){auto*b=static_cast<const unsigned char*>(d);for(size_t i=0;i<n;++i)h=(h^b[i])*1099511628211ULL;};add(&p->phrase.bars,sizeof(int));add(&p->phrase.count,sizeof(int));for(int i=0;i<p->phrase.count;++i){const auto&v=p->phrase.hits[i];add(&v.beat,sizeof(v.beat));add(&v.lane,sizeof(v.lane));add(&v.velocity,sizeof(v.velocity));add(&v.key,sizeof(v.key));}return h;}
    uint64_t testLaneFingerprint(int lane,int bars=4)const{uint64_t hash=1469598103934665603ULL;auto*p=publishedPattern.load();if(!p)return 0;auto add=[&](const void*d,size_t count){auto*b=static_cast<const unsigned char*>(d);for(size_t i=0;i<count;++i)hash=(hash^b[i])*1099511628211ULL;};for(int n=0;n<p->phrase.count;++n){const auto&h=p->phrase.hits[n];if(h.lane==lane&&h.beat<bars*4.){add(&h.beat,sizeof(h.beat));add(&h.velocity,sizeof(h.velocity));add(&h.key,sizeof(h.key));}}return hash;}
    int testLaneCount(int lane)const{int count=0;auto*p=publishedPattern.load();if(p)for(int n=0;n<p->phrase.count;++n)count+=p->phrase.hits[n].lane==lane;return count;}
    uint64_t testLaneTiming(int pad)const{uint64_t h=1469598103934665603ULL;auto*p=publishedPattern.load();if(p)for(int i=0;i<p->phrase.count;++i)if(p->phrase.hits[i].lane==pad){auto tick=uint64_t(std::llround(p->phrase.hits[i].beat*1000000.));h=(h^tick)*1099511628211ULL;}return h;}
    int testActive(int i)const{return appliedInt(i);}
#endif
    CrateDice():Plugin(identity()){
        for(auto&value:observedValues)value.store(0);
        addParam(mpc::floatParam("master","Master",-60,0,-6,"dB",1));
        for(int i=0;i<16;++i){const auto n=std::to_string(i+1);addParam(mpc::floatParam(("level_"+n).c_str(),("Level "+n).c_str(),-60,6,-6,"dB",1));addParam(mpc::floatParam(("tune_"+n).c_str(),("Tune "+n).c_str(),-24,24,0,"st",1));addParam(mpc::floatParam(("decay_"+n).c_str(),("Decay "+n).c_str(),5,16000,2000,"ms",0));addParam(mpc::boolParam(("lock_"+n).c_str(),("Lock "+n).c_str(),false));}
        addParam(mpc::intParam("selected_pad","Selected Pad",1,16,1));addParam(mpc::boolParam("roll_kit","Roll Kit",false));addParam(mpc::boolParam("unlock_all","Unlock All",false));addParam(mpc::boolParam("reload_library","Reload",false));crate::appendParams(*this);
        diagnosticEnabled=crate::fs::exists(mpc::contentPath("QA/MidiSelection.enabled"));outputFolder=mpc::contentPath("Exports");browser.discover();readSourceConfig();std::error_code ec;
        if(crate::fs::is_regular_file(kitPath(),ec)){try{model=crate::loadKit(kitPath());if(sources.empty()&&!model.sources.empty()){sources=model.sources;scanSources();}pushPadValues();}catch(const std::exception&e){message=e.what();}}
        refreshPool();commitPattern();publishBank();publishPlaybackPattern();setView(0);message=catalog.samples.empty()?"LIBRARY > ADD FOLDER to begin":"Ready";publishUI();
        std::vector<float> init;for(int i=0;i<numParams();++i)init.push_back(get(i));addProgram("Startup Kit",init);
        for(int i=0;i<numParams();++i)observedValues[i].store(param(i).toNormalised(get(i)));
        if(!std::getenv("CRATE_DICE_METADATA"))worker=std::thread([this]{run();});
    }
    ~CrateDice()override{finish.store(true);if(worker.joinable())worker.join();}
    void parameterChanged(int i,float value)override{
        if(i<0||i>=crate::Count)return;
        if(!internalChange&&!restoring.load()&&(getBool(crate::BreakEditor)||getBool(crate::FillEditor))){
            const int drumQ[]={crate::GrooveRule,crate::EditorVelocity,crate::EditorNudge,crate::EditorChance,crate::EditorRatchet,crate::PatternQA0,crate::PatternSwing,crate::PatternAccent,crate::PatternHumanize,crate::PatternDivisionProxy,crate::PatternDensityProxy,crate::PatternRollProxy,crate::PatternLengthProxy,crate::PatternTempo,crate::PatternMode,crate::PatternEnabledProxy};
            if(std::find(std::begin(drumQ),std::end(drumQ),i)!=std::end(drumQ)){InternalScope scope;setNormalised(i,observedValues[size_t(i)].load());markChanged(size_t(i));return;}
        }
        if(!internalChange&&!restoring.load()&&getBool(crate::FillEditor)&&i>=crate::BreakTrackLength&&i<=crate::BreakTrackPlacement){InternalScope scope;setNormalised(i,observedValues[size_t(i)].load());markChanged(size_t(i));return;}
        const float canonical=param(i).toNormalised(value);const bool same=observedValues[size_t(i)].exchange(canonical)==canonical;
        if(internalChange||restoring.load()||same)return;
        if(i==crate::BreakTrackOn||(i>=crate::BreakSteps0&&i<crate::BreakStepsEnd)||(i>=crate::EditorData0&&i<crate::EditorDataEnd))patternRevision.fetch_add(1,std::memory_order_relaxed);
        if(i==crate::GrooveRule||i==crate::PatternDivisionProxy||i==crate::PatternDensityProxy||i==crate::PatternLengthProxy)put(crate::GrooveBank,0);
        if(i==crate::PatternSwing||i==crate::PatternAccent||i==crate::PatternHumanize||i==crate::PatternRollProxy)put(crate::GrooveBank,1);
        if(i==crate::PatternTempo||i==crate::PatternMode||i==crate::PatternEnabledProxy)put(crate::GrooveBank,2);
        if(i>=crate::BreakTrackLength&&i<=crate::BreakTrackPlacement)put(crate::GrooveBank,3);
        if(i==crate::GrooveRule){int target=grooveRuleTarget(selected());if(target>=0)set(target,value);else put(crate::GrooveRule,0);return;}
        if(i==crate::PatternEnabledProxy&&getInt(crate::PatternMode)==0){int target=grooveRuleTarget(selected());if(target>=0)set(target,value>=.5f?float(std::max(1,getInt(target))):0);return;}
        if(i==selectParam||i==crate::PatternLengthProxy||i==crate::PatternDensityProxy||i==crate::PatternRollProxy)put(crate::EditorBank,2);
        if(i==crate::PatternEnabledProxy||i==crate::PatternSwing||i==crate::PatternAccent||i==crate::PatternHumanize)put(crate::EditorBank,1);
        if(i==crate::PatternTempo||i==crate::PatternMode)put(crate::EditorBank,3);
        if(i>=crate::EditorVelocity&&i<=crate::EditorRatchet)editorRequested[i-crate::EditorVelocity].store(int(std::lround(value)));
        if(i>=crate::EditorRowLength0&&i<crate::EditorRowLengthEnd){set(crate::PatternLength0+getInt(crate::EditorPage)*4+i-crate::EditorRowLength0,value);return;}
        if(i>=crate::EditorRowLock0&&i<crate::EditorRowLockEnd){set(crate::PatternPad0+(getInt(crate::EditorPage)*4+i-crate::EditorRowLock0)*5+1,value);return;}
        if(i>=crate::Q0&&i<crate::QEnd){put(crate::MainBank,0);int target=qTarget(i-crate::Q0);if(target>=0)setNormalised(target,getNormalised(i));return;}
        if(i==crate::OutputProxy){put(crate::MainBank,3);set(0,value);return;}
        if(i==crate::PadDistModeProxy){put(crate::MainBank,0);set(crate::PadDistMode0+selected(),value);return;}
        if(i==crate::MasterDistMode)put(crate::MainBank,2);
        if(i==crate::PadDistProxy){put(crate::MainBank,0);set(crate::PadDist0+selected(),value);return;}
        if(i==crate::NormalizeProxy){set(crate::PadFx0+selected()*4+3,value);return;}
        if(i>=crate::QB0&&i<crate::QBEnd){put(crate::MainBank,1);int target=qRepeatTarget(i-crate::QB0);if(target>=0)setNormalised(target,getNormalised(i));return;}
        if(i>=crate::PatternQA0&&i<crate::PatternQAEnd){put(crate::EditorBank,1);int target=patternRuleTarget(i-crate::PatternQA0);if(target>=0)setNormalised(target,getNormalised(i));return;}
        if(i==crate::PatternLengthProxy){set(crate::PatternLength0+selected(),value);return;}
        if(i==crate::PatternDivisionProxy){put(crate::EditorBank,2);if(getBool(crate::SelectedAux))set(patternDivisionTarget(),value);return;}
        if(i==crate::PatternDensityProxy||i==crate::PatternRollProxy){if(getBool(crate::SelectedAux))set(crate::PatternDensity0+selected()*2+i-crate::PatternDensityProxy,value);return;}
        if(i==crate::PatternEnabledProxy||i==crate::PatternLockProxy){set(crate::PatternPad0+selected()*5+i-crate::PatternEnabledProxy,value);return;}
        if(i>=crate::RepeatEnabled&&i<=crate::RepeatHumanize){set(crate::PadRepeat0+selected()*5+i-crate::RepeatEnabled,value);return;}
        if(i>=crate::DetailLevel&&i<=crate::DetailDecay){const int target=1+selected()*stride+i-crate::DetailLevel;set(target,value);return;}
        if((i>=66&&i<=68)||crate::command(i)){const bool level=value>=.5f;if(commandLevels[i].exchange(level)!=level)events[i].fetch_add(1);return;}
        if(i>=crate::MasterComp&&i<=crate::MasterRoom)put(crate::MainBank,2);if(i==crate::MasterClip)put(crate::MainBank,3);
        if((i>=crate::LaneVariation0&&i<crate::LaneVariationEnd)||(i>=crate::PadDistMode0&&i<crate::PadDistModeEnd)||(i>=crate::PadDist0&&i<crate::PadDistEnd)||(i>=crate::PadFx0&&i<crate::PadFxEnd)||i==crate::MainBank||i==crate::GrooveBank||(i>=crate::FillLength&&i<=crate::FillLock)||i==crate::FillEditor||i==crate::BreakTrackLock||i==crate::BreakEditor||i==crate::BreakTrackOn||(i>=crate::BreakSteps0&&i<crate::BreakStepsEnd)||(i>=crate::BreakTrackLength&&i<=crate::BreakTrackPlacement)||(i>=crate::OwnSeed0&&i<crate::OwnSeedEnd)||(i>=crate::PatternOwner0&&i<crate::PatternOwnerEnd)||(i>=crate::PatternDensity0&&i<crate::PatternDensityEnd)||(i>=crate::EditorData0&&i<crate::EditorDataEnd)||(i>=crate::EditorPage&&i<=crate::EditorRatchet)||(i>0&&i<66)||i==crate::View||i==crate::DetailRole||i==crate::DetailSource||i==crate::SamplePick||i==crate::BrowserCursor||i==crate::NameCharacter||i==crate::NamePosition||i==crate::AllSamples||(i>=crate::PadRepeat0&&i<crate::PadRepeatEnd)||(i>=crate::PatternRule0&&i<=crate::PatternSeed)||i==crate::PatternHumanize||i==crate::PatternAccent||i==crate::PatternMode||i==crate::PatternBar||(i>=crate::PatternLength0&&i<crate::PatternLengthEnd)||(i>=crate::PatternPad0&&i<crate::PatternPadEnd))events[i].fetch_add(1);
    }
    void prepare(double sampleRate,int)override{fx->prepare(sampleRate);}
    void reset()override{playbackCursor.store(0);breakGate.reset();breakActivity.store(false);put(crate::BreakHold,0);fx->reset();patternRevision.fetch_add(1,std::memory_order_relaxed);inputSelectedPad.store(-1,std::memory_order_relaxed);for(auto&v:voices)v.active=false;repeater.clear();recordGate.reset();previewBeat=0;}
    void saveExtraState(std::vector<uint8_t>& out)override{
        crate::Kit saved;{std::lock_guard<std::mutex> lock(control);saved=cachedKit;if(!pendingRestore.empty()){saved=decodeStateKit(pendingRestore);}}
        for(int i=0;i<16;++i){saved.pads[i].level=get(1+i*stride);saved.pads[i].tune=get(2+i*stride);saved.pads[i].decay=get(3+i*stride);saved.pads[i].locked=getBool(4+i*stride);saved.pads[i].pan=get(crate::PadFx0+i*4);saved.pads[i].filter=get(crate::PadFx0+i*4+1);saved.pads[i].send=get(crate::PadFx0+i*4+2);saved.pads[i].normalize=getBool(crate::PadFx0+i*4+3);saved.pads[i].distortion=get(crate::PadDist0+i);saved.pads[i].distortionMode=getInt(crate::PadDistMode0+i);saved.pads[i].repeat=getBool(crate::PadRepeat0+i*5);saved.pads[i].repeatRate=getInt(crate::PadRepeat0+i*5+1);saved.pads[i].repeatSwing=get(crate::PadRepeat0+i*5+2);saved.pads[i].repeatAccent=get(crate::PadRepeat0+i*5+3);saved.pads[i].repeatHumanize=get(crate::PadRepeat0+i*5+4);}std::ostringstream stream;crate::encodeKit(saved,stream);stream.precision(9);stream<<"\nAPPLIED_PATTERN_1\n";for(int i=0;i<crate::Count;++i)if(generatedParameter(i))stream<<i<<' '<<appliedPattern[i]<<'\n';stream<<"END_APPLIED\n";auto s=stream.str();out.assign(s.begin(),s.end());
    }
    static crate::Kit decodeStateKit(const std::string&state){
        auto end=state.find("\nAPPLIED_PATTERN_1\n");std::istringstream in(state.substr(0,end));return crate::decodeKit(in);
    }
    void restoreAppliedPattern(const std::string&state){
        liveChanges.fill(false);livePending.store(false);nextLiveApply={};
        commitPattern();auto begin=state.find("\nAPPLIED_PATTERN_1\n");if(begin==std::string::npos)return;
        std::istringstream in(state.substr(begin));std::string marker;in>>marker;
        std::string key;float value;while(in>>key&&key!="END_APPLIED"){
            int id=-1;try{id=std::stoi(key);}catch(...){break;}
            if(!(in>>value))break;if(id>=0&&id<crate::Count&&generatedParameter(id)&&std::isfinite(value))appliedPattern[id]=param(id).toPlain(param(id).toNormalised(value));
        }
        for(int i=0;i<crate::Count;++i)if(generatedParameter(i))put(i,appliedPattern[i]);
    }
    void loadExtraState(const uint8_t*data,size_t size)override{
        if(size>262144)return;try{std::string state(reinterpret_cast<const char*>(data),size);auto verified=decodeStateKit(state);(void)verified;
            {std::lock_guard<std::mutex> lock(control);pendingRestore=std::move(state);cachedKit=verified;for(int i=0;i<crate::Count;++i)restoreCutoff[i]=events[i].load();}restoreReady.store(true);
        }catch(const std::exception&){}
    }
    // Host chunk I/O is non-realtime. Quiesce the worker so queued UI edits cannot
    // overwrite a freshly restored selection or phrase. Audio never waits here.
    void beginHostSave(){if(worker.joinable()){for(;;){bool pending=restoreReady.load()||livePending.load();for(int i=0;i<crate::Count;++i)if(events[i].load()!=seen[i])pending=true;if(!pending&&!workerActive.load())break;std::this_thread::sleep_for(std::chrono::milliseconds(1));}}restoring.store(true);while(workerActive.load())std::this_thread::sleep_for(std::chrono::milliseconds(1));}
    void endHostSave(){restoring.store(false);}
    bool loadState(const uint8_t*data,size_t size){restoring.store(true);while(workerActive.load())std::this_thread::sleep_for(std::chrono::milliseconds(1));if(data&&size>=12&&!std::memcmp(data,"MPCP",4)){for(int i=crate::BreakTrackLength;i<crate::Count;++i)put(i,param(i).def);put(crate::BreakLength,0);put(crate::BreakTarget,0);put(crate::BreakEvery,2);put(crate::BreakPosition,0);put(crate::BreakSeed,1);for(int i=crate::PadDistMode0;i<=crate::MasterDistMode;++i)put(i,0);}
        bool ok=mpc::Plugin::internalLoadState(data,size);put(crate::View,0);put(crate::FillEditor,0);put(crate::BreakEditor,0);put(crate::BreakHold,0);put(crate::BreakActive,0);for(int i=0;i<crate::Count;++i)if((i>=66&&i<=68)||crate::command(i))commandLevels[i].store(getBool(i));restoring.store(false);if(ok&&worker.joinable())while(restoreReady.load()||workerActive.load())std::this_thread::sleep_for(std::chrono::milliseconds(1));return ok;}
    bool formatValue(int i,float value,std::string&out)override{
        // Internal display handles have no user-facing numerical value. Their raw
        // values still drive conditional UI; project recall deliberately resets the view.
        if(i==crate::FillContext||i==crate::BreakContext||(i>=crate::EditorTitle0&&i<=crate::EditorCycle)){std::lock_guard<std::mutex> lock(control);out=captions[i];if(out.empty())out=" ";return true;}
        if(i==crate::EditorNudge){out=(value>0?"+":"")+std::to_string(int(value))+" ms";return true;}if(i==crate::EditorChance){out=std::to_string(int(value))+"%";return true;}
        if(i==crate::BreakActive||i==crate::SelectedAux||i==crate::CanRoll||i==crate::Dirty||i==crate::Busy||i==crate::Pulse||(i>=crate::Wave0&&i<crate::WaveEnd)||(i>=crate::EditorCell0&&i<crate::EditorCellEnd)||i==crate::View||i==crate::PatternStep||(i>=crate::PatternCell0&&i<crate::PatternCellEnd)||(i>=crate::PatternMini0&&i<crate::PatternSelectedCellEnd)||(i>=crate::Activity0&&i<crate::ActivityEnd)){out=" ";return true;}
        if(i>=crate::PatternQA0&&i<crate::PatternQAEnd){int target=patternRuleTarget(i-crate::PatternQA0);out=target>=0?param(target).display(get(target)):"--";return true;}
        if(i==crate::PatternDensityProxy||i==crate::PatternRollProxy){out=getBool(crate::SelectedAux)?std::to_string(int(value))+"%":"--";return true;}
        if(i==crate::PatternDivisionProxy){if(!getBool(crate::SelectedAux)){out="--";return true;}out=param(patternDivisionTarget()).display(get(patternDivisionTarget()));return true;}
        if(i>=crate::Q0&&i<crate::QEnd){int target=qTarget(i-crate::Q0);if(target<0){out="--";return true;}return formatValue(target,get(target),out)||((out=param(target).display(get(target))),true);}
        if(i>=crate::QB0&&i<crate::QBEnd){int target=qRepeatTarget(i-crate::QB0);if(target<0){out="--";return true;}out=param(target).display(get(target));return true;}
        if(i==crate::DetailSource){std::lock_guard<std::mutex> lock(control);out=captions[crate::DetailSource];return true;}
        if(i==crate::SamplePick){std::lock_guard<std::mutex> lock(control);out=captions[crate::SelectedSample];return true;}
        if(i==crate::NameCharacter){out=getInt(i)==36?"SPACE":std::string(1,crate::keyboard[getInt(i)]);return true;}
        if(i==crate::BrowserCursor){out=std::to_string(int(value)+1);return true;}
        if(i==selectParam){out=std::to_string(int(value));return true;}
        if(i>=crate::KitTitle&&i<=crate::RowPosition&&(i<crate::Wave0||i>=crate::WaveEnd)){
            std::lock_guard<std::mutex> lock(control);out=captions[i];if(out.empty())out=" ";return true;}
        return false;
    }
    void markRenderThread(){auto token=uintptr_t(pthread_self());for(auto&t:renderThreads)if(t.load()==token)return;for(auto&t:renderThreads){uintptr_t empty=0;if(t.compare_exchange_strong(empty,token))return;}renderOverflow.store(true);}
    void requestHostIdle(){if(host_&&effect_)host_(effect_,audioMasterNeedIdle_Deprecated,0,0,nullptr,0.f);}
    void flush(bool uiIdle=false){if(!pendingNotifications.load(std::memory_order_acquire))return;if(!uiIdle){if(renderOverflow.load())return;auto token=uintptr_t(pthread_self());for(auto&t:renderThreads)if(t.load()==token)return;}if(flushing.test_and_set())return;if(!pendingNotifications.exchange(false,std::memory_order_acq_rel)){flushing.clear();return;}bool display=false;for(int i=0;i<crate::Count;++i)if(changed[i].exchange(false)){notifyHostParameterChanged(i);display=true;}if(display)requestDisplayUpdate();flushing.clear();}
    void process(mpc::ProcessContext& c)override{
        markRenderThread();Bank*bank;do{bank=published.load(std::memory_order_seq_cst);hazard.store(bank,std::memory_order_seq_cst);}while(bank!=published.load(std::memory_order_seq_cst));
        if(bank&&bank->generation!=audioGeneration){fx->reset();for(auto&v:voices)v.active=false;repeater.clear();audioBank=bank;audioGeneration=bank->generation;}if(!bank){hazard.store(nullptr,std::memory_order_seq_cst);return;}
        crate::VoiceControls voiceControls;std::array<crate::PadFx,16>padFx;
        for(int p=0;p<16;++p){voiceControls.increment[p]=bank->wav[p].sampleRate/c.sampleRate*std::pow(2.,get(2+p*stride)/12.);voiceControls.gain[p]=std::pow(10.f,get(1+p*stride)/20.f);voiceControls.decay[p]=std::exp(-6.907755f/(get(3+p*stride)*.001f*float(c.sampleRate)));int id=crate::PadFx0+p*4;padFx[p]={get(id),get(id+1),get(id+2),getBool(id+3),get(crate::PadDist0+p),getInt(crate::PadDistMode0+p)};}
        fx->begin(padFx,bank->peaks,mixSettings());
        const int layout=getInt(crate::PadLayout);if(layout!=audioLayout){repeater.clear();audioLayout=layout;}
        std::array<crate::RepeatSettings,16> repeatSettings;for(int i=0;i<16;++i){int r=crate::PadRepeat0+i*5;repeatSettings[i]={getInt(r+1),0,0,0};if(!getBool(r))for(int ch=0;ch<16;++ch)repeater.release(i,ch);}
        const double bpm=std::isfinite(c.transport.bpm)&&c.transport.bpm>1&&c.transport.bpm<999?c.transport.bpm:120.;
        const double beatIncrement=bpm/(60.*c.sampleRate);std::array<float,16> repeatVelocity{};
        auto strike=[&](int pad,float velocity){hitEvents[size_t(pad)].fetch_add(1,std::memory_order_relaxed);crate::triggerVoice(*bank,voices,pad,velocity);};
        const auto previewBits=preview.exchange(0);for(int i=0;i<16;++i)if(previewBits&(1u<<i))strike(i,1);
        PlaybackPattern* playback;do{playback=publishedPattern.load(std::memory_order_seq_cst);patternHazard.store(playback,std::memory_order_seq_cst);}while(playback!=publishedPattern.load(std::memory_order_seq_cst));
        const auto&pattern=playback?playback->phrase:*audioPattern;const uint32_t playbackSeed=playback?playback->seed:1;
        bool follow=getBool(crate::PatternFollow);bool running=follow?(c.transport.playing&&c.transport.ppqValid):getBool(crate::PatternPreview);
        double patternBpm=follow?bpm:get(crate::PatternTempo),patternIncrement=patternBpm/(60.*c.sampleRate);
        lastPatternBpm.store(patternBpm);double startBeat=follow?c.transport.ppqPos:previewBeat;if(!std::isfinite(startBeat)||std::abs(startBeat)>1.e9||startBeat<0)running=false;
        if(follow&&recordGate.suspended(c.transport,c.numFrames*patternIncrement))running=false;
        if(!running&&!follow)previewBeat=0;
        const double cycleBeats=pattern.bars*4.;int bar=running?int(std::floor(startBeat/cycleBeats)):0,nextHit=0;double local=running?startBeat-bar*cycleBeats:0;
        while(nextHit<pattern.count&&pattern.hits[nextHit].beat<=local-patternIncrement+1.e-10)++nextHit;
        int midi=0;
        for(int frame=0;frame<c.numFrames;++frame){
            while(midi<c.numMidiEvents&&c.midi[midi].sampleOffset<=frame){const auto&e=c.midi[midi++];if(e.isAllNotesOff())reset();if(e.isNoteOn()||e.isNoteOff()){
                const int pad=crate::padForNote(e.note(),layout);if(e.isNoteOn()){midiInputPacked.store(uint32_t(e.note())|(uint32_t(e.channel())<<8)|(uint32_t(pad+1)<<16),std::memory_order_relaxed);midiInputSerial.fetch_add(1,std::memory_order_release);}if(pad>=0){if(e.isNoteOn()){inputSelectedPad.store(pad,std::memory_order_relaxed);strike(pad,e.velocity()/127.f);if(getBool(crate::PadRepeat0+pad*5))repeater.press(pad,e.channel(),e.velocity()/127.f,repeatSettings[size_t(pad)]);}else repeater.release(pad,e.channel());}
            }}
            {const uint32_t hits=repeater.tick(beatIncrement,repeatSettings,repeatVelocity);for(int p=0;p<16;++p)if(hits&(1u<<p))strike(p,repeatVelocity[size_t(p)]);}
            if(running){double beat=startBeat+frame*patternIncrement;while(nextHit<pattern.count&&bar*cycleBeats+pattern.hits[nextHit].beat<=beat+1.e-9){auto&h=pattern.hits[nextHit++];int pad=h.lane;if(pad>=0&&crate::playChance(h,bar,playbackSeed))strike(pad,h.velocity);}if(beat>=(bar+1)*cycleBeats-1.e-9){++bar;nextHit=0;while(nextHit<pattern.count&&bar*cycleBeats+pattern.hits[nextHit].beat<=beat+1.e-9){auto&h=pattern.hits[nextHit++];int pad=h.lane;if(pad>=0&&crate::playChance(h,bar,playbackSeed))strike(pad,h.velocity);}}}
            uint16_t mute=running&&playback?playback->breaks.at(startBeat+frame*patternIncrement):0;
            auto gate=breakGate.tick(mute,c.sampleRate);breakActivity.store(mute!=0,std::memory_order_relaxed);
            float left=0,right=0;crate::mixFrame(*bank,voices,voiceControls,*fx,left,right,gate);c.outputs[0][frame]=left;c.outputs[1][frame]=right;
        }const double lastBeat=startBeat+std::max(0,c.numFrames-1)*patternIncrement;
        playbackCursor.store(running?uint32_t(1+int(std::fmod(lastBeat,cycleBeats)*4+1.e-9)):0);
        if(running&&!follow)previewBeat=startBeat+c.numFrames*patternIncrement;
        patternHazard.store(nullptr,std::memory_order_seq_cst);hazard.store(nullptr,std::memory_order_seq_cst);
    }
};
static VstIntPtr crateDispatch(AEffect*e,VstInt32 op,VstInt32 index,VstIntPtr value,void*ptr,float opt){auto*p=static_cast<CrateDice*>(e->object);if(op==effOpen){auto result=mpc::detail::dispatcher(e,op,index,value,ptr,opt);p->requestHostIdle();return result;}if(op==effGetChunk){p->beginHostSave();auto result=mpc::detail::dispatcher(e,op,index,value,ptr,opt);p->endHostSave();return result;}if(op==effSetChunk)return p->loadState(static_cast<const uint8_t*>(ptr),size_t(value))?1:0;if(op==effIdle_Deprecated||op==effEditIdle){p->flush(true);return 1;}if(op==effGetParamDisplay||op==effGetParamName)p->flush();return mpc::detail::dispatcher(e,op,index,value,ptr,opt);}
static float crateGet(AEffect*e,VstInt32 index){static_cast<CrateDice*>(e->object)->flush();return mpc::detail::getParameter(e,index);}
extern "C" MPC_EXPORT AEffect* VSTPluginMain(audioMasterCallback host){if(host&&host(nullptr,audioMasterVersion,0,0,nullptr,0)==0)return nullptr;auto*e=mpc::detail::createEffect(new CrateDice(),host);if(e){e->dispatcher=crateDispatch;e->getParameter=crateGet;static_cast<CrateDice*>(e->object)->requestHostIdle();}return e;}
#if defined(__APPLE__)
extern "C" MPC_EXPORT AEffect* main_macho(audioMasterCallback host){return VSTPluginMain(host);}
#endif
