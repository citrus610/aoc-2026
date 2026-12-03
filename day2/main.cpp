#include <bits/stdc++.h>

int color_index(char c) {
    std::string str = "roygbv";

    for (int i = 0; i < str.size(); i++) {
        if (str[i] == c) {
            return i;
        }
    }

    return -1;
}

auto part_1() -> void {
    auto input = std::ifstream("input.txt");

    std::string str;

    std::getline(input, str);

    int start = 0;
    int result = 0;

    for (auto c : str) {
        int next = color_index(c);
        int dist = (next + 6) - start;

        if (dist > 6) {
            dist -= 6;
        }

        result += dist;
        start = next;
    }

    std::cout << result << std::endl;
}

auto part_2() -> void {
    auto input = std::ifstream("input.txt");

    std::string line;

    std::getline(input, line);

    uint64_t map[6] = { 0 };

    for (auto c : line) {
        map[color_index(c)] += 1;
    }

    std::string str;

    str += std::string(map[0], 'r');
    str += std::string(map[5], 'v');
    str += std::string(map[4], 'b');
    str += std::string(map[3], 'g');
    str += std::string(map[2], 'y');
    str += std::string(map[1], 'o');

    // std::cout << str << std::endl;

    int start = 0;
    int result = 0;

    for (auto c : str) {
        int next = color_index(c);
        int dist = (next + 6) - start;

        if (dist > 6) {
            dist -= 6;
        }

        result += dist;
        start = next;
    }

    std::cout << result << std::endl;
}

int main() {
    part_1();
    part_2();

    return 0;
}