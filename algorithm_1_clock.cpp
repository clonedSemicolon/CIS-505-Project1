#include <iostream>
#include <string>
#include <fstream>
#include <chrono>
using namespace std;
using namespace std::chrono;

// Function: validateInput(string s)
// 1. Returns a Boolean value (bool in C++)
// 2. Takes one parameter: string s (input expression)
bool validateInput(string s) {
    // 3.a) If the string is empty, return false.
    if (s.empty()) {
        return false;
    }

    // 3.b) If the string size is less than 1, return false.
    // (This is redundant with empty(), but included exactly as specified.)
    if (s.size() < 1) {
        return false;
    }

    // 3.c) If no invalid cases are found, return true.
    return true;
}

// Function: getLongestPal
// 1. Function of type string named getLongestPal with one parameter: string s
string getLongestPal(string s) {
    // 2.a) Create integer n to store the length of the string: n = s.size()
    int n = static_cast<int>(s.size());

    // 2.b) Create start and maxLen
    int start = 0;   // starting index of longest palindrome found so far
    int maxLen = 1;  // length of longest palindrome (at least one character)

    // 3. Loop over all indices i from 0 to n-1
    for (int i = 0; i < n; i++) {
        // 3.b) Inner loop to handle both palindrome types
        // j = 0 → odd length, j = 1 → even length
        for (int j = 0; j <= 1; j++) {
            int low  = i;
            int high = i + j; // center initialization

            // 3.c) While we can expand and characters match
            while (low >= 0 && high < n && s[low] == s[high]) {
                int currLen = high - low + 1; // current palindrome length

                // If this palindrome is longer than the best so far, update
                if (currLen > maxLen) {
                    start  = low;
                    maxLen = currLen;
                }

                // Expand outward
                low--;
                high++;
            }
        }
    }

    // 4. Prepare and return the result
    // Return the substring starting at 'start' with length 'maxLen'
    return s.substr(start, maxLen);
}

// Function: main (driver function using slongestPalindrome, multiple test cases)
int main() {

    // Open input file containing multiple strings (one per line).
    ifstream fin("input.txt");
    if (!fin.is_open()) {
        cerr << "Error: could not open input.txt" << endl;
        return 1;
    }

    // Open output file to write all results.
    ofstream fout("output_1_clock.txt");
    if (!fout.is_open()) {
        cerr << "Error: could not open output.txt" << endl;
        return 1;
    }

    string s;
    int caseNum = 1;

    // Process each line as an independent test case.
    while (std::getline(fin, s)) {

        fout << "Case " << caseNum << ":\n";
        fout << "Input: " << s << "\n";

        // Compute the longest palindromic substring using slongestPalindrome().
        auto start = high_resolution_clock::now();
        string result = getLongestPal(s);
        auto stop = high_resolution_clock::now();
        auto duration = duration_cast<nanoseconds>(stop - start);
        fout << "Time taken: " << duration.count() << " nanoseconds\n";
        cout << "Longest palindromic substring: " << result.size() << " " << result << " " << duration.count() << " nanoseconds\n";
        // Write the result for this test case.
        fout << "Longest palindromic substring: " << result.size() << " " << result << " " << duration.count() << " nanoseconds\n\n";

        ++caseNum;
    }

    return 0;
}

