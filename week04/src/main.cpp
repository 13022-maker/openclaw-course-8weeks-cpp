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
    // Simple CSV: no quoted commas
    vector<string> out;
    string cur;
    for (char c : line) {
        if (c == ',') { out.push_back(cur); cur.clear(); }
        else cur.push_back(c);
    }
    out.push_back(cur);
    return out;
}

static vector<map<string,string>> read_csv(const string& path) {
    ifstream in(path);
    if (!in) throw runtime_error("cannot open: " + path);
    string header;
    if (!getline(in, header)) return {};
    auto cols = split_csv_line(header);

    vector<map<string,string>> rows;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        auto vals = split_csv_line(line);
        map<string,string> row;
        for (size_t i=0;i<cols.size() && i<vals.size();i++) row[cols[i]] = vals[i];
        rows.push_back(row);
    }
    return rows;
}

static void write_file(const string& path, const string& text) {
    ofstream out(path);
    if (!out) throw runtime_error("cannot write: " + path);
    out << text;
}

int main(int argc, char** argv) {
    string att_path, grd_path, out_path;
    for (int i=1;i<argc;i++) {
        string a=argv[i];
        if (a=="--attendance" && i+1<argc) att_path=argv[++i];
        else if (a=="--grades" && i+1<argc) grd_path=argv[++i];
        else if (a=="--out" && i+1<argc) out_path=argv[++i];
    }
    if (att_path.empty() || grd_path.empty() || out_path.empty()) {
        cerr << "Usage: app --attendance <csv> --grades <csv> --out <md>\n";
        return 1;
    }

    vector<map<string,string>> att, grd;
    try {
        att = read_csv(att_path);
        grd = read_csv(grd_path);
    } catch (exception& e) {
        cerr << "[ERROR] " << e.what() << "\n";
        return 1;
    }

    // attendance stats
    long long total_sessions = 0, total_present = 0;
    vector<pair<string,int>> absence;

    for (auto& row : att) {
        int present = 0;
        int sessions = 0;
        for (auto& kv : row) {
            if (kv.first.rfind("week",0)==0) {
                sessions++;
                present += stoi(kv.second);
            }
        }
        total_sessions += sessions;
        total_present += present;
        int abs = sessions - present;
        absence.push_back({row.at("name"), abs});
    }

    double avg_att = total_sessions ? (double)total_present / (double)total_sessions * 100.0 : 0.0;
    sort(absence.begin(), absence.end(), [](auto& a, auto& b){ return a.second > b.second; });

    // grades stats
    vector<double> avgs;
    vector<string> remedial;
    for (auto& row : grd) {
        int mid = stoi(row.at("midterm"));
        int fin = stoi(row.at("final"));
        double a = (mid + fin) / 2.0;
        avgs.push_back(a);
        if (a < 60.0) remedial.push_back(row.at("name"));
    }
    double avg_score = avgs.empty() ? 0.0 : accumulate(avgs.begin(), avgs.end(), 0.0) / (double)avgs.size();

    auto fmt_top3 = [&](){
        string s;
        for (int i=0;i<3 && i<(int)absence.size();i++) {
            if (i) s += "、";
            s += absence[i].first + "(" + to_string(absence[i].second) + ")";
        }
        return s;
    };

    string rem;
    for (size_t i=0;i<remedial.size();i++) {
        if (i) rem += "、";
        rem += remedial[i];
    }
    if (rem.empty()) rem = "（無）";

    ostringstream md;
    md << "# 校園週報（範例）\n\n";
    md << "## 出席\n";
    md << "- 全班平均出席率：" << fixed << setprecision(2) << avg_att << "%\n";
    md << "- 缺席最多前三名：" << fmt_top3() << "\n\n";
    md << "## 成績\n";
    md << "- 全班平均分：" << fixed << setprecision(1) << avg_score << "\n";
    md << "- 需要補救（<60）：" << rem << "\n";

    try {
        write_file(out_path, md.str());
    } catch (exception& e) {
        cerr << "[ERROR] " << e.what() << "\n";
        return 1;
    }

    cout << "Wrote: " << out_path << "\n";
    return 0;
}
