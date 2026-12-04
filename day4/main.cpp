#include <bits/stdc++.h>

bool is_valid(const std::string& str, int size) {
    for (int i = 0; i < size; i++) {
        char c = str[i];

        for (int k = i + size; k < str.size(); k += size) {
            if (c == '?') {
                c = str[k];
            }
            else if (c != str[k] && str[k] != '?') {
                return false;
            }
        }
    }

    return true;
}

int check_min(const std::string& str) {
    for (int i = 0; i < str.size(); i++) {
        if (is_valid(str, i + 1)) {
            return i + 1;
        }
    }

    return str.size();
}

void part_1() {
    auto input = std::ifstream("input.txt");
    std::string line;

    int count = 0;

    while (std::getline(input, line)) {
        count += check_min(line);
    }

    std::cout << count << std::endl;
}

void part_2() {
    auto input = std::ifstream("input.txt");
    std::string line;
    std::string str;

    while (std::getline(input, line)) {
        str += line;
    }

    std::cout << check_min(str) << std::endl;
}

int main() {
    part_1();
    part_2();

    return 0;
}