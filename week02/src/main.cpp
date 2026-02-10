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

struct Question {
    string q;
    array<string,4> choices;
    int answer; // 0..3
};

static void write_file(const string& path, const string& text) {
    ofstream out(path);
    if (!out) throw runtime_error("cannot write: " + path);
    out << text;
}

int main(int argc, char** argv) {
    string out_path = "quiz.md";
    int n = 2;
    bool json = false;

    for (int i=1;i<argc;i++) {
        string a=argv[i];
        if (a=="--out" && i+1<argc) out_path=argv[++i];
        else if (a=="--n" && i+1<argc) n=stoi(argv[++i]);
        else if (a=="--json") json=true;
    }

    vector<Question> bank;
    bank.push_back({"C++ 讀檔常用哪個類別？", {"ifstream","socket","thread","mutex"}, 0});
    bank.push_back({"用來存放多筆 struct 的常見容器是？", {"vector","int","char","namespace"}, 0});
    bank.push_back({"寫檔常用哪個類別？", {"ofstream","fork","printf","malloc"}, 0});

    if (n < 1) n = 1;
    if (n > (int)bank.size()) n = (int)bank.size();

    ostringstream out;
    if (!json) {
        out << "# 小測題庫（範例）\n\n";
        for (int i=0;i<n;i++) {
            auto& q = bank[i];
            out << (i+1) << ") " << q.q << "\n";
            out << "A) " << q.choices[0] << "  B) " << q.choices[1] << "  C) " << q.choices[2] << "  D) " << q.choices[3] << "\n";
            out << "答案：" << char('A' + q.answer) << "\n\n";
        }
    } else {
        // Pro: simple JSON output
        out << "{\n  \"title\": \"小測題庫\",\n  \"questions\": [\n";
        for (int i=0;i<n;i++) {
            auto& q = bank[i];
            out << "    {\n";
            out << "      \"q\": \"" << q.q << "\",\n";
            out << "      \"choices\": [\"" << q.choices[0] << "\", \"" << q.choices[1] << "\", \"" << q.choices[2] << "\", \"" << q.choices[3] << "\"],\n";
            out << "      \"answer\": " << q.answer << "\n";
            out << "    }" << (i==n-1?"\n":" ,\n");
        }
        out << "  ]\n}\n";
    }

    try {
        write_file(out_path, out.str());
    } catch (exception& e) {
        cerr << "[ERROR] " << e.what() << "\n";
        return 1;
    }

    cout << "Wrote: " << out_path << "\n";
    return 0;
}
