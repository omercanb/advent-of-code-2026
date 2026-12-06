#include <algorithm>
#include <fstream>
#include <print>
#include <string>
#include <vector>
using namespace std;
int main() {
    ifstream file("input.txt");
    vector<int> ids;
    string line;
    while (getline(file, line)) {
        ids.push_back(stoi(line));
    }
    vector<int> counts(ranges::max(ids) + 1, 0);
    for (int num : ids)
        counts[num]++;

    println("{}", counts);
    int product = 1;
    for (int c = 0; c < 3; c++) {
        int m = 0;
        for (int i = 0; i < counts.size(); i++) {
            if (counts[i] > 0) {
                m = i;
                break;
            }
        }
        for (int i = m; i < counts.size(); i++) {
            if (counts[i] > 0 && counts[i] < counts[m])
                m = i;
        }
        product *= m;
        counts[m] = 0;
    }
    println("{}", product);
}
