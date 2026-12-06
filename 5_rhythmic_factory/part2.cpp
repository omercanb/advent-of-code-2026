/*
 * [A] append digit A (or turn 0 to A)
 * [*A] mult value by A
 * [/A] div value A, rounded down
 * [A->B] replace digits A with digit B
 * [oct] convert value to octal
 * [bksp] remove last digit (turning to 0 if no digits left)
 * [*9] [bksp] [1->9] [9] [0->6] [*8] [2] [/3] [oct]
 */
#include <iostream>
#include <numeric>
#include <print>
#include <string>
#include <unordered_set>
#include <variant>
#include <vector>

using namespace std;

template <class... Ts> struct overloaded : Ts... {
    using Ts::operator()...;
};
template <class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

namespace Move {
struct Append {
    int d;
};
struct Mult {
    int d;
};
struct Div {
    int d;
};
struct Replace {
    int from;
    int to;
};
struct Octal {};
struct Backspace {};
}; // namespace Move
using Moves =
    variant<Move::Append, Move::Mult, Move::Div, Move::Replace, Move::Octal, Move::Backspace>;

// holds the value to be operated upon by the moves
class Value {
public:
    Value(int v) : v(v) {};
    int v;

    void operator()(const Move::Append& m) {
        v *= 10;
        v += m.d;
    }

    void operator()(const Move::Mult& m) { v *= m.d; }

    void operator()(const Move::Div& m) { v /= m.d; }

    void operator()(const Move::Replace& m) {
        int newV = 0;
        int mult = 1;
        while (v >= 0) {
            int d = v % 10;
            v /= 10;
            if (d == m.from) {
                newV += m.to * mult;
            } else {
                newV += d * mult;
            }
            mult *= 10;
            if (v == 0)
                break;
        }
        v = newV;
    }

    void operator()(const Move::Octal& m) {
        // convert v to its octal representation then treat it as if it was decimal again
        // 123 -> 173
        int newV = 0;
        int mult = 1;
        while (v > 0) {
            int d = v % 8;
            v /= 8;
            newV += d * mult;
            mult *= 10;
        }
        v = newV;
    }

    void operator()(const Move::Backspace& m) { v /= 10; }
};
int main() {
    vector<Moves> test{Move::Append{9},     Move::Mult{9}, Move::Div{2},
                       Move::Replace{1, 9}, Move::Octal{}, Move::Backspace{}};
    vector<Moves> moves{
        Move::Mult{9}, Move::Backspace{}, Move::Replace{1, 9}, Move::Append{9}, Move::Replace{0, 6},
        Move::Mult{8}, Move::Append{2},   Move::Div{3},        Move::Octal{},
    };
    // moves = test;
    unordered_set<int> values;
    // values.insert(0);
    // while (true) {
    //     int startSize = values.size();
    //     vector<int> newValues;
    //     for (int v : values) {
    //         for (Moves move : moves) {
    //             Value value(v);
    //             visit(value, move);
    //             if (value.v < 10000) {
    //                 newValues.push_back(value.v);
    //             }
    //         }
    //     }
    //     values.insert_range(newValues);
    //     if (values.size() == startSize)
    //         break;
    // }

    // for a new move in currentMoves generate all possible values reached from there and populate
    // values
    auto brute_force = [&](this const auto self, Value v) {
        if (v.v >= 10000)
            return;
        if (values.contains(v.v))
            return;
        values.insert(v.v);
        for (int i = 0; i < moves.size(); i++) {
            Value copy(v);
            visit(copy, moves[i]);
            self(copy);
        }
    };

    brute_force(Value{0});
    int sum = accumulate(values.begin(), values.end(), 0);
    println("{}", sum);
}
