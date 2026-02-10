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

#include <filesystem>
using namespace std;
namespace fs = std::filesystem;

static string read_file(const fs::path& p){
    ifstream in(p);
    if(!in) throw runtime_error("cannot open: " + p.string());
    stringstream ss; ss << in.rdbuf();
    return ss.str();
}
static void write_file(const string& path, const string& s){
    ofstream out(path);
    if(!out) throw runtime_error("cannot write: " + path);
    out << s;
}
static string first_title(const string& text){
    stringstream ss(text);
    string line;
    while(getline(ss,line)){
        if(line.rfind("# ",0)==0) return line.substr(2);
    }
    return "(無標題)";
}

int main(int argc,char** argv){
    string in_dir, out_path;
    for(int i=1;i<argc;i++){
        string a=argv[i];
        if(a=="--in" && i+1<argc) in_dir=argv[++i];
        else if(a=="--out" && i+1<argc) out_path=argv[++i];
    }
    if(in_dir.empty()||out_path.empty()){
        cerr << "Usage: app --in <dir> --out <md>\n";
        return 1;
    }

    vector<fs::path> files;
    for(auto& e: fs::directory_iterator(in_dir)){
        if(e.is_regular_file() && e.path().extension()==".md") files.push_back(e.path());
    }
    sort(files.begin(), files.end());

    vector<string> titles;
    for(auto& p: files){
        auto t = read_file(p);
        titles.push_back(first_title(t));
    }

    ostringstream out;
    out << "# 週摘要\n\n";
    out << "## 本週筆記\n";
    for(auto& t: titles) out << "- " << t << "\n";
    out << "\n## 統計\n";
    out << "- 篇數：" << (int)titles.size() << "\n";

    write_file(out_path, out.str());
    cout << "Wrote: " << out_path << "\n";
    return 0;
}
