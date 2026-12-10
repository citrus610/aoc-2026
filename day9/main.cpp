#include <bits/stdc++.h>

using i64 = int64_t;

const std::set<char> linked_u = { '|', 'L', 'J' };
const std::set<char> linked_d = { '|', 'F', '7' };
const std::set<char> linked_l = { '-', '7', 'J' };
const std::set<char> linked_r = { '-', 'F', 'L' };

const std::set<char> blocked_u = { '#', '-', 'L', 'J' };
const std::set<char> blocked_d = { '#', '-', 'F', '7' };
const std::set<char> blocked_l = { '#', '|', '7', 'J' };
const std::set<char> blocked_r = { '#', '|', 'F', 'L' };

std::vector<std::string> parse() {
    std::vector<std::string> map;

    auto input = std::ifstream("input.txt");
    std::string line;

    while (std::getline(input, line)) {
        map.push_back(line);
    }

    return map;
}

std::set<char> superposition(std::vector<std::string>& map, int x, int y) {
    std::set<char> states = { '|', '-', 'F', '7', 'L', 'J' };

    auto w = map.front().size();
    auto h = map.size();

    if (y < 1 || blocked_u.find(map[y - 1][x]) != blocked_u.end()) for (auto c : linked_u) states.erase(c);
    if (x < 1 || blocked_l.find(map[y][x - 1]) != blocked_l.end()) for (auto c : linked_l) states.erase(c);
    if (y + 1 >= h || blocked_d.find(map[y + 1][x]) != blocked_d.end()) for (auto c : linked_d) states.erase(c);
    if (x + 1 >= w || blocked_r.find(map[y][x + 1]) != blocked_r.end()) for (auto c : linked_r) states.erase(c);

    if (y > 0 && linked_d.find(map[y - 1][x]) != linked_d.end()) for (auto c : blocked_d) states.erase(c);
    if (x > 0 && linked_r.find(map[y][x - 1]) != linked_r.end()) for (auto c : blocked_r) states.erase(c);
    if (y + 1 < h && linked_u.find(map[y + 1][x]) != linked_u.end()) for (auto c : blocked_u) states.erase(c);
    if (x + 1 < w && linked_l.find(map[y][x + 1]) != linked_l.end()) for (auto c : blocked_l) states.erase(c);

    return states;
}

i64 print_time(const std::vector<std::string>& map) {
    auto w = map.front().size();
    auto h = map.size();

    std::map<char, int> scores;

    scores['|'] = 2;
    scores['-'] = 3;
    scores['F'] = 5;
    scores['7'] = 7;
    scores['L'] = 11;
    scores['J'] = 13;

    i64 time = 0;

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            if (map[y][x] == '#' || map[y][x] == '.') {
                continue;
            }

            time += scores[map[y][x]] * (1 + y + x * 1000);
        }
    }

    return time;
}

void fill_easy(std::vector<std::string>& map) {
    auto w = map.front().size();
    auto h = map.size();

    while (true) {
        bool collapsed = false;

        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                if (map[y][x] == '.') {
                    auto states = superposition(map, x, y);

                    if (states.size() == 1) {
                        map[y][x] = *states.begin();
                        collapsed = true;
                    }
                }
            }
        }

        if (!collapsed) {
            break;
        }
    }
}

void part_1() {
    auto map = parse();
    fill_easy(map);
    std::cout << print_time(map) << std::endl;
}

void visit(std::vector<std::vector<bool>>& visited, const std::vector<std::string>& map, int x, int y) {
    auto w = map.front().size();
    auto h = map.size();

    if (visited[y][x] || map[y][x] == '.' || map[y][x] == '#') {
        return;
    }

    visited[y][x] = true;

    if (y > 0 && linked_u.find(map[y][x]) != linked_u.end()) visit(visited, map, x, y - 1);
    if (x > 0 && linked_l.find(map[y][x]) != linked_l.end()) visit(visited, map, x - 1, y);
    if (y + 1 < h && linked_d.find(map[y][x]) != linked_d.end()) visit(visited, map, x, y + 1);
    if (x + 1 < w && linked_r.find(map[y][x]) != linked_r.end()) visit(visited, map, x + 1, y);
}

int connections(const std::vector<std::string>& map, int x, int y) {
    auto w = map.front().size();
    auto h = map.size();

    int connection = 0;

    if (y > 0 && linked_d.find(map[y - 1][x]) != linked_d.end()) connection += 1;
    if (x > 0 && linked_r.find(map[y][x - 1]) != linked_r.end()) connection += 1;
    if (y + 1 < h && linked_u.find(map[y + 1][x]) != linked_u.end()) connection += 1;
    if (x + 1 < w && linked_l.find(map[y][x + 1]) != linked_l.end()) connection += 1;

    return connection;
}

bool is_ok(const std::vector<std::string>& map, int x, int y) {
    auto w = map.front().size();
    auto h = map.size();

    std::vector<std::vector<bool>> visited;

    for (int y = 0; y < h; y++) {
        visited.emplace_back(w, false);
    }

    visit(visited, map, x, y);

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            if (!visited[y][x] && map[y][x] != '#') {
                return false;
            }
        }
    }

    return true;
}

bool is_loop(const std::vector<std::string>& map, int x, int y) {
    auto w = map.front().size();
    auto h = map.size();

    std::vector<std::vector<bool>> visited;

    int obstructions = 0;

    for (int y = 0; y < h; y++) {
        visited.emplace_back(w, false);
        obstructions += std::count_if(map[y].begin(), map[y].end(), [] (char c) { return c == '#'; });
    }

    visit(visited, map, x, y);

    int visits = 0;
    int disconnection = 0;

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            visits += visited[y][x];

            if (visited[y][x] && connections(map, x, y) != 2) {
                disconnection += 1;
            }
        }
    }

    return disconnection == 0 && (visits + obstructions < w * h);
}

bool backtracking(std::vector<std::string>& map, int x, int y) {
    auto w = map.front().size();
    auto h = map.size();
    auto states = superposition(map, x, y);

    for (auto& mv : states) {
        map[y][x] = mv;

        auto old = map;
        fill_easy(map);

        if (is_ok(map, x, y)) {
            return true;
        }

        bool found_empty = false;

        for (int ny = 0; ny < h; ny++) {
            for (int nx = 0; nx < w; nx++) {
                if (map[ny][nx] != '.') {
                    continue;
                }
                
                auto check = backtracking(map, nx, ny);
                
                if (check) {
                    return true;
                }
                
                found_empty = true;
                break;
            }

            if (found_empty) {
                break;
            }
        }

        map = old;

        map[y][x] = '.';
    }

    return false;
}

void part_2() {
    auto map = parse();
    auto w = map.front().size();
    auto h = map.size();

    fill_easy(map);

    while (true) {
        bool found = false;

        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                if (map[y][x] != '.') {
                    continue;
                }

                auto states = superposition(map, x, y);
                auto no_loop = 0;

                for (auto& mv : states) {
                    auto copy = map;
                    copy[y][x] = mv;
                    fill_easy(copy);

                    if (is_loop(copy, x, y)) {
                        continue;
                    }

                    no_loop += 1;
                }

                if (no_loop == 1) {
                    for (auto& mv : states) {
                        auto copy = map;
                        copy[y][x] = mv;
                        fill_easy(copy);

                        if (is_loop(copy, x, y)) {
                            continue;
                        }

                        map = copy;
                        found = true;
                        break;
                    }
                }
            }
        }

        if (!found) {
            break;
        }
    }

    // // Luckily we don't need backtracking for this input
    // for (int y = 0; y < h; y++) {
    //     for (int x = 0; x < w; x++) {
    //         if (map[y][x] == '.') {
    //             backtracking(map, x, y);
    //         }
    //     }
    // }

    std::cout << print_time(map) << std::endl;
}

int main() {
    part_1();
    part_2();

    return 0;
}