#include <bits/stdc++.h>

struct Graph {
    std::map<int, std::vector<int>> corners;
    std::map<int, std::vector<int>> edges;
    std::map<int, std::vector<int>> insiders;
};

Graph build_graph() {
    auto input = std::ifstream("input.txt");
    std::string line;
    std::map<int, std::vector<int>> map;

    while (std::getline(input, line)) {
        std::stringstream ss(line);
        std::string num;

        std::getline(ss, num, '-');

        int parent = std::stoi(num);
        map.insert({ parent, {} });

        while (std::getline(ss, num, ',')) {
            int n = std::stoi(num);

            map.at(parent).push_back(n);

            if (map.find(n) == map.end()) {
                map.insert({ n, {} });
            }

            map.at(n).push_back(parent);
        }
    }

    Graph graph;

    for (const auto& [id, links] : map) {
        if (links.size() < 3) {
            graph.corners.insert({ id, links });
        }
        else if (links.size() < 4) {
            graph.edges.insert({ id, links });
        }
        else {
            graph.insiders.insert({ id, links });
        }
    }

    return graph;
}

std::array<std::array<int, 41>, 41> build_grid(Graph& graph, int first_corner, int first_edge) {
    std::set<int> used;

    auto grid = std::array<std::array<int, 41>, 41> { 0 };

    grid[0][0] = first_corner;
    grid[0][1] = first_edge;

    used.insert(first_corner);
    used.insert(first_edge);

    for (int y = 0; y < 41; y++) {
        for (int x = 0; x < 41; x++) {
            if (x < 2 && y == 0) {
                continue;
            }

            std::optional<int> left = x > 0 ? std::optional<int>(grid[y][x - 1]) : std::nullopt;
            std::optional<int> up = y > 0 ? std::optional<int>(grid[y - 1][x]) : std::nullopt;

            bool is_corner = (x == 0 && y == 40) || (x == 40 && y == 0) || (x == 40 && y == 40);
            bool is_edge = x == 0 || x == 40 || y == 0 || y == 40;

            const std::map<int, std::vector<int>>& checks = is_corner ? graph.corners : is_edge ? graph.edges : graph.insiders;

            for (const auto& [id, links] : checks) {
                if (used.find(id) != used.end()) {
                    continue;
                }

                bool found_left = left.has_value() ? false : true;
                bool found_up = up.has_value() ? false : true;

                for (const auto& link : links) {
                    if (!found_left && link == left.value()) {
                        found_left = true;
                    }

                    if (!found_up && link == up.value()) {
                        found_up = true;
                    }

                    if (found_left && found_up) {
                        break;
                    }
                }

                if (found_left && found_up) {
                    grid[y][x] = id;
                    used.insert(id);
                    break;
                }
            }
        }
    }

    return grid;
}

void part_1(Graph& graph) {
    auto grid = build_grid(graph, graph.corners.begin()->first, graph.corners.begin()->second.front());

    std::cout << grid[20][20] << std::endl;
}

void part_2(Graph& graph) {
    for (auto& [corner_id, corner_links] : graph.corners) {
        for (auto& link : corner_links) {
            auto grid = build_grid(graph, corner_id, link);

            int x1, y1;
            int x2, y2;
            int x3, y3;
            int x2026, y2026;

            for (int y = 0; y < 41; y++) {
                for (int x = 0; x < 41; x++) {
                    if (grid[y][x] == 1) {
                        x1 = x;
                        y1 = y;
                    }

                    if (grid[y][x] == 2) {
                        x2 = x;
                        y2 = y;
                    }

                    if (grid[y][x] == 3) {
                        x3 = x;
                        y3 = y;
                    }

                    if (grid[y][x] == 2026) {
                        x2026 = x;
                        y2026 = y;
                    }
                }
            }

            if (x1 - x2 == 47 - 29 && x3 - x1 == 56 - 47 && y2 - y1 == 59 - 30 && y3 - y1 == 35 - 30) {
                x2026 += 47 - x1;
                y2026 += 30 - y1;

                std::cout << x2026 << "," << y2026 << std::endl;
                
                return;
            }
        }
    }
}

int main() {
    auto map = build_graph();

    part_1(map);
    part_2(map);
    
    return 0;
}