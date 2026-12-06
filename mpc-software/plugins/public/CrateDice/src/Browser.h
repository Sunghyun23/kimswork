// Bounded storage navigator, independent of native MPC browser. MIT.
#pragma once
#include "Core.h"
namespace crate {
struct BrowserRow {fs::path path;bool folder=false;};
struct Browser {
    std::vector<fs::path> roots;fs::path current;std::vector<BrowserRow> rows;size_t page=0;std::string error;
    static bool below(const fs::path& path,const fs::path& root){auto p=path.begin(),r=root.begin();for(;r!=root.end();++p,++r)if(p==path.end()||*p!=*r)return false;return true;}
    bool allowed(const fs::path& path)const{for(const auto&root:roots)if(below(path,root))return true;return false;}
    void discover(){
        roots.clear();if(const char*test=std::getenv("CRATE_DICE_ROOT")){std::error_code ec;auto p=fs::canonical(test,ec);if(!ec)roots.push_back(p);}
        else{std::ifstream mounts("/proc/mounts");std::string device,mount,type,rest;while(mounts>>device>>mount>>type){std::getline(mounts,rest);for(size_t pos;(pos=mount.find("\\040"))!=std::string::npos;)mount.replace(pos,4," ");
                if((mount.rfind("/media/",0)==0||mount=="/nvme")&&(type=="exfat"||type=="vfat"||type=="ext4"||type=="ntfs"||type=="fuseblk")){std::error_code ec;auto root=fs::canonical(mount,ec);if(!ec&&std::find(roots.begin(),roots.end(),root)==roots.end())roots.push_back(root);}}
        }
        std::sort(roots.begin(),roots.end());showRoots();
    }
    void showRoots(){current.clear();page=0;rows.clear();for(const auto&root:roots)rows.push_back({root,true});error=roots.empty()?"No storage found":"";}
    void open(const fs::path& path,const std::string& extension=""){
        std::error_code ec;auto canonical=fs::canonical(path,ec);if(ec||!allowed(canonical)||!fs::is_directory(canonical))throw std::runtime_error("Folder unavailable");
        current=canonical;page=0;rows.clear();error.clear();fs::directory_iterator it(current,fs::directory_options::skip_permission_denied,ec),end;
        if(ec)throw std::runtime_error("Cannot read folder");size_t seen=0;
        for(;it!=end;it.increment(ec)){if(ec){error=ec.message();ec.clear();continue;}if(++seen>100000||rows.size()>=4096){error="Folder list limited to 4096 entries";break;}
            auto name=it->path().filename().string();if(name.empty()||name[0]=='.'||it->is_symlink(ec))continue;const bool dir=it->is_directory(ec);if(!dir&&(!it->is_regular_file(ec)||(extension.empty()||words(it->path().extension().string())!=words(extension))))continue;rows.push_back({it->path(),dir});}
        std::sort(rows.begin(),rows.end(),[](const auto&a,const auto&b){return a.folder!=b.folder?a.folder>b.folder:a.path.filename()<b.path.filename();});
    }
    void up(const std::string& extension=""){if(current.empty())return;for(const auto&root:roots)if(current==root){showRoots();return;}open(current.parent_path(),extension);}
    size_t pages()const{return std::max<size_t>(1,(rows.size()+7)/8);}
    void step(int direction){if(direction<0){if(page)--page;}else if(page+1<pages())++page;}
    const BrowserRow* row(size_t n)const{const auto i=page*8+n;return n<8&&i<rows.size()?&rows[i]:nullptr;}
};
} // namespace crate
