#include <bits/stdc++.h>

using i64 = int64_t;

std::string password(std::string seed, i64 start, i64 count) {
    auto char_at = [] (std::string seed, i64 index) -> char {
        i64 seed_size = seed.size();

        while (index >= seed_size) {
            i64 lo = (-1 + i64(std::sqrt(1 + 8 * (index - seed_size)))) / 2;
            i64 hi = lo + 1;
            i64 upperbound = hi * (hi + 1) / 2 + seed_size;
            index = upperbound - index - 1 + lo;
        }

        return seed[index];
    };

    std::string result;

    for (i64 i = 0; i < count; i++) {
        result.push_back(char_at(seed, start - 1 + i));
    }

    return result;
}

int main() {
    auto input = std::ifstream("input.txt");
    std::string line;
    std::string none;
    std::string seed;
    i64 start;
    i64 count;

    std::getline(input, line);
    std::stringstream ss1(line);
    ss1 >> none >> seed;

    std::getline(input, line);
    std::stringstream ss2(line);
    ss2 >> none >> none >> start;

    std::getline(input, line);
    std::stringstream ss3(line);
    ss3 >> none >> none >> count;

    std::cout << password(seed, start, count) << std::endl;
    std::cout << password(seed, start + 100000000000000, count) << std::endl;

    return 0;
}