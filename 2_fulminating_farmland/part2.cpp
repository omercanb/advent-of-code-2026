/*
 * main idea
 * roygbv in a loop
 * start at r the program tells you the next color to travel to
 * compute travel distance
 * (r, r) -> 6
 * (r, o) -> 1
 * (o, r) -> 5 (6 - 1)
 * part 2
 * reorder the program to travel the max distance
 * always best to travel to your same letter
 * if thats not available then the letter one before
 * since starting letter is r, the best option is to sort it rvbgyo
 * you should consume all possible r's then v's ... then o's
 * one option is to sort nlogn
 * we can also do it in one iteration
 * to do it in one iteration
 * count rs do +6 per r
 * the next available letter from rvbgyo is picked
 */
#include <algorithm>
#include <cassert>
#include <fstream>
#include <print>
#include <ranges>
#include <string>
#include <unordered_map>

using namespace std;
int main() {
    string colors = "roygbv";
    fstream file("input.txt");
    string program;
    getline(file, program);
    unordered_map<char, int> counter;
    for (char c : program) {
        counter[c]++;
    }
    int distance = 0;
    int prevIndex = 0;
    for (int i = 0; i < colors.size(); i++) {
        int curIndex = i == 0 ? 0 : colors.size() - i;
        char cur = colors.at(curIndex);
        if (counter[cur] == 0)
            continue;
        if (curIndex <= prevIndex) {
            distance += colors.size() - (prevIndex - curIndex);
        } else {
            distance += (curIndex - prevIndex);
        }
        distance += 6 * (counter[cur] - 1);
        prevIndex = curIndex;
    }
    println("{}", distance);
}
