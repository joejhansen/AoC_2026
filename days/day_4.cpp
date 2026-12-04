#include "day_4.h"
#include "utils/utils.h"
#include <vector>
#include <string>
#include <iostream>
#include <numeric>

static const char WILD = '?';

int get_min_instr_length(std::string code) {
    const int code_length = code.length();
    for (int chain_length = 1; chain_length <= code_length; chain_length++) {
        bool bad_length = false;
        for (int i = 0; i < code_length; i++) {
            char this_char = code.at(i);
            for (int j = i + chain_length; j < code_length; j += chain_length) {
                char next_char = code.at(j);
                if (this_char == WILD) this_char = next_char;
                else if (this_char != next_char && next_char != WILD) {
                    bad_length = true;
                    break;
                }
            }
            if (bad_length) { break; }
        }
        if (!bad_length) return chain_length;
    }
    return -1;
}

int part_1(std::vector<std::string> codes) {
    int res = 0;
    for (std::string code : codes) {
        res += get_min_instr_length(code);
    }
    return res;
}
int part_2(std::vector<std::string> split_code) {
    std::string combined = std::accumulate(split_code.begin(), split_code.end(), std::string(""));
    return get_min_instr_length(combined);
}

void solve() {
    std::cout << part_2(UTILS::get_input("inputs/day_4.txt")) << std::endl;
}