#include <algorithm>
#include <array>
#include <cctype>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

static map<string,string> read_kv(const string& path){
    ifstream in(path);
    if(!in) throw runtime_error("cannot open: " + path);
    map<string,string> m;
    string line;
    while(getline(in,line)){
        if(line.empty()) continue;
        auto pos=line.find('=');
        if(pos==string::npos) continue;
        m[line.substr(0,pos)] = line.substr(pos+1);
    }
    return m;
}

int main(int argc,char** argv){
    string cfg_path, out_path="weekly_report.md";
    bool dry=false;
    for(int i=1;i<argc;i++){
        string a=argv[i];
        if(a=="--config" && i+1<argc) cfg_path=argv[++i];
        else if(a=="--out" && i+1<argc) out_path=argv[++i];
        else if(a=="--dry-run") dry=true;
    }
    if(cfg_path.empty()){
        cerr << "Usage: app --config <file> [--out <md>] [--dry-run]\n";
        return 1;
    }

    auto cfg = read_kv(cfg_path);
    string att = cfg["attendance"]; 
    string grd = cfg["grades"]; 

    if(dry){
        cout << "DRY RUN\n";
        cout << "attendance="<<att<<"\n";
        cout << "grades="<<grd<<"\n";
        cout << "out="<<out_path<<"\n";
        return 0;
    }

    // Reuse Week04 logic by calling its compiled app is too much here.
    // For teaching: just write a stub report that states paths (students can extend).
    ofstream out(out_path);
    if(!out) { cerr << "[ERROR] cannot write\n"; return 1; }
    out << "# Weekly Job\n\n";
    out << "attendance=" << att << "\n";
    out << "grades=" << grd << "\n";
    out << "\n（延伸：把 Week04 的統計整合進來）\n";
    cout << "Wrote: " << out_path << "\n";
    return 0;
}
