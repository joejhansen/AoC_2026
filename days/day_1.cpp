#include <algorithm>
#include <iostream>
#include <tuple>
#include <vector>
#include <unordered_map>
#include "day_1.h"
#include "../utils/utils.h"

bool comp(std::tuple<int, int> a, std::tuple<int, int> b) {
    return std::get<1>(a) < std::get<1>(b);
}
void part_1() {
    std::vector<std::string> input = UTILS::get_input("inputs/day_1.txt");
    std::unordered_map<int, int> occMap;
    std::vector<std::tuple<int, int>> finalVec;
    for (auto v : input) {
        int num = stoi(v);
        if (occMap.find(num) == occMap.end()) {
            occMap[num] = 1;
        } else {
            occMap[num] += 1;
        }
    }
    for (auto v : occMap) {
        finalVec.push_back(std::tuple(v.first, v.second));
    }
    std::sort(finalVec.begin(), finalVec.end(), comp);
    int res = std::get<0>(finalVec[0]) * std::get<0>(finalVec[1]) * std::get<0>(finalVec[2]);
    std::cout << res << std::endl;
}
void solve() {
    part_1();
}