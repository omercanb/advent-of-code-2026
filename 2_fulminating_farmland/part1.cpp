/*
 * main idea
 * roygbv in a loop
 * start at r the program tells you the next color to travel to
 * compute travel distance
 * (r, r) -> 6
 * (r, o) -> 1
 * (o, r) -> 5 (6 - 1)
 */
#include <cassert>
#include <fstream>
#include <print>
#include <string>
using namespace std;
int main() {
    string colors = "roygbv";
    fstream file("input.txt");
    string program;
    getline(file, program);
    int distance = 0;
    char cur = 'r';
    for (char next : program) {
        int i = colors.find(cur);
        int j = colors.find(next);
        assert(i != -1);
        assert(i != -1);
        if (i >= j) {
            distance += colors.size() - (i - j);
        } else {
            distance += (j - i);
        }
        cur = next;
    }
    println("{}", distance);
}
