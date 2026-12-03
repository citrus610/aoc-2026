#include <bits/stdc++.h>

auto part_1() -> void {
    auto input = std::ifstream("input.txt");

    std::string line;

    int map[1000] = { 0 };

    while (std::getline(input, line)) {
        int n = std::stoi(line);

        map[n] += 1;
    }

    int result = 1;

    for (int i = 0; i < 3; i++) {
        auto max = std::max_element(map, map + 1000);

        result *= (max - map);
        *max = 0;
    }

    std::cout << result << std::endl;
}

auto part_2() -> void {
    auto input = std::ifstream("input.txt");

    std::string line;

    int map[1000] = { 0 };

    while (std::getline(input, line)) {
        int n = std::stoi(line);

        map[n] += 1;
    }

    for (auto& v : map) {
        if (v == 0) {
            v = INT32_MAX;
        }
    }

    int result = 1;

    for (int i = 0; i < 3; i++) {
        auto min = std::min_element(map, map + 1000);

        result *= (min - map);
        *min = INT32_MAX;
    }

    std::cout << result  << std::endl;
}

int main() {
    part_1();
    part_2();

    return 0;
}