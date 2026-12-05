#include "day_2.h"
#include <string>
#include "utils/utils.h"
#include <iostream>
#include <algorithm>

std::string waypoints = "roygbv";

int total_distance(std::string instr) {
    int i = 0;
    for (char c : instr) {
        while (true) {
            i++;
            int wI = (i % 6);
            if (waypoints.at(wI) == c) break;
        }
    }
    return i;
}

void part_1(std::string instr) {
    std::cout << total_distance(instr) << std::endl;
}

int index_Of(std::string str, char c) {
    for (int i = 0; i < (int)str.length();i++) {
        if (str.at(i) == c) return i;
    }
    return -1;
}

bool compL(const char& a, const char& b) {
    return static_cast<int>(index_Of(waypoints, a)) < static_cast<int>(index_Of(waypoints, b));
}

bool compG(const char& a, const char& b) {
    return static_cast<int>(index_Of(waypoints, a)) > static_cast<int>(index_Of(waypoints, b));
}

void part_2(std::string instr) {
    std::sort(instr.begin(), instr.end(), compL);
    int i = 0;
    while (instr.at(i) == 'r') {
        i++;
    }
    std::sort(instr.begin() + i, instr.end(), compG);
    std::cout << total_distance(instr) << std::endl;
    return;

}

void solve() {
    part_2(UTILS::get_input("inputs/day_2.txt")[0]);
}