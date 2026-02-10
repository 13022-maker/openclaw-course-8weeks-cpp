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

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    bool json = false;
    if (argc >= 2 && string(argv[1]) == "--json") json = true;

    string line;
    long long lines = 0, words = 0, bytes = 0;

    while (getline(cin, line)) {
        lines++;
        bytes += (long long)line.size() + 1;
        bool in_word = false;
        for (unsigned char ch : line) {
            if (isspace(ch)) in_word = false;
            else if (!in_word) { in_word = true; words++; }
        }
    }

    if (!json) {
        cout << "lines=" << lines << "\n";
        cout << "words=" << words << "\n";
        cout << "bytes=" << bytes << "\n";
        return 0;
    }

    cout << "{\n";
    cout << "  \"lines\": " << lines << ",\n";
    cout << "  \"words\": " << words << ",\n";
    cout << "  \"bytes\": " << bytes << "\n";
    cout << "}\n";
    return 0;
}
