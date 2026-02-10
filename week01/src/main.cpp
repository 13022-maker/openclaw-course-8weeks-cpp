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

static string read_file(const string& path) {
    ifstream in(path);
    if (!in) throw runtime_error("cannot open: " + path);
    stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

static void write_file(const string& path, const string& text) {
    ofstream out(path);
    if (!out) throw runtime_error("cannot write: " + path);
    out << text;
}

static vector<string> extract_list_after_key(const vector<string>& lines, const string& key) {
    vector<string> out;
    bool on = false;
    for (auto& l : lines) {
        string s = l;
        // section starts
        if (s.find(key) != string::npos) { on = true; continue; }
        // stop if new section header
        if (on && (s.find("今天做了什麼") != string::npos || s.find("遇到問題") != string::npos || s.find("明天要做") != string::npos || s.find("三句話總結") != string::npos)) {
            on = false;
        }
        if (!on) continue;
        // bullets
        auto pos = s.find('-');
        if (pos != string::npos) {
            string item = s.substr(pos+1);
            // trim
            item.erase(item.begin(), find_if(item.begin(), item.end(), [](unsigned char c){return !isspace(c);}));
            item.erase(find_if(item.rbegin(), item.rend(), [](unsigned char c){return !isspace(c);}).base(), item.end());
            if (!item.empty()) out.push_back(item);
        }
    }
    return out;
}

int main(int argc, char** argv) {
    string in_path, out_path, date;

    // Basic CLI parsing
    for (int i = 1; i < argc; i++) {
        string a = argv[i];
        if (a == "--in" && i+1 < argc) in_path = argv[++i];
        else if (a == "--out" && i+1 < argc) out_path = argv[++i];
        else if (a == "--date" && i+1 < argc) date = argv[++i];
    }
    if (in_path.empty() || out_path.empty()) {
        cerr << "Usage: app --in <path> --out <path> [--date YYYY-MM-DD]\n";
        return 1;
    }

    string raw;
    try {
        raw = read_file(in_path);
    } catch (exception& e) {
        cerr << "[ERROR] " << e.what() << "\n";
        return 1;
    }

    vector<string> lines;
    {
        stringstream ss(raw);
        string line;
        while (getline(ss, line)) lines.push_back(line);
    }

    auto done = extract_list_after_key(lines, "今天做了什麼");
    auto blockers = extract_list_after_key(lines, "遇到問題");
    auto tomorrow = extract_list_after_key(lines, "明天要做");

    // TL;DR: naive: use three summary lines if present
    vector<string> tldr;
    bool on = false;
    for (auto& l : lines) {
        if (l.find("三句話總結") != string::npos) { on = true; continue; }
        if (!on) continue;
        if (l.empty()) continue;
        // stop if another header starts
        if (l.find("今天做了什麼") != string::npos || l.find("遇到問題") != string::npos || l.find("明天要做") != string::npos) break;
        // strip leading numbering
        string s = l;
        // remove leading digits and punctuation
        while (!s.empty() && (isdigit((unsigned char)s[0]) || s[0]==')' || s[0]=='.' || isspace((unsigned char)s[0]))) s.erase(s.begin());
        if (!s.empty()) tldr.push_back(s);
        if ((int)tldr.size() >= 3) break;
    }

    auto bullets = [](const vector<string>& xs){
        if (xs.empty()) return string("- （無）\n");
        string out;
        for (auto& x : xs) out += "- " + x + "\n";
        return out;
    };

    string title = "# 今日學習日報";
    if (!date.empty()) title += "（" + date + "）";

    string md;
    md += title + "\n\n";
    md += "## TL;DR（3 行）\n";
    if (tldr.empty()) md += "- （無）\n\n";
    else {
        for (auto& s : tldr) md += "- " + s + "\n";
        md += "\n";
    }
    md += "## 今日完成\n" + bullets(done) + "\n";
    md += "## 今日卡點\n" + bullets(blockers) + "\n";
    md += "## 明日計畫\n" + bullets(tomorrow);

    try {
        write_file(out_path, md);
    } catch (exception& e) {
        cerr << "[ERROR] " << e.what() << "\n";
        return 1;
    }

    cout << "Wrote: " << out_path << "\n";
    return 0;
}
