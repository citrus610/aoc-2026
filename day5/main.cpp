#include <bits/stdc++.h>

using u64 = uint64_t;

u64 fun_add_a(u64 in, u64 a) {
    return in * 10 + a;
}

u64 fun_mul_a(u64 in, u64 a) {
    return in * a;
}

u64 fun_div_a(u64 in, u64 a) {
    return in / a;
}

u64 fun_a_to_b(u64 in, u64 a, u64 b) {
    u64 out = 0;
    u64 idx = 1;

    if (in == 0 && a == 0) {
        return b;
    }

    while (in > 0) {
        u64 last = in % 10 == a ? b : in % 10;
        out += last * idx;
        idx *= 10;
        in /= 10;
    }

    return out;
}

u64 fun_oct(u64 in) {
    u64 out = 0;
    u64 idx = 1;

    while (in > 0) {
        out += (in % 8) * idx;
        idx *= 10;
        in /= 8;
    }

    return out;
}

u64 fun_bksp(u64 in) {
    return in / 10;
}

u64 fancy_fun(u64 in, const std::string& ins) {
    if (ins == "bksp") {
        return fun_bksp(in);
    }

    if (ins == "oct") {
        return fun_oct(in);
    }

    if (ins.size() == 1) {
        return fun_add_a(in, std::stoull(ins));
    }

    if (ins.front() == '*') {
        return fun_mul_a(in, std::stoull(ins.substr(1)));
    }

    if (ins.front() == '/') {
        return fun_div_a(in, std::stoull(ins.substr(1)));
    }

    u64 a = std::stoull(ins.substr(0, ins.find('-')));
    u64 b = std::stoull(ins.substr(ins.find('>') + 1));

    return fun_a_to_b(in, a, b);
}

std::vector<std::string> parse() {
    std::vector<std::string> instructions;

    auto input = std::ifstream("input.txt");
    std::string line;

    while (std::getline(input, line, ' ')) {
        instructions.push_back(line.substr(1, line.size() - 2));
    }

    return instructions;
}

void combinations_1(const std::vector<std::string>& ins, std::vector<std::string>& current, std::set<u64>& nums, u64 max) {
    if (!current.empty()) {
        u64 n = 0;

        for (const auto& i : current) {
            n = fancy_fun(n, i);
        }

        nums.insert(n);
    }

    if (current.size() >= max) {
        return;
    }

    for (u64 i = 0; i < ins.size(); i++) {
        current.push_back(ins[i]);
        combinations_1(ins, current, nums, max);
        current.pop_back();
    }
}

void combinations_2(const std::vector<std::string>& ins, std::vector<std::string>& current, std::set<u64>& nums) {
    u64 n = 0;
    
    if (!current.empty()) {
        for (const auto& i : current) {
            n = fancy_fun(n, i);
        }

        if (nums.find(n) != nums.end()) {
            return;
        }

        nums.insert(n);
    }

    for (u64 i = 0; i < ins.size(); i++) {
        if (fancy_fun(n, ins[i]) >= 10000) {
            continue;
        }

        current.push_back(ins[i]);
        combinations_2(ins, current, nums);
        current.pop_back();
    }
}

void part_1(const std::vector<std::string>& ins) {
    std::vector<std::string> current;
    std::set<u64> nums;

    combinations_1(ins, current, nums, 3);

    u64 result = 0;

    for (auto& n : nums) {
        result += n;
    }

    std::cout << result << std::endl;
}

void part_2(const std::vector<std::string>& ins) {
    std::vector<std::string> current;
    std::set<u64> nums;

    combinations_2(ins, current, nums);

    u64 result = 0;

    for (auto& n : nums) {
        result += n;
    }

    std::cout << result << std::endl;
}

int main() {
    auto ins = parse();

    part_1(ins);
    part_2(ins);

    return 0;
}