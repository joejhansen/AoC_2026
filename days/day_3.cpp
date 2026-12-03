#include <iostream>
#include <string>
#include <vector>
#include "day_3.h"
#include "utils/utils.h"

static const char TREE = '#';
static const char EMPTY = '.';

enum ORIENTATION {
    VERTICAL,
    HORIZONTAL
};
enum DIRECTION {
    UP,
    RIGHT,
    DOWN,
    LEFT
};

struct Position {
    int row;
    int col;
};
struct Delta {
    int right;
    int down;
};

std::vector<int> trees_to_delta(Position pos, Delta d, ORIENTATION o, std::vector<std::string>& field) {
    std::vector<int> res{};
    Position p = pos;
    p.col += d.right;
    p.row += d.down;
    while (p.row < (int)field.size() && p.col < (int)field.at(p.row).length()) {
        if (field.at(p.row).at(p.col) == TREE) {
            res.push_back(o == ORIENTATION::HORIZONTAL ? p.col : p.row);
        }
        p.col += d.right;
        p.row += d.down;
    }
    return res;
}
int count_squares_from(Position pos, std::vector<std::string>& field) {
    int res = 0;
    Delta dRight{ 1, 0 };
    std::vector<int> treesToRight = trees_to_delta(pos, dRight, ORIENTATION::HORIZONTAL, field);
    Delta dDown{ 0, 1 };
    std::vector<int> treesBel = trees_to_delta(pos, dDown, ORIENTATION::VERTICAL, field);
    for (int row : treesBel) {
        for (int col : treesToRight) {
            if (col - pos.col == row - pos.row && field.at(row).at(col) == TREE) res++;
        }
    }
    return res;
}
int count_squares_from_v2(Position pos, std::vector<std::string>& field) {
    int res = 0;
    for (int row = pos.row; row < (int)field.size(); row++) {
        for (int col = pos.col + 1; col < (int)field.at(row).length();col++) {
            if (field.at(row).at(col) == TREE) {
                int rowDelta = row - pos.row;
                int colDelta = col - pos.col;
                Position brPos{ row + colDelta, col - rowDelta };
                Position blPos{ pos.row + colDelta, pos.col - rowDelta };
                if (brPos.row >= (int)field.size() || blPos.row >= (int)field.size() || brPos.col >= (int)field.at(brPos.row).length() || blPos.col < 0) continue;
                if (field.at(brPos.row).at(brPos.col) == TREE && field.at(blPos.row).at(blPos.col) == TREE) res++;
            }
        }
    }
    return res;
}
int part_1(std::string fileName) {
    std::vector<std::string> input = UTILS::get_input(fileName);
    int res = 0;
    for (int row = 0; row < (int)input.size(); row++) {
        for (int col = 0; col < (int)input.at(row).length();col++) {
            if (input.at(row).at(col) == TREE) {
                Position p{ row, col };
                res += count_squares_from(p, input);
            }
        }
    }
    return res;
}
int part_2(std::string fileName) {
    std::vector<std::string> input = UTILS::get_input(fileName);
    int res = 0;
    for (int row = 0; row < (int)input.size(); row++) {
        for (int col = 0; col < (int)input.at(row).length();col++) {
            if (input.at(row).at(col) == TREE) {
                Position p{ row, col };
                res += count_squares_from_v2(p, input);
            }
        }
    }
    return res;
}

void solve() {
    // std::cout << part_2("inputs/day_3_ex_1.txt") << std::endl;
    // std::cout << part_2("inputs/day_3_ex_2.txt") << std::endl;
    // std::cout << part_2("inputs/day_3_ex_3.txt") << std::endl;
    // std::cout << part_2("inputs/day_3_ex_4.txt") << std::endl;
    // std::cout << part_2("inputs/day_3_ex_5.txt") << std::endl;
    // std::cout << part_2("inputs/day_3_ex_6.txt") << std::endl;
    // std::cout << part_2("inputs/day_3_ex_7.txt") << std::endl;
    // std::cout << part_2("inputs/day_3_ex_8.txt") << std::endl;
    // std::cout << part_2("inputs/day_3_ex_9.txt") << std::endl;
    // std::cout << part_2("inputs/day_3_ex_10.txt") << std::endl;
    // std::cout << part_2("inputs/day_3_ex_11.txt") << std::endl;
    // std::cout << part_2("inputs/day_3_ex_12.txt") << std::endl;
    // std::cout << part_2("inputs/day_3_ex_13.txt") << std::endl;
    // std::cout << part_2("inputs/day_3_ex_14.txt") << std::endl;
    // std::cout << part_2("inputs/day_3_ex_15.txt") << std::endl;
    // std::cout << part_2("inputs/day_3_ex_16.txt") << std::endl;
    // std::cout << part_2("inputs/day_3_ex_17.txt") << std::endl;
    std::cout << part_2("inputs/day_3.txt") << std::endl;
}