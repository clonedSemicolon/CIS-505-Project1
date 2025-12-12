#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;

struct CenterInfo {
    int index;       // center index in original string
    bool isOdd;      // true if odd-length center, false if even
    int success;     // number of successful character matches
    int failure;     // number of failed comparisons (mismatch or boundary)
    int bestLen;     // longest palindrome length found at this center
    int bestStart;   // start index of that palindrome
};

struct ExpansionSummary {
    long long totalSuccess = 0; // total successful comparisons across all centers
    long long totalFailure = 0; // total failed comparisons across all centers
};

// Instrumented center expansion that records per-center stats.
pair<string, vector<CenterInfo>> getLongestPalInstrumented(const string &s, ExpansionSummary &summary) {
    int n = static_cast<int>(s.size());

    int globalStart = 0;
    int globalMaxLen = (n > 0) ? 1 : 0;

    vector<CenterInfo> centers;
    centers.reserve(n * 2);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= 1; ++j) { // j=0 odd, j=1 even
            int low = i;
            int high = i + j;

            int success = 0;
            int failure = 0;
            int localBestLen = 0;
            int localBestStart = 0;

            // Expand around center while tracking comparisons.
            while (true) {
                if (low < 0 || high >= n) {
                    // Out-of-bounds stops expansion.
                    ++failure;
                    break;
                }

                if (s[low] == s[high]) {
                    ++success;
                    int currLen = high - low + 1;
                    if (currLen > globalMaxLen) {
                        globalMaxLen = currLen;
                        globalStart = low;
                    }
                    if (currLen > localBestLen) {
                        localBestLen = currLen;
                        localBestStart = low;
                    }
                    --low;
                    ++high;
                } else {
                    ++failure;
                    break;
                }
            }

            summary.totalSuccess += success;
            summary.totalFailure += failure;

            CenterInfo info;
            info.index = i;
            info.isOdd = (j == 0);
            info.success = success;
            info.failure = failure;
            info.bestLen = localBestLen;
            info.bestStart = localBestStart;
            centers.push_back(info);
        }
    }

    string longest = (globalMaxLen > 0) ? s.substr(globalStart, globalMaxLen) : string();
    return {longest, centers};
}

int main() {
    ifstream fin("input.txt");
    if (!fin.is_open()) {
        cerr << "Error: could not open input.txt" << endl;
        return 1;
    }

    ofstream fout("output_1_instrument.txt");
    if (!fout.is_open()) {
        cerr << "Error: could not open output_1_instrument.txt" << endl;
        return 1;
    }

    string s;
    int caseNum = 1;

    while (getline(fin, s)) {
        fout << "Case " << caseNum << ":\n";
        fout << "Input: " << s << "\n";

        ExpansionSummary summary;
        auto result = getLongestPalInstrumented(s, summary);
        const string &longest = result.first;
        const auto &centers = result.second;

        fout << "Longest palindromic substring: " << longest.size() << " " << longest << "\n";
        fout << "Total comparisons - success: " << summary.totalSuccess
             << ", failure: " << summary.totalFailure << "\n";

        fout << "Center instrumentation (index, type, success, failure, bestLen, span):\n";
        for (const auto &c : centers) {
            int start = c.bestStart;
            int end = c.bestStart + c.bestLen - 1;
            
            fout << c.index << ", " << (c.isOdd ? "odd" : "even")
                 << ", " << c.success
                 << ", " << c.failure
                 << ", " << c.bestLen
                 << ", " << start << "-" << end << "\n";
        }

        fout << "\n";
        ++caseNum;
    }

    return 0;
}
