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

static string read_file(const string& path){
    ifstream in(path);
    if(!in) throw runtime_error("cannot open: " + path);
    stringstream ss; ss << in.rdbuf();
    return ss.str();
}
static void write_file(const string& path, const string& s){
    ofstream out(path);
    if(!out) throw runtime_error("cannot write: " + path);
    out << s;
}

int main(int argc,char** argv){
    string in_path, out_path;
    for(int i=1;i<argc;i++){
        string a=argv[i];
        if(a=="--in" && i+1<argc) in_path=argv[++i];
        else if(a=="--out" && i+1<argc) out_path=argv[++i];
    }
    if(in_path.empty()||out_path.empty()){
        cerr << "Usage: app --in <md> --out <md>\n";
        return 1;
    }

    string text;
    try{ text = read_file(in_path); }
    catch(exception& e){ cerr << "[ERROR] "<<e.what()<<"\n"; return 1; }

    // Plus: extract bullets from handout
    vector<string> bullets;
    {
        stringstream ss(text);
        string line;
        while(getline(ss,line)){
            string s=line;
            s.erase(s.begin(), find_if(s.begin(), s.end(), [](unsigned char c){return !isspace(c);}));
            if(s.rfind("- ",0)==0) bullets.push_back(s.substr(2));
        }
    }

    vector<string> points;
    for(auto& b: bullets){
        if((int)points.size()>=10) break;
        points.push_back(b);
    }

    // Basic TL;DR template
    vector<string> tldr = {
        "HTTP 定義了請求與回應方式。",
        "API 常用 JSON 傳資料。",
        "API Key 不可外洩。",
    };

    vector<string> quiz = {
        "GET 常用來做什麼？",
        "404 代表什麼？",
        "為什麼不能把 API Key 放到 GitHub？",
        "JSON 的用途？",
        "錯誤處理為什麼重要？",
    };

    ostringstream out;
    out << "# 校園助教小幫手輸出\n\n";
    out << "## TL;DR\n";
    for(auto& s: tldr) out << "- " << s << "\n";
    out << "\n## 10 個重點\n";
    if(points.empty()) out << "- （無）\n";
    else for(auto& p: points) out << "- " << p << "\n";
    out << "\n## 小測\n";
    for(int i=0;i<(int)quiz.size();i++) out << (i+1) << ") " << quiz[i] << "\n";

    try{ write_file(out_path, out.str()); }
    catch(exception& e){ cerr << "[ERROR] "<<e.what()<<"\n"; return 1; }

    cout << "Wrote: " << out_path << "\n";
    return 0;
}
