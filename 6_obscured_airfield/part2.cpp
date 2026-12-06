#include <array>
#include <cassert>
#include <cmath>
#include <fstream>
#include <print>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

struct Graph {
    unordered_map<int, unordered_set<int>> edges;
};

Graph constructGraph() {
    Graph g;
    fstream file("input.txt");
    assert(file.is_open());
    string line;
    while (getline(file, line)) {
        // format aa-bb,cc,d
        int dash = line.find('-');
        int from = stoi(line.substr(0, dash));
        // the cursor we use to parse the string
        int cur = dash + 1;
        while (true) {
            int next = line.find(',', cur);
            int to;
            if (next == -1) {
                to = stoi(line.substr(cur));
            } else {
                to = stoi(line.substr(cur, next - cur));
            }
            g.edges[from].insert(to);
            g.edges[to].insert(from);
            cur = next + 1;
            if (next == -1)
                break;
        }
    }
    return g;
}

// solution method
// place a corner then place the edges that match it until you come to a corner
// can we do a more generic information theoretic approach
// given an index, find a piece that fits there and place it
// if we iterate in the regular 2d order then this should construct the grid

int main() {
    Graph g = constructGraph();
    int n = int(sqrt(g.edges.size()));
    vector<vector<int>> grid(n, vector<int>(n, -1));
    int corner = -1;
    for (const auto node : g.edges) {
        if (node.second.size() == 2) {
            corner = node.first;
            break;
        }
    }
    assert(corner != -1);

    auto inRange = [&](int row, int col) { return 0 <= row && row < n && 0 <= col && col < n; };
    // return the intersection of the neighbor's adjaceny lists
    auto intersectionOfAdj = [&](int row, int col) {
        vector<unordered_set<int>> neighbors;
        array<pair<int, int>, 4> offsets{{{-1, 0}, {0, -1}, {1, 0}, {0, 1}}};
        for (auto [dr, dc] : offsets) {
            if (inRange(row + dr, col + dc) && grid[row + dr][col + dc] != -1) {
                neighbors.push_back(g.edges[grid[row + dr][col + dc]]);
            }
        }
        if (neighbors.empty()) {
            assert(false);
        }
        // do a set intersection over neighbors
        unordered_set<int> result;
        unordered_set<int> base = neighbors[0];
        for (auto x : base) {
            bool allContains = true;
            for (int i = 1; i < neighbors.size(); i++) {
                if (!neighbors[i].contains(x)) {
                    allContains = false;
                    break;
                }
            }
            if (allContains) {
                result.insert(x);
            }
        }
        return result;
    };

    grid[0][0] = corner;
    unordered_set<int> used;
    used.insert(corner);
    for (int row = 0; row < n; row++) {
        for (int col = 0; col < n; col++) {
            if (row == 0 && col == 0)
                continue;
            auto intersection = intersectionOfAdj(row, col);
            println("{}", intersection);
            for (const auto& [node, neighbors] : g.edges) {
                // if were on an edge or corner we should make sure the size of neighbor matches
                // this
                int size = 4;
                if ((row == 0 && col == 0) || (row == 0 && col == n - 1) ||
                    (row == n - 1 && col == 0) || (row == n - 1 && col == n - 1)) {
                    size = 2;
                } else if (row == 0 || row == n - 1 || col == 0 || col == n - 1) {
                    size = 3;
                }
                if (neighbors.size() != size)
                    continue;
                if (intersection.contains(node) && !used.contains(node)) {
                    grid[row][col] = node;
                    used.insert(node);
                    break;
                }
            }
            assert(grid[row][col] != -1);
        }
    }

    // now do rotations until
    // The light with ID 1 goes at coordinates 47,30.
    // The light with ID 2 goes at coordinates 29,59.
    // The light with ID 3 goes at coordinates 56,35.
    // the main idea
    // we need to find a rotation where col id2 < col id1 < col id3
    // and row id2 < row id3 < row id1
    auto getRowCol = [&](int x) {
        for (int row = 0; row < n; row++) {
            for (int col = 0; col < n; col++) {
                if (grid[row][col] == x) {
                    return pair{row, col};
                }
            }
        }
        assert(false);
    };

    bool found = false;
    for (int _ = 0; _ < 4; _++) {
        for (int flip = 0; flip < 4; flip++) {
            auto id1 = getRowCol(1);
            auto id2 = getRowCol(2);
            auto id3 = getRowCol(3);
            println("{} {} {}", id1, id2, id3);
            if (id2.second < id1.second && id1.second < id3.second && id2.first < id3.first &&
                id3.first < id1.first) {
                println("Found");
                println("{}", _);
                found = true;
                break;
            }
            if (flip % 2 == 0) {
                reverse(grid.begin(), grid.end());
            }
            if (flip % 2 == 1) {
                for (auto& row : grid) {
                    reverse(row.begin(), row.end());
                }
            }
        }
        if (found)
            break;
        // rotate 90 degrees clockwise (flip rows then transpose)
        reverse(grid.begin(), grid.end());
        for (int row = 0; row < n; row++) {
            for (int col = 0; col < row; col++) {
                swap(grid[row][col], grid[col][row]);
            }
        }
    }
    auto id1 = getRowCol(1);
    auto target = getRowCol(2026);
    auto id1Coord = pair{id1.second, n - id1.first};
    auto targetCoord = pair{target.second, n - target.first};
    auto dx = 47 - id1Coord.first;
    auto dy = 30 - id1Coord.second;
    println("({}, {})", id1.second, n - id1.first);
    println("({}, {})", target.second, n - target.first);
    println("({}, {})", targetCoord.first + dx, targetCoord.second + dy);

    // for (auto line : grid) {
    //     println("{}", line);
    // }
    // println("{}", grid[n / 2][n / 2]);
}
