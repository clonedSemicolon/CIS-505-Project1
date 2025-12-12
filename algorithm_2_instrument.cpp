#include <iostream>
#include <vector>
#include <string>
#include <fstream>
using namespace std;

struct NodeInfo {
    int index;          // position in transformed string
    char symbol;        // character at ms[index]
    bool mirrorUsed;    // whether i < r when processed
    int mirrorIndex;    // mirror position (l + r - i) or -1
    int initRadius;     // radius after mirror copy (before expansions)
    int expansions;     // how many times radius was increased
    int finalRadius;    // final p[i]
    int windowL;        // left boundary of window after update
    int windowR;        // right boundary of window after update
};

struct ManacherInstrumentation {
    vector<int> p;               // radius array
    string ms;                   // transformed string
    vector<NodeInfo> nodes;      // per-position instrumentation
    long long mirrorHits = 0;    // count of i < r events
    long long totalExpansions = 0; // total increments of p[i]
    string longest;              // longest palindrome in original string
};

class InstrumentedManacher {
public:
    explicit InstrumentedManacher(const string &s) {
        buildTransformed(s);
    }

    ManacherInstrumentation run(const string &orig) {
        int n = static_cast<int>(ms.size());
        p.assign(n, 0);
        nodes.clear();
        nodes.reserve(n);
        mirrorHits = 0;
        totalExpansions = 0;

        int l = 0, r = 0;
        for (int i = 1; i < n - 1; ++i) {
            NodeInfo info{};
            info.index = i;
            info.symbol = ms[i];
            info.mirrorIndex = -1;
            info.initRadius = 0;
            info.expansions = 0;
            info.windowL = l;
            info.windowR = r;

            int mirror = l + r - i;
            if (i < r) {
                info.mirrorUsed = true;
                info.mirrorIndex = mirror;
                p[i] = min(r - i, p[mirror]);
                info.initRadius = p[i];
                ++mirrorHits;
            } else {
                info.mirrorUsed = false;
            }

            // Expand around center i.
            while (ms[i + 1 + p[i]] == ms[i - 1 - p[i]]) {
                ++p[i];
                ++info.expansions;
                ++totalExpansions;
            }

            // Update window if this palindrome extends further.
            if (i + p[i] > r) {
                l = i - p[i];
                r = i + p[i];
            }

            info.windowL = l;
            info.windowR = r;
            info.finalRadius = p[i];
            nodes.push_back(info);
        }

        ManacherInstrumentation data;
        data.p = p;
        data.ms = ms;
        data.nodes = nodes;
        data.mirrorHits = mirrorHits;
        data.totalExpansions = totalExpansions;
        data.longest = extractLongest(orig);
        return data;
    }

private:
    vector<int> p;
    string ms;
    vector<NodeInfo> nodes;
    long long mirrorHits = 0;
    long long totalExpansions = 0;

    void buildTransformed(const string &s) {
        ms.clear();
        ms.reserve(s.size() * 2 + 3);
        ms.push_back('@');
        for (char c : s) {
            ms.push_back('#');
            ms.push_back(c);
        }
        ms.push_back('#');
        ms.push_back('$');
    }

    // Extract longest palindrome using computed p-array.
    string extractLongest(const string &orig) const {
        int n = static_cast<int>(orig.size());
        if (n <= 1) return orig;

        int bestLen = 1;
        int bestStart = 0;

        for (int i = 0; i < n; ++i) {
            int oddPos = 2 * i + 2;   // center at character i
            int evenPos = 2 * i + 3;  // center between i and i+1

            if (oddPos < static_cast<int>(p.size())) {
                int len = p[oddPos];
                if (len > bestLen) {
                    bestLen = len;
                    bestStart = i - len / 2;
                }
            }

            if (evenPos < static_cast<int>(p.size())) {
                int len = p[evenPos];
                if (len > bestLen) {
                    bestLen = len;
                    bestStart = i - len / 2 + 1;
                }
            }
        }

        return orig.substr(bestStart, bestLen);
    }
};

int main() {
    ifstream fin("input.txt");
    if (!fin.is_open()) {
        cerr << "Error: could not open input.txt" << endl;
        return 1;
    }

    ofstream fout("output_2_instrument.txt");
    if (!fout.is_open()) {
        cerr << "Error: could not open output_2_instrument.txt" << endl;
        return 1;
    }

    string s;
    int caseNum = 1;

    while (getline(fin, s)) {
        fout << "Case " << caseNum << ":\n";
        fout << "Input: " << s << "\n";

        InstrumentedManacher solver(s);
        ManacherInstrumentation data = solver.run(s);

        fout << "Longest palindromic substring: " << data.longest.size() << " " << data.longest << "\n";
        fout << "Total mirror hits: " << data.mirrorHits << "\n";
        fout << "Total radius expansions: " << data.totalExpansions << "\n";

        fout << "p array: ";
        for (size_t i = 0; i < data.p.size(); ++i) {
            if (i) fout << " ";
            fout << data.p[i];
        }
        fout << "\n";

        fout << "Instrumentation matrix (idx, char, mirrorUsed, mirrorIdx, initRadius, expansions, finalRadius, windowL, windowR):\n";
        for (const auto &node : data.nodes) {
            fout << node.index << ", "
                 << node.symbol << ", "
                 << (node.mirrorUsed ? 1 : 0) << ", "
                 << node.mirrorIndex << ", "
                 << node.initRadius << ", "
                 << node.expansions << ", "
                 << node.finalRadius << ", "
                 << node.windowL << ", "
                 << node.windowR << "\n";
        }

        fout << "\n";
        ++caseNum;
    }

    return 0;
}
