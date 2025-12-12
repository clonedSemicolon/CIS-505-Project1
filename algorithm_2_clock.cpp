#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <chrono>
using namespace std;
using namespace std::chrono;

/*
 * Manacher
 * -------
 * This class encapsulates the data structures and operations needed to:
 *  1) Transform the input string s into a sentinel-based form:
 *         ms = "@#s0#s1#...#s_{n-1}#$"
 *  2) Run Manacher's algorithm on ms to compute an array p[],
 *     where p[i] is the palindrome "radius" centered at ms[i].
 *  3) Provide O(1) queries about palindromes in the original string:
 *         - getLongest(cen, odd)
 *         - check(l, r)
 */
class Manacher {
public:

    // Radius array: p[i] = radius of the longest palindrome centered at i
    // in the TRANSFORMED string ms.
    vector<int> p;

    // Transformed string with sentinels and separators:
    //   ms = "@#s0#s1#...#s_{n-1}#$"
    string ms;

    /*
     * Constructor: Manacher(string &s)
     * --------------------------------
     * Responsibility:
     *   - Build the transformed string ms with sentinels and separators.
     *   - Trigger preprocessing by calling runManacher().
     *
     * Transformation pattern:
     *   Original:  s = s0 s1 ... s_{n-1}
     *   Transformed:
     *     ms = '@' '#' s0 '#' s1 '#' ... s_{n-1} '#' '$'
     */
    Manacher(string &s) {
        // 1. Start with left sentinel '@'
        ms = "@";

        // 2. For each character c in the original string:
        //    append '#' then c to ms
        for (char c : s) {
            ms += "#";
            ms += c;
        }

        // 3. After the loop, append final separator '#' and right sentinel '$'
        ms += "#$";

        // 4. Run Manacher's algorithm over ms to fill p[]
        runManacher();
    }

    /*
     * runManacher()
     * -------------
     * Responsibility:
     *   - Perform the linear-time Manacher scan on the transformed string ms.
     *   - Fill the radius array p[i] for all i.
     *   - Maintain the current palindrome window [l, r] and use mirror symmetry
     *     to avoid redundant comparisons.
     *
     * Invariant:
     *   - At any time, [l, r] is the rightmost palindrome known so far in ms.
     */
    void runManacher() {
        int n = static_cast<int>(ms.size());

        // 1. Ensure p has length n and is initialized to 0.
        p.assign(n, 0);

        // 2. l and r mark the current palindrome window in ms.
        int l = 0;
        int r = 0;

        // 3. Iterate i from 1 to n-2 (skipping sentinels at ends).
        for (int i = 1; i < n - 1; ++i) {
            // 4. Compute the mirror index of i with respect to the current center (l + r) / 2.
            int mirror = l + r - i;

            // 5. If i lies within [l, r], initialize p[i] using its mirror.
            //    Otherwise, p[i] stays 0 and we expand from scratch.
            if (i < r) {
                p[i] = min(r - i, p[mirror]);
            }

            // 6. Expand palindrome centered at i as long as the characters
            //    one step beyond the current radius match.
            while (ms[i + 1 + p[i]] == ms[i - 1 - p[i]]) {
                ++p[i];
            }

            // 7. If the palindrome at i extends beyond r, update [l, r].
            if (i + p[i] > r) {
                l = i - p[i];
                r = i + p[i];
            }
        }
    }

    /*
     * getLongest(int cen, int odd)
     * ----------------------------
     * Responsibility:
     *   - Return the length (in the ORIGINAL string) of the longest palindrome
     *     centered at index `cen` in the original string.
     *   - Parameter `odd` selects center type:
     *       odd = 1 → odd-length palindrome centered at s[cen]
     *       odd = 0 → even-length palindrome centered between s[cen] and s[cen+1]
     *
     * Mapping between original index and transformed index:
     *   - For ms = "@#s0#s1#...#s_{n-1}#$",
     *     the index of the center in ms is:
     *
     *         pos = 2 * cen + 2 + (1 - odd)
     *
     *   - For this specific transform and Manacher implementation,
     *     p[pos] numerically equals the palindrome length in the ORIGINAL string
     *     for that (cen, odd) center.
     *
     * Complexity: O(1)
     */
    int getLongest(int cen, int odd) {
        // Map original index cen + odd/even flag to transformed index pos.
        int pos = 2 * cen + 2 + (1 - odd);

        // Safety check in case of out-of-range queries (defensive).
        if (pos < 0 || pos >= static_cast<int>(p.size())) {
            return 0;
        }

        // Directly return the precomputed palindrome length.
        return p[pos];
    }

    /*
     * check(int l, int r)
     * -------------------
     * Responsibility:
     *   - Test in O(1) time whether the substring s[l..r] is a palindrome.
     *   - Uses the precomputed radii via getLongest().
     *
     * Idea:
     *   - Let len = r - l + 1 be the substring length.
     *   - The center index in the original string is:
     *         cen = (l + r) / 2
     *   - If len is odd, we query the odd-length center (odd = 1).
     *     If len is even, we query the even-length center (odd = 0).
     *   - The substring s[l..r] is a palindrome iff:
     *         len <= getLongest(cen, len % 2)
     */
    bool check(int l, int r) {
        if (l > r) return false;          // invalid interval
        int len = r - l + 1;              // length of substring
        int cen = (l + r) / 2;            // center in original string
        int odd = len % 2;                // 1 for odd-length, 0 for even-length

        // Compare requested length with maximum palindrome length at that center.
        return len <= getLongest(cen, odd);
    }
};

string longestPalindrome(string s) {
        int n = static_cast<int>(s.size());

        // 1. Trivial case: empty or single-character string is its own longest palindrome.
        if (n <= 1) {
            return s;
        }

        // 2. Create Manacher object; this runs the preprocessing and fills p[]
        Manacher mob(s);

        // 3. Track the best palindrome found so far:
        int maxLen = 1;      // at least one character is a palindrome
        int bestStart = 0;   // starting index of the longest palindrome in s

        // 4. Loop over each index i and check both odd and even centers
        for (int i = 0; i < n; ++i) {
            // 4.a) Odd-length palindrome centered at i
            int oddLen = mob.getLongest(i, 1);
            if (oddLen > maxLen) {
                maxLen = oddLen;
                // For an odd-length palindrome of length maxLen centered at i,
                // the left boundary is i - maxLen / 2.
                bestStart = i - maxLen / 2;
            }

            // 4.b) Even-length palindrome centered between i and i+1
            int evenLen = mob.getLongest(i, 0);
            if (evenLen > maxLen) {
                maxLen = evenLen;
                // For an even-length palindrome of length maxLen centered
                // between i and i+1, the left boundary is:
                //   i - maxLen / 2 + 1
                bestStart = i - maxLen / 2 + 1;
            }
        }

        // 5. Extract the longest palindromic substring
        return s.substr(bestStart, maxLen);
    }



//simple main() for local testing

// Function: main (driver function using file-based I/O)
// Function: main (driver function using file-based I/O, multiple test cases)
int main() {

    // Open input file containing multiple strings (one per line).
    ifstream fin("input.txt");
    if (!fin.is_open()) {
        cerr << "Error: could not open input.txt" << endl;
        return 1;
    }

    // Open output file to write all results.
    ofstream fout("output_2_clock.txt");
    if (!fout.is_open()) {
        cerr << "Error: could not open output.txt" << endl;
        return 1;
    }

    string s;
    int caseNum = 1;

    // Read each line as a separate test case until EOF.
    while (std::getline(fin, s)) {

        // Optional: skip completely empty lines if you want
        // if (s.empty()) continue;

        fout << "Case " << caseNum << ":\n";
        fout << "Input: " << s << "\n";

        int length = static_cast<int>(s.size());

        // If the string length is 1, output it directly.
        if (length == 1) {
            fout << "Longest palindromic substring: " << s << "\n\n";
            ++caseNum;
            continue;
        }

        // Compute the longest palindromic substring for this line.
        auto start = high_resolution_clock::now();
        string longestPal = longestPalindrome(s);
        auto stop = high_resolution_clock::now();
        auto duration = duration_cast<nanoseconds>(stop - start);
        fout << "Time taken: " << duration.count() << " nanoseconds\n";
        cout << "Longest palindromic substring: " << longestPal.size() << " " << longestPal << " " << duration.count() << " nanoseconds\n";
        // Write the result for this test case.
        fout << "Longest palindromic substring: " << longestPal.size() << " " << longestPal << " " << duration.count() << " nanoseconds\n\n";

        ++caseNum;
    }

    return 0;
}

