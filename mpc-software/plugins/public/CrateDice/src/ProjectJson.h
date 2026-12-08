// Small worker-only JSON reader/writer for the native project schema. Original, MIT.
#pragma once
#include <map>
#include <vector>
#include <string>
#include <stdexcept>
#include <sstream>
#include <iomanip>
namespace crate {
struct ProjectJson {
    enum Kind { Null,Bool,Number,String,Array,Object } kind=Null;
    std::string value;std::vector<ProjectJson> items;std::map<std::string,ProjectJson> fields;
    ProjectJson()=default;ProjectJson(const char*s):kind(String),value(s){}ProjectJson(std::string s):kind(String),value(std::move(s)){}
    ProjectJson(bool b):kind(Bool),value(b?"true":"false"){}ProjectJson(int n):kind(Number),value(std::to_string(n)){}
    ProjectJson(double n):kind(Number){std::ostringstream s;s<<std::setprecision(17)<<n;value=s.str();}
    static ProjectJson array(){ProjectJson v;v.kind=Array;return v;}
    ProjectJson& operator[](const std::string& key){if(kind==Null)kind=Object;if(kind!=Object)throw std::runtime_error("Invalid project object");return fields[key];}
    ProjectJson& at(size_t i){return items.at(i);}
    std::string dump()const{if(kind==Null)return "null";if(kind==Bool||kind==Number)return value;if(kind==String){std::string out="\"";const char*hex="0123456789abcdef";for(unsigned char c:value){if(c=='"'||c=='\\'){out+='\\';out+=char(c);}else if(c<32){out+="\\u00";out+=hex[c>>4];out+=hex[c&15];}else out+=char(c);}return out+'"';}std::string out=kind==Array?"[":"{";bool first=true;auto comma=[&]{if(!first)out+=',';first=false;};if(kind==Array)for(const auto& v:items){comma();out+=v.dump();}else for(const auto&kv:fields){comma();out+=ProjectJson(kv.first).dump()+':'+kv.second.dump();}return out+(kind==Array?"]":"}");}
    static ProjectJson parse(const std::string& text){
        struct Reader{const std::string&s;size_t p=0;
            void space(){while(p<s.size()&&std::isspace(static_cast<unsigned char>(s[p])))++p;}
            char take(){if(p>=s.size())throw std::runtime_error("Truncated project schema");return s[p++];}
            void expect(char c){space();if(take()!=c)throw std::runtime_error("Invalid project schema");}
            std::string string(){expect('"');std::string out;for(;;){char c=take();if(c=='"')break;if(c=='\\'){c=take();if(c=='n')c='\n';else if(c=='r')c='\r';else if(c=='t')c='\t';else if(c=='b')c='\b';else if(c=='f')c='\f';else if(c!='"'&&c!='\\'&&c!='/')throw std::runtime_error("Unsupported project schema escape");}out+=c;}return out;}
            ProjectJson read(int depth=0){if(depth>96)throw std::runtime_error("Project schema too deep");space();if(p>=s.size())throw std::runtime_error("Empty project schema");ProjectJson v;char c=s[p];if(c=='"')return ProjectJson(string());if(c=='{'||c=='['){++p;v.kind=c=='{'?Object:Array;space();if(p<s.size()&&s[p]==(c=='{'?'}':']')){++p;return v;}for(;;){if(c=='{'){auto key=string();expect(':');v.fields.emplace(key,read(depth+1));}else v.items.push_back(read(depth+1));space();char end=take();if(end==(c=='{'?'}':']'))break;if(end!=',')throw std::runtime_error("Invalid project schema separator");}return v;}
                size_t begin=p;while(p<s.size()&&s[p]!=','&&s[p]!=']'&&s[p]!='}'&&!std::isspace(static_cast<unsigned char>(s[p])))++p;v.value=s.substr(begin,p-begin);if(v.value=="null")v.kind=Null;else if(v.value=="true"||v.value=="false")v.kind=Bool;else{v.kind=Number;if(v.value.empty()||v.value.find_first_not_of("-+.eE0123456789")!=std::string::npos)throw std::runtime_error("Invalid project number");}return v;
            }
        }r{text};auto v=r.read();r.space();if(r.p!=text.size())throw std::runtime_error("Trailing project schema data");return v;
    }
};
// RFC1952 gzip using uncompressed DEFLATE blocks: no target-specific zlib dependency.
inline void writeProjectGzip(const std::string& text,const std::string& path){
    std::ofstream out(path,std::ios::binary);for(int b:{31,139,8,0,0,0,0,0,0,3})out.put(char(b));uint32_t crc=0xffffffffu;
    for(unsigned char b:text){crc^=b;for(int i=0;i<8;++i)crc=(crc>>1)^(0xedb88320u&uint32_t(-int(crc&1)));}
    size_t pos=0;do{uint16_t count=uint16_t(std::min<size_t>(65535,text.size()-pos));out.put(pos+count==text.size()?1:0);for(uint16_t n:{count,uint16_t(~count)}){out.put(char(n));out.put(char(n>>8));}out.write(text.data()+pos,count);pos+=count;}while(pos<text.size());
    for(uint32_t n:{~crc,uint32_t(text.size())})for(int i=0;i<4;++i)out.put(char(n>>(i*8)));out.flush();if(!out)throw std::runtime_error("Cannot write native MPC project");
}
} // namespace crate
