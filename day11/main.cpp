#include <bits/stdc++.h>

using i64 = int64_t;

struct Ins {
    bool add {};
    std::optional<char> cond {};
    i64 a {};
    i64 b {};
};

std::vector<Ins> parse() {
    auto input = std::ifstream("input.txt");
    std::string line;
    std::vector<Ins> result;

    while (std::getline(input, line)) {
        Ins ins;

        if (line.find('i') != std::string::npos) {
            if (auto p = line.find('>'); p != std::string::npos) {
                ins.cond = '>';
                ins.b = std::stoll(line.substr(p + 2));
            }

            if (auto p = line.find('<'); p != std::string::npos) {
                ins.cond = '<';
                ins.b = std::stoll(line.substr(p + 2));
            }
        }

        std::stringstream ss(line);
        std::string ops;

        ss >> ops >> ops >> ops;

        if (ops == "acc") {
            ss >> ops >> ops;
            ins.add = true;
            ins.a = std::stoll(ops);
        }
        else {
            ins.add = false;
            ins.a = std::stoll(ops);
        }

        result.push_back(ins);
    }

    return result;
}

void part_1() {
    auto ins = parse();

    i64 n = 2026;

    for (const auto& i : ins) {
        if (i.cond.has_value()) {
            if (i.cond.value() == '>' && n <= i.b) continue;
            if (i.cond.value() == '<' && n >= i.b) continue;
        }

        n = i.add ? n + i.a : i.a - n;
    }

    std::cout << n << "\n";
}

struct Range {
    i64 min;
    i64 max;
};

std::vector<Range> merge_ranges(std::vector<Range> ranges) {
    std::vector<Range> result;

    std::sort(ranges.begin(), ranges.end(), [] (const Range& a, const Range& b) {
        return a.min == b.min ? a.max < b.max : a.min < b.min;
    });

    for (auto [min, max] : ranges) {
        if (!result.empty() && min <= result.back().max + 1) {
            result.back().max = std::max(max, result.back().max);
        }
        else {
            result.push_back({ .min = min, .max = max });
        }
    }

    return result;
}

void part_2() {
    auto ins = parse();

    std::reverse(ins.begin(), ins.end());

    std::vector<Range> queue = {{ .min = 2026, .max = 2026 }};

    for (auto i : ins) {
        auto bound =
            i.cond.value_or(' ') == '>' ? Range { .min = i.b + 1, .max = INT64_MAX } :
            i.cond.value_or(' ') == '<' ? Range { .min = INT64_MIN, .max = i.b - 1 } :
            Range { .min = INT64_MIN, .max = INT64_MAX };

        std::vector<Range> ranges;

        for (auto range : queue) {
            auto child = i.add ?
                Range { .min = std::max(range.min - i.a, bound.min), .max = std::min(range.max - i.a, bound.max) } :
                Range { .min = std::max(i.a - range.max, bound.min), .max = std::min(i.a - range.min, bound.max) };

            if (child.min <= child.max) {
                ranges.push_back(child);
            }

            if (i.cond.value_or(' ') == '<' && std::max(range.min, i.b) <= range.max) {
                ranges.push_back({ .min = std::max(range.min, i.b), .max = range.max });
            }

            if (i.cond.value_or(' ') == '>' && std::min(range.max, i.b) >= range.min) {
                ranges.push_back({ .min = range.min, .max = std::min(range.max, i.b) });
            }
        }

        queue = merge_ranges(ranges);
    }

    i64 result = 0;

    for (auto [min, max] : queue) {
        result += max - min + 1;
    }

    std::cout << result << "\n";
}

int main() {
    part_1();
    part_2();

    return 0;
}