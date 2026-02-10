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

static vector<string> split_csv_line(const string& line) {
    vector<string> out;
    string cur;
    for (char c : line) {
        if (c == ',') { out.push_back(cur); cur.clear(); }
        else cur.push_back(c);
    }
    out.push_back(cur);
    return out;
}

static void die(const string& msg){
    cerr << "[ERROR] " << msg << "\n";
    exit(1);
}

int main(int argc,char** argv){
    string path;
    for(int i=1;i<argc;i++){
        string a=argv[i];
        if(a=="--grades" && i+1<argc) path=argv[++i];
    }
    if(path.empty()) {
        cerr << "Usage: app --grades <csv>\n";
        return 1;
    }

    ifstream in(path);
    if(!in) die("找不到檔案：" + path);

    string header;
    if(!getline(in, header)) die("CSV 是空的");
    auto cols = split_csv_line(header);

    auto has = [&](const string& k){ return find(cols.begin(), cols.end(), k) != cols.end(); };
    if(!has("student_id")||!has("name")||!has("midterm")||!has("final")) {
        die("缺少欄位（需要 student_id,name,midterm,final）");
    }

    int line_no = 1;
    string line;
    while(getline(in,line)){
        line_no++;
        if(line.empty()) continue;
        auto vals = split_csv_line(line);
        if(vals.size() < cols.size()) die("第" + to_string(line_no) + "列欄位數不足");

        // find midterm/final index
        int i_mid=-1,i_fin=-1;
        for(int i=0;i<(int)cols.size();i++){
            if(cols[i]=="midterm") i_mid=i;
            if(cols[i]=="final") i_fin=i;
        }
        auto to_int = [&](const string& s, const string& field){
            try { return stoi(s); }
            catch(...) { die("第" + to_string(line_no) + "列：" + field + " 不是數字（" + s + "）"); }
            return 0;
        };

        (void)to_int(vals[i_mid], "midterm");
        (void)to_int(vals[i_fin], "final");
    }

    cout << "OK\n";
    return 0;
}
