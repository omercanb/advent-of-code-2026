/*
 * longest line is 8 long
 * 4000 line long input
 * The backtracking solution
 * o??v???y
 * Try length 1 to k
 * Try all possible letter arrangements (product of {roygbv}) (6^k)
 * 6 + 6^2 + ... = O(6^k) ~ 2*10^6
 * times 4000 is 8*10^9 which is in a doable range but we probably have to do some minor
 * optimizations on the search doing pruning where we can
 */

/*
 * better method of searching for possible patterns to match
 * say length is 2, we can fill iteratively
 * o??v???y
 * pattern becomes o? first
 * then ov, then we clash with ?y
 * if the length is 3
 * pattern becomes o?? first
 * then clashes with v??
 * if the length is 5
 * the pattern is o??v?
 * then ??y gets us o??yv?
 *
 * time complexity:
 * looping over lengths n
 * testing each legnth n
 * O(n^2 per word)
 */
#include <cassert>
#include <fstream>
#include <print>
#include <string>
#include <vector>

using namespace std;

bool is_pattern_length_matching(int patternLength, const string& line) {
    // key idea is there can only be the same chars or question marks every modulo
    // as in, if the pattern lenght is 3, for every index thats equal to 0, 1, or 2, mod 3
    // they can only be identical chars or question marks
    vector<char> pattern(patternLength, '?');
    for (int i = 0; i < line.size(); i++) {
        int j = i % pattern.size();
        char c = line[i];
        char p = pattern[j];
        if (c == '?') { // anything can match ?
            continue;
        } else if (p == '?') { // c is a char and p can be made to match it
            pattern[j] = c;
        } else if (p == c) { // c and p both set but equal
            continue;
        } else { // c and p both set and not equal
            return false;
        }
    }
    return true;
}

int main() {
    fstream file("test2.txt");
    assert(file.is_open());
    int total = 0;
    string line;
    while (getline(file, line)) {
        bool breakTaken = false;
        for (int patternLength = 1; patternLength <= line.size(); patternLength++) {
            if (is_pattern_length_matching(patternLength, line)) {
                total += patternLength;
                println("{}", patternLength);
                breakTaken = true;
                break;
            }
        }
        assert(breakTaken);
    }
    println("{}", total);
}
