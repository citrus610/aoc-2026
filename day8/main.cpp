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

void part_1() {
    std::cout << password("mqgvswdt", 1243, 16) << std::endl;
}

void part_2() {
    std::cout << password("mqgvswdt", 100000000000000 + 1243, 16) << std::endl;
}

int main() {
    part_1();
    part_2();

    return 0;
}