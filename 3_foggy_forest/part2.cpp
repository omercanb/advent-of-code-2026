/*
 * pick a top left corner
 * for all sizes the points to check are fixed
 * size 1 mean edges are 2 long
 * part 2
 * definition of a rotated square
 * from the topmost point to the next right point is some horizantal offset plus some vertical
 * offset down this vertical offset must be shared by the other lines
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
            if (!grid[row][col])
                continue;
            for (int size = 1; size < rows; size++) {
                for (int offset = 0; offset < rows - 1; offset++) {
                    if (!inRange(row + offset, col + size) || !grid[row + offset][col + size])
                        continue;
                    if (!inRange(row + size + offset, col + size - offset) ||
                        !grid[row + size + offset][col + size - offset])
                        continue;
                    if (!inRange(row + size, col - offset) || !grid[row + size][col - offset])
                        continue;
                    count++;
                }
            }
        }
    }
    println("{}", count);
    println("{}", rows);
}
