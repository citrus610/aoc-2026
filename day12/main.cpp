#include <bits/stdc++.h>

using i64 = int64_t;
using Node = std::array<std::array<std::optional<i64>, 4>, 4>;
using Map = std::vector<std::string>;
using BigMap = std::vector<std::vector<Node>>;

enum {
    UP, RIGHT, DOWN, LEFT
};

std::map<char, Map> recursive_maps;
std::map<char, Map> mundane_maps;
std::set<char> names;

void parse() {
    auto input = std::ifstream("input.txt");
    std::string line;

    while (std::getline(input, line)) {
        if (line.substr(0, 4) != "Room") {
            continue;
        }

        Map recursive;
        Map mundane;

        auto name = line[6];

        std::getline(input, line);

        while (std::getline(input, line)) {
            if (line.empty()) break;
            recursive.push_back(line);
        }

        while (std::getline(input, line)) {
            if (line.empty()) break;
            mundane.push_back(line);
        }

        recursive_maps[name] = recursive;
        mundane_maps[name] = mundane;
        names.insert(name);
    }
}

namespace mundane {
    void dfs(const Map& map, std::vector<std::vector<i64>>& visited, i64 x, i64 y, i64 cost) {
        auto w = map.front().size();
        auto h = map.size();

        if (x < 0 || y < 0 || x >= w || y >= h || map[y][x] == '#' || cost >= visited[y][x]) {
            return;
        }

        visited[y][x] = cost;

        dfs(map, visited, x + 1, y, cost + 1);
        dfs(map, visited, x - 1, y, cost + 1);
        dfs(map, visited, x, y + 1, cost + 1);
        dfs(map, visited, x, y - 1, cost + 1);
    }

    i64 search(const Map& map, i64 x, i64 y, i64 tx, i64 ty) {
        std::vector<std::vector<i64>> visited;

        for (auto& row : map) {
            visited.emplace_back(row.size(), INT64_MAX);
        }

        dfs(map, visited, x, y, 0);

        return visited[ty][tx];
    }

    std::map<char, Node> create_nodes() {
        std::map<char, Node> nodes;

        for (auto name : names) {
            Node node {};

            auto map = mundane_maps[name];

            auto w = map.front().size();
            auto h = map.size();

            std::array<std::array<size_t, 2>, 4> starts;

            starts[UP] = { w / 2, 0 };
            starts[RIGHT] = { w - 1, h / 2 };
            starts[DOWN] = { w / 2, h - 1 };
            starts[LEFT] = { 0, h / 2 };

            for (int i = UP; i < 3; i++) {
                for (int k = i + 1; k < 4; k++) {
                    auto cost = search(map, starts[i][0], starts[i][1], starts[k][0], starts[k][1]);

                    if (cost < INT64_MAX) {
                        node[i][k] = cost;
                        node[k][i] = cost;
                    }
                }
            }

            nodes[name] = node;
        }

        return nodes;
    }
}

namespace recursive {
    BigMap create_bigmap(std::map<char, Node> nodes, const Map& map) {
        BigMap result;

        for (auto& line : map) {
            std::vector<Node> row;

            for (char name : line) {
                row.push_back(nodes[name]);
            }

            result.push_back(row);
        }

        return result;
    }

    void dfs(const BigMap& map, std::vector<std::vector<std::array<i64, 4>>>& visited, i64 x, i64 y, i64 cost, int from) {
        auto w = map.front().size();
        auto h = map.size();

        if (x < 0 || y < 0 || x >= w || y >= h || cost >= visited[y][x][from]) {
            return;
        }

        visited[y][x][from] = cost;

        std::array<std::array<i64, 2>, 4> delta;

        delta[UP] = { 0, -1 };
        delta[RIGHT] = { 1, 0 };
        delta[DOWN] = { 0, 1 };
        delta[LEFT] = { -1, 0 };

        for (int next = UP; next < 4; next++) {
            if (next == from || !map[y][x][from][next].has_value()) {
                continue;
            }

            dfs(map, visited, x + delta[next][0], y + delta[next][1], cost + map[y][x][from][next].value() + 1, (next + 2) % 4);
        }
    }

    i64 search(const BigMap& map, int from, int to) {
        std::vector<std::vector<std::array<i64, 4>>> visited;

        for (auto& row : map) {
            visited.emplace_back(row.size(), std::array<i64, 4> { INT64_MAX, INT64_MAX, INT64_MAX, INT64_MAX });
        }

        auto w = map.front().size();
        auto h = map.size();

        const std::array<std::array<size_t, 2>, 4> starts = {
            std::array<size_t, 2> { w / 2, 0 },
            std::array<size_t, 2> { w - 1, h / 2 },
            std::array<size_t, 2> { w / 2, h - 1 },
            std::array<size_t, 2> { 0, h / 2 },
        };

        i64 x = starts[from][0];
        i64 y = starts[from][1];
        i64 tx = starts[to][0];
        i64 ty = starts[to][1];

        dfs(map, visited, x, y, 0, from);

        i64 result = INT64_MAX;

        for (int i = 0; i < 4; i++) {
            if (map[ty][tx][i][to].has_value() && visited[ty][tx][i] < INT64_MAX) {
                result = std::min(result, visited[ty][tx][i] + map[ty][tx][i][to].value());
            }
        }

        return result;
    }

    std::map<char, Node> create_nodes(std::map<char, Node> old_nodes) {
        std::map<char, Node> nodes;

        for (auto name : names) {
            Node node {};

            auto map = create_bigmap(old_nodes, recursive_maps[name]);

            for (int i = UP; i < 3; i++) {
                for (int k = i + 1; k < 4; k++) {
                    auto cost = search(map, i, k);

                    if (cost < INT64_MAX) {
                        node[i][k] = cost;
                        node[k][i] = cost;
                    }
                }
            }

            nodes[name] = node;
        }

        return nodes;
    }
}

int main() {
    parse();

    auto nodes = mundane::create_nodes();

    for (int i = 0; i < 8; i++) {
        nodes = recursive::create_nodes(nodes);
    }

    auto bigmap = recursive::create_bigmap(nodes, recursive_maps['T']);
    auto cost = recursive::search(bigmap, LEFT, RIGHT);

    std::cout << cost << std::endl;

    return 0;
}