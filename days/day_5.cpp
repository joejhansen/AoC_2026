#include "day_5.h"
#include "utils/utils.h"
#include <string>
#include <iostream>
#include <vector>
#include <map>
#include <set>

enum InstructionType {
};
enum Operation {
    NUMBER,
    MULTIPLY,
    DIVIDE,
    OCTAL,
    REPLACE,
    BKSP
};

struct Instruction {
    int num;
    int replaceWith;
    Operation op;
};

static const std::string EXAMPLE = "[9] [*9] [/2] [1->9] [oct] [bksp]";
static const std::string INPUT = "[*9] [7] [0->2] [*6] [9] [oct] [bksp] [1->9] [/3]";

static const std::string OCT = "[oct]";
static const std::string BACKSPACE = "[bksp]";

int decimalToOctal(int n) {
    if (n == 0) {
        return 0;
    }

    std::string octalNum;

    while (n > 0) {
        // Store the remainder as an octal digit
        octalNum.insert(octalNum.begin(), ((n % 8) + '0'));

        // Reduce the number
        n /= 8;
    }

    // Print digits in reverse order
    return std::stoi(octalNum);
}

Instruction parse(std::string instr) {
    Instruction res;
    if (instr == OCT) {
        res.op = Operation::OCTAL;
    } else if (instr == BACKSPACE) {
        res.op = Operation::BKSP;
    } else if (instr.find('*') != std::string::npos) {
        res.op = Operation::MULTIPLY;
        res.num = instr.at(2) - '0';
    } else if (instr.find('/') != std::string::npos) {
        res.op = Operation::DIVIDE;
        res.num = instr.at(2) - '0';
    } else if (instr.find('>') != std::string::npos) {
        res.op = Operation::REPLACE;
        res.num = instr.at(1) - '0';
        res.replaceWith = instr.at(4) - '0';
    } else {
        res.op = Operation::NUMBER;
        res.num = instr.at(1) - '0';
    }
    return res;
}
int execute(std::vector<Instruction> instrs, int max_length = 4) {
    std::string res = "0";
    for (auto inst : instrs) {
        if (inst.op == Operation::NUMBER) {
            if (res == "0") {
                res = inst.num + '0';
            } else if ((int)res.length() < max_length) {
                res += inst.num + '0';
            }
        } else if (inst.op == Operation::MULTIPLY) {
            std::string maybe = std::to_string(stoi(res) * inst.num);
            if ((int)maybe.length() <= max_length) res = maybe;
        } else if (inst.op == Operation::DIVIDE) {
            std::string maybe = std::to_string(stoi(res) / inst.num);
            if ((int)maybe.length() <= max_length) res = maybe;
        } else if (inst.op == Operation::REPLACE) {
            while (res.find((inst.num + '0')) != std::string::npos) {
                res.replace(res.find((inst.num + '0')), 1, std::to_string(inst.replaceWith));
            }
        } else if (inst.op == Operation::OCTAL) {
            std::string maybe = std::to_string(decimalToOctal(stoi(res)));
            if ((int)maybe.length() <= max_length) res = maybe;
        } else if (inst.op == Operation::BKSP) {
            res = res.substr(0, res.size() - 1);
            if (res.size() == 0) res = "0";
        }
    }
    return stoi(res);
}

void generate(const std::vector<Instruction>& instrs,
    std::vector<Instruction>& current,
    size_t maxLen,
    std::map<int, bool>& seen) {
    if (!current.empty()) {
        seen[execute(current)] = true;   // record this sequence's result
    }
    if (current.size() == maxLen) return; // stop going deeper

    for (const auto& i : instrs) {
        current.push_back(i);                      // choose
        generate(instrs, current, maxLen, seen);   // explore
        current.pop_back();                        // un-choose
    }
}

int part_1(std::vector<std::string> input) {
    std::map<int, bool> numMap{};
    std::vector<Instruction> instrs{};
    for (auto str : input) {
        instrs.push_back(parse(str));
    }
    std::vector<Instruction> current{};
    generate(instrs, current, 3, numMap);
    // for (auto i : instrs) {
    //     if (i.op == Operation::NUMBER) {
    //         iters++;
    //         std::cout << i.num << std::endl;
    //         numMap.insert_or_assign(i.num, true);
    //     }
    // }
    // for (auto i : instrs) {
    //     for (auto j : instrs) {
    //         iters++;
    //         numMap.insert_or_assign(execute({ i, j }), true);
    //     }
    // }
    // for (auto i : instrs) {
    //     for (auto j : instrs) {
    //         for (auto k : instrs) {
    //             iters++;
    //             numMap.insert_or_assign(execute({ i,j,k }), true);
    //         }
    //     }
    // }
    int res = 0;
    for (auto [k, v] : numMap) {
        res += k;
    }
    return res;
}
int apply(int n, const Instruction& inst, int maxDigits = 4) {
    const int limit = 10000; // 10^maxDigits
    switch (inst.op) {
    case Operation::NUMBER:
        if (n == 0) return inst.num;
        return n * 10 < limit ? n * 10 + inst.num : n;      // ignore if full
    case Operation::MULTIPLY: {
        int r = n * inst.num;
        return r < limit ? r : n;
    }
    case Operation::DIVIDE:
        return n / inst.num;
    case Operation::OCTAL: {
        int r = decimalToOctal(n);
        return r < limit ? r : n;
    }
    case Operation::BKSP:
        return n / 10;
    case Operation::REPLACE: {
        std::string s = std::to_string(n);
        for (auto& c : s) if (c == inst.num + '0') c = inst.replaceWith + '0';
        return std::stoi(s);          // stoi also strips leading zeros
    }
    }
    return n;
}

int  part_2_v2(std::vector<std::string> input) {
    std::vector<Instruction> instrs;
    for (auto& s : input) instrs.push_back(parse(s));

    std::set<int> seen = {0};
    std::vector<int> frontier = {0};
    while (!frontier.empty()) {
        std::vector<int> next;
        for (int n : frontier)
            for (auto& inst : instrs) {
                int r = apply(n, inst);
                if (seen.insert(r).second) next.push_back(r);  // only if new
            }
        frontier = next;
    }
    int  sum = 0;
    for (int v : seen) sum += v;
    return sum;
}
int part_2(std::vector<std::string> input) {
    std::map<int, bool> numMap{};
    std::vector<Instruction> instrs{};
    for (auto str : input) {
        instrs.push_back(parse(str));
    }
    std::vector<Instruction> current{};
    generate(instrs, current, instrs.size(), numMap);

    int res = 0;
    for (auto [k, v] : numMap) {
        res += k;
    }
    return res;
}


void solve() {
    std::cout << part_2_v2(UTILS::split_string(INPUT, ' ')) << std::endl;
}