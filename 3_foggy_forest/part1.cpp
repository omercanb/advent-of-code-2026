/*
 * pick a top left corner
 * for all sizes the points to check are fixed
 * size 1 mean edges are 2 long
 */
#include <assert.h>
#include <fstream>
#include <print>
#include <string>
#include <vector>
using namespace std;

int main() {
    // grid: true if has a tree
    vector<vector<bool>> grid;
    fstream file("input.txt");
    assert(file.is_open());
    string line;
    while (getline(file, line)) {
        grid.emplace_back();
        for (char c : line) {
            if (c == '#') {
                grid.back().push_back(true);
            } else {
                grid.back().push_back(false);
            }
        }
    }

    int rows = grid.size();
    int cols = grid[0].size();

    auto inRange = [&](int row, int col) {
        return 0 <= row && row < rows && 0 <= col && col < cols;
    };
    int count = 0;
    // row col is the upper left (index near 0) corner
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            for (int size = 1; size < rows; size++) {
                if (!grid[row][col])
                    continue;
                if (!inRange(row + size, col) || !grid[row + size][col])
                    continue;
                if (!inRange(row, col + size) || !grid[row][col + size])
                    continue;
                if (!inRange(row + size, col + size) || !grid[row + size][col + size])
                    continue;
                count++;
            }
        }
    }
    println("{}", count);
}
