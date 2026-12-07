// Crate Dice kit/catalog operations. Non-realtime only. MIT.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <random>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
namespace crate {
namespace fs = std::filesystem;
enum class Role { Unknown, Kick, Snare, Clap, Snap, ClosedHat, OpenHat, Hat, Perc, Tom, Crash, Ride, FX, Texture, Sub, Loop };
inline const std::array<const char*,17> names={"Unknown","Kick","Snare","Clap","Snap","Closed Hat","Open Hat","Hat","Perc","Tom","Crash","Ride","FX","Texture","Sub","Loop"};
inline std::string words(std::string s) {
    for(auto& c:s) { const auto u=static_cast<unsigned char>(c); c=(u>='A'&&u<='Z')?char(u+32):((u>='a'&&u<='z')||(u>='0'&&u<='9')?c:' '); }
    return " "+s+" ";
}
inline bool token(const std::string& s,const std::string& t) {return s.find(" "+t+" ")!=std::string::npos;}
// Filename/path evidence only: long one-shots must not be rejected by duration.
inline bool loopPart(const std::string& part) {
    const auto s=words(fs::path(part).stem().string());
    for(const auto* t:{"loop","loops","drumloop","drumloops","toploop","toploops","break","breaks"})if(token(s,t))return true;
    std::istringstream in(s);std::vector<std::string> ts;std::string t;while(in>>t)ts.push_back(t);
    auto tempo=[](const std::string& v){if(v.empty()||v.size()>3||!std::all_of(v.begin(),v.end(),[](char c){return c>='0'&&c<='9';}))return false;int n=std::stoi(v);return n>=30&&n<=400;};
    for(size_t i=0;i<ts.size();++i){const auto&v=ts[i];if(v.size()>3&&((v.compare(0,3,"bpm")==0&&tempo(v.substr(3)))||(v.compare(v.size()-3,3,"bpm")==0&&tempo(v.substr(0,v.size()-3)))))return true;if(v=="bpm"&&((i&&tempo(ts[i-1]))||(i+1<ts.size()&&tempo(ts[i+1]))))return true;}
    return false;
}
inline bool loopPath(const fs::path& path){for(const auto&part:path)if(loopPart(part.string()))return true;return false;}
inline Role classifyPart(const std::string& part) {
    const auto s=words(part);
    auto any=[&](std::initializer_list<const char*> ts){for(auto t:ts) if(token(s,t))return true;return false;};
    if(loopPart(part))return Role::Loop;
    if(any({"ohh","openhat","openhats"}) || (any({"open"})&&any({"hat","hats","hihat","hihats"})))return Role::OpenHat;
    if(any({"chh","closedhat","closedhats"}) || (any({"closed","close"})&&any({"hat","hats","hihat","hihats"})))return Role::ClosedHat;
    if(any({"kick","kicks","bd","bassdrum"}))return Role::Kick;
    if(any({"snare","snares","sd"}))return Role::Snare;
    if(any({"clap","claps"}))return Role::Clap;
    if(any({"snap","snaps"}))return Role::Snap;
    if(any({"hihat","hihats","hat","hats","hh"}))return Role::Hat;
    if(any({"crash","crashes"}))return Role::Crash;
    if(any({"ride","rides"}))return Role::Ride;
    if(any({"tom","toms"}))return Role::Tom;
    if(any({"perc","percs","percussion","shaker","shakers","conga","bongo","rim","rimshot","cowbell"}))return Role::Perc;
    if(any({"sub","subs","808"}))return Role::Sub;
    if(any({"texture","textures"}))return Role::Texture;
    if(any({"fx","effect","effects","riser"}))return Role::FX;
    return Role::Unknown;
}
inline Role classify(const fs::path& relative) {
    if(loopPath(relative))return Role::Loop;
    auto role=classifyPart(relative.stem().string());
    if(role!=Role::Unknown&&role!=Role::Hat)return role;
    const auto filenameRole=role;
    for(auto parent=relative.parent_path();!parent.empty();parent=parent.parent_path()) {
        role=classifyPart(parent.filename().string()); if(role!=Role::Unknown){if(filenameRole==Role::Hat&&role!=Role::ClosedHat&&role!=Role::OpenHat)return filenameRole;return role;}
    }
    return filenameRole;
}
struct Sample {fs::path path;Role role;fs::path root;bool loop=false;};
inline bool loopSample(const Sample&s){return s.loop||s.role==Role::Loop;}
struct Source {fs::path path;bool enabled=true;};
struct Catalog {std::vector<Sample> samples;std::vector<std::string> errors;bool truncated=false;};
inline Catalog scan(const std::vector<Source>& sources,size_t maxFiles=50000) {
    Catalog c;std::set<fs::path> visited;
    for(const auto& source:sources)if(source.enabled) {
        std::error_code ec;auto root=fs::canonical(source.path,ec);
        if(ec||!fs::is_directory(root)){c.errors.push_back("Unavailable folder: "+source.path.string());continue;}
        fs::recursive_directory_iterator it(root,fs::directory_options::skip_permission_denied,ec),end;
        for(;it!=end;it.increment(ec)) {
            if(ec){c.errors.push_back(ec.message());ec.clear();continue;}
            if(it.depth()>24){it.disable_recursion_pending();continue;}
            const auto file=it->path();
            if(it->is_symlink(ec)){if(it->is_directory(ec))it.disable_recursion_pending();continue;}
            if(!it->is_regular_file(ec))continue;
            auto ext=words(file.extension().string());if(ext!="  wav ")continue;
            if(file.filename().string().rfind("._",0)==0)continue;
            if(!visited.insert(file).second)continue;
            if(c.samples.size()>=maxFiles){c.truncated=true;return c;}
            std::ifstream in(file,std::ios::binary);char header[12]{};in.read(header,12);
            if(in.gcount()!=12||std::string(header,4)!="RIFF"||std::string(header+8,4)!="WAVE") {c.errors.push_back("Invalid WAV: "+file.filename().string());continue;}
            c.samples.push_back({file,classify(root.filename()/file.lexically_relative(root)),root,loopPath(file)});
        }
    }
    std::sort(c.samples.begin(),c.samples.end(),[](const Sample&a,const Sample&b){return a.path<b.path;});return c;
}
struct Pad {Role role=Role::Unknown;fs::path sample;bool locked=false;float level=-6,tune=0,decay=2000;int choke=0;fs::path source;bool repeat=false;int repeatRate=6;float pan=0,filter=0,send=100,distortion=0;int distortionMode=0;bool normalize=false;float repeatSwing=0,repeatAccent=25,repeatHumanize=0;};
struct Kit {std::string name="Untitled Kit";std::array<Pad,16> pads;std::vector<Source> sources;};
inline Kit emptyKit() {
    Kit k;const Role roles[]={Role::Kick,Role::Snare,Role::ClosedHat,Role::OpenHat,Role::Clap,Role::Snap,Role::Hat,Role::Snare,Role::Perc,Role::Perc,Role::Perc,Role::Perc,Role::FX,Role::Texture,Role::Sub,Role::Crash};
    for(int i=0;i<16;++i){k.pads[i].role=roles[i];if(i==2||i==3||i==6)k.pads[i].choke=1;}return k;
}
struct RollReport {int changed=0,locked=0;std::vector<int> missing;};
inline RollReport roll(Kit& kit,const Catalog& c,uint32_t seed) {
    std::mt19937 rng(seed);RollReport report;std::set<fs::path> usedPerc;
    for(const auto&p:kit.pads)if(p.locked&&p.role==Role::Perc&&!p.sample.empty())usedPerc.insert(p.sample);
    for(int i=0;i<16;++i) {
        auto& p=kit.pads[i];if(p.locked){++report.locked;continue;}
        std::vector<const Sample*> candidates;
        for(const auto& s:c.samples)if(s.role==p.role&&s.role!=Role::Unknown&&!loopSample(s) && (p.source.empty()||s.root==p.source) && (p.role!=Role::Perc||!usedPerc.count(s.path)))candidates.push_back(&s);
        if(candidates.empty()){report.missing.push_back(i);continue;}
        if(candidates.size()>1)candidates.erase(std::remove_if(candidates.begin(),candidates.end(),[&](const Sample*s){return s->path==p.sample;}),candidates.end());
        const auto& next=*candidates[std::uniform_int_distribution<size_t>(0,candidates.size()-1)(rng)];
        if(next.path!=p.sample)++report.changed;p.sample=next.path;
        if(p.role==Role::Perc)usedPerc.insert(p.sample);
    }return report;
}
// Isolate sound Dice while treating other percussion assignments as occupied.
inline RollReport rollPad(Kit&kit,const Catalog&catalog,uint32_t seed,int pad){
 RollReport result;if(pad<0||pad>=16)return result;if(kit.pads[pad].locked){result.locked=1;return result;}
 auto isolated=kit;for(int i=0;i<16;++i)if(i!=pad)isolated.pads[i].locked=true;
 result=roll(isolated,catalog,seed);result.locked=0;kit.pads[pad].sample=isolated.pads[pad].sample;return result;
}
inline void checkText(const std::string& s) {if(s.size()>8192||s.find_first_of("\r\n\0",0,3)!=std::string::npos)throw std::runtime_error("Invalid text field");}
inline void validate(const Kit& k) {
    checkText(k.name);if(k.sources.size()>32)throw std::runtime_error("Too many sources");for(const auto&source:k.sources)checkText(source.path.string());if(k.name.empty())throw std::runtime_error("Empty kit name");
    for(const auto&p:k.pads) {
        checkText(p.sample.string());checkText(p.source.string());
        if(int(p.role)<0||int(p.role)>int(Role::Loop)||p.role==Role::Loop||!std::isfinite(p.level)||p.level<-60||p.level>6||!std::isfinite(p.tune)||p.tune<-24||p.tune>24||!std::isfinite(p.decay)||p.decay<5||p.decay>16000||!std::isfinite(p.pan)||!std::isfinite(p.distortion)||p.distortion<0||p.distortion>100||p.distortionMode<0||p.distortionMode>2||p.pan<-100||p.pan>100||!std::isfinite(p.filter)||p.filter<0||p.filter>100||!std::isfinite(p.send)||p.send<0||p.send>100||p.choke<0||p.choke>32||p.repeatRate<0||p.repeatRate>14||!std::isfinite(p.repeatSwing)||p.repeatSwing<0||p.repeatSwing>100||!std::isfinite(p.repeatAccent)||p.repeatAccent<0||p.repeatAccent>100||!std::isfinite(p.repeatHumanize)||p.repeatHumanize<0||p.repeatHumanize>100)throw std::runtime_error("Invalid pad setting");
    }
}
inline void encodeKit(const Kit& k,std::ostream& out) {
    validate(k);
    out<<"CRATE_DICE_KIT 6\n"<<std::quoted(k.name)<<'\n'<<std::setprecision(9);
    for(const auto&p:k.pads)out<<int(p.role)<<' '<<std::quoted(p.sample.string())<<' '<<p.locked<<' '<<p.level<<' '<<p.tune<<' '<<p.decay<<' '<<p.choke<<' '<<std::quoted(p.source.string())<<'\n';
    out<<"SOURCES "<<k.sources.size()<<'\n';for(const auto&source:k.sources)out<<std::quoted(source.path.string())<<' '<<source.enabled<<'\n';
    out<<"REPEAT\n";for(const auto&p:k.pads)out<<p.repeat<<' '<<p.repeatRate<<' '<<p.repeatSwing<<' '<<p.repeatAccent<<' '<<p.repeatHumanize<<'\n';
    out<<"FX\n";for(const auto&p:k.pads)out<<p.pan<<' '<<p.filter<<' '<<p.send<<' '<<p.normalize<<'\n';
    out<<"PAD_DISTORTION\n";for(const auto&p:k.pads)out<<p.distortion<<'\n';
    out<<"PAD_DISTORTION_TYPE\n";for(const auto&p:k.pads)out<<p.distortionMode<<'\n';
    if(!out)throw std::runtime_error("Kit encode failed");
}
inline void writeKit(const Kit& k,const fs::path& file) {
    validate(k);std::ofstream out(file,std::ios::binary|std::ios::trunc);if(!out)throw std::runtime_error("Cannot write kit");encodeKit(k,out);out.flush();if(!out)throw std::runtime_error("Kit write failed");
}
inline Kit decodeKit(std::istream& in,const fs::path& base={}) {
    std::string magic;int version=0;Kit k;
    if(!(in>>magic>>version)||magic!="CRATE_DICE_KIT"||(version!=1&&version!=2&&version!=3&&version!=4&&version!=5&&version!=6)||!(in>>std::quoted(k.name)))throw std::runtime_error("Unsupported kit format");
    for(auto&p:k.pads) {
        int role=0,lock=0;std::string sample,source;
        if(!(in>>role>>std::quoted(sample)>>lock>>p.level>>p.tune>>p.decay>>p.choke>>std::quoted(source))||lock<0||lock>1)throw std::runtime_error("Invalid kit data");
        p.role=Role(role);p.locked=lock!=0;p.sample=sample;p.source=source;
        if(!p.sample.empty()&&p.sample.is_relative())p.sample=(base/p.sample).lexically_normal();
    }
    if(version>=2){std::string key;size_t count=0;if(!(in>>key>>count)||key!="SOURCES"||count>32)throw std::runtime_error("Invalid source list");for(size_t i=0;i<count;++i){std::string path;int enabled;if(!(in>>std::quoted(path)>>enabled)||enabled<0||enabled>1)throw std::runtime_error("Invalid source entry");auto root=fs::path(path);if(root.is_relative())root=(base/root).lexically_normal();k.sources.push_back({root,enabled!=0});}}
    if(version>=3){std::string key;if(!(in>>key)||key!="REPEAT")throw std::runtime_error("Missing pad repeat settings");for(auto&p:k.pads){int enabled;if(!(in>>enabled>>p.repeatRate>>p.repeatSwing>>p.repeatAccent>>p.repeatHumanize)||enabled<0||enabled>1)throw std::runtime_error("Invalid repeat settings");p.repeat=enabled!=0;}}
    if(version>=4){std::string key;if(!(in>>key)||key!="FX")throw std::runtime_error("Missing pad FX");for(auto&p:k.pads){int n;if(!(in>>p.pan>>p.filter>>p.send>>n)||n<0||n>1)throw std::runtime_error("Invalid FX");p.normalize=n!=0;}}
    if(version>=5){std::string key;if(!(in>>key)||key!="PAD_DISTORTION")throw std::runtime_error("Missing pad distortion");for(auto&p:k.pads)if(!(in>>p.distortion))throw std::runtime_error("Invalid pad distortion");}
    if(version>=6){std::string key;if(!(in>>key)||key!="PAD_DISTORTION_TYPE")throw std::runtime_error("Missing pad distortion type");for(auto&p:k.pads)if(!(in>>p.distortionMode))throw std::runtime_error("Invalid pad distortion type");}
    in>>std::ws;if(!in.eof())throw std::runtime_error("Unexpected trailing kit data");validate(k);return k;
}
inline Kit loadKit(const fs::path& file) {
    std::error_code ec;auto bytes=fs::file_size(file,ec);if(ec||bytes>262144)throw std::runtime_error("Kit missing or too large");std::ifstream in(file);return decodeKit(in,file.parent_path());
}
// New file or explicitly approved overwrite; rename same-directory staging atomically.
inline void saveKit(const Kit& k,const fs::path& file,bool overwrite=false) {
    if(fs::exists(file)&&!overwrite)throw std::runtime_error("Kit exists; use Save As or explicit overwrite");
    auto tmp=file;tmp+=".writing";
    if(!fs::create_directory(tmp))throw std::runtime_error("Save is busy or incomplete staging exists");
    try{if(fs::exists(file)&&!overwrite)throw std::runtime_error("Kit exists");writeKit(k,tmp/"Kit.cdkit");fs::rename(tmp/"Kit.cdkit",file);fs::remove(tmp);}catch(...){std::error_code ec;fs::remove_all(tmp,ec);throw;}

}
inline void collectKit(const Kit& original,const fs::path& destination) {
    if(fs::exists(destination))throw std::runtime_error("Output folder exists");
    auto staging=destination;staging+=".writing";
    if(fs::exists(staging))throw std::runtime_error("Output staging exists");
    validate(original);Kit k=original;
    if(!fs::create_directory(staging))throw std::runtime_error("Output staging busy");k.sources={{fs::path("Samples"),true}};
    try {
        fs::create_directories(staging/"Samples");
        for(int i=0;i<16;++i)if(!k.pads[i].sample.empty()) {
            auto relative=fs::path("Samples")/(std::to_string(i+1)+"-"+k.pads[i].sample.filename().string());
            fs::copy_file(k.pads[i].sample,staging/relative);k.pads[i].sample=relative;k.pads[i].source.clear();
        }
        writeKit(k,staging/"Kit.cdkit");fs::rename(staging,destination);
    }catch(...){std::error_code ec;fs::remove_all(staging,ec);throw;}
}
} // namespace crate
