#include <bits/stdc++.h>

uint64_t count_square_1(const std::vector<std::vector<bool>>& map, int x, int y, size_t w, size_t h) {
    uint64_t count = 0;

    if (!map[y][x]) {
        return 0;
    }

    for (int i = 1; x + i < w && y + i < h; i++) {
        if (!map[y + i][x + i]) continue;
        if (!map[y + i][x]) continue;
        if (!map[y][x + i]) continue;

        count += 1;
    }

    return count;
}

uint64_t count_square_2(const std::vector<std::vector<bool>>& map, int x, int y, size_t w, size_t h) {
    uint64_t count = 0;

    if (!map[y][x]) {
        return 0;
    }

    for (int y2 = y + 1; y2 < h; y2++) {
        for (int x2 = x + 1; x2 < w; x2++) {
            if (!map[y2][x2]) continue;

            int dx = x2 - x;
            int dy = y2 - y;

            int x3 = x2 + dy;
            int y3 = y2 - dx;

            int x4 = x3 - dx;
            int y4 = y3 - dy;

            if (y3 < 0 || x3 < 0 || y3 >= h || x3 >= w || !map[y3][x3]) continue;
            if (y4 < 0 || x4 < 0 || y4 >= h || x4 >= w || !map[y4][x4]) continue;

            count += 1;
        }
    }

    return count;
}

int main() {
    auto input = std::ifstream("input.txt");
    std::string line;

    std::vector<std::vector<bool>> map;

    while (std::getline(input, line)) {
        std::vector<bool> row;
        for (auto c : line) row.push_back(c == '#');
        map.push_back(row);
    }

    auto h = map.size();
    auto w = map.front().size();

    uint64_t part_1 = 0;
    uint64_t part_2 = 0;

    for (auto y = 0; y < h; y++) {
        for (auto x = 0; x < w; x++) {
            part_1 += count_square_1(map, x, y, w, h);
            part_2 += count_square_2(map, x, y, w, h);
        }
    }

    part_2 += part_1;

    std::cout << part_1 << std::endl;
    std::cout << part_2 << std::endl;
}