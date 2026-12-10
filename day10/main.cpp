#include <bits/stdc++.h>

using i64 = int64_t;
using u64 = uint64_t;

struct Maze {
    std::vector<std::string> map {};
    std::vector<std::pair<int, int>> robots {};
    std::vector<std::pair<int, int>> targets {};
};

std::vector<Maze> parse() {
    auto input = std::ifstream("input.txt");
    std::string line;
    std::vector<Maze> result;
    Maze maze;

    while (std::getline(input, line)) {
        if (line.empty()) {
            result.push_back(maze);
            maze = Maze();
            continue;
        }

        maze.map.push_back(line);

        for (int x = 0; x < line.size(); x++) {
            if (line[x] == '@') {
                maze.robots.push_back({ x, maze.map.size() - 1 });
            }

            if (line[x] == 'S') {
                maze.targets.push_back({ x, maze.map.size() - 1 });
            }
        }
    }

    result.push_back(maze);

    return result;
}

std::vector<std::pair<int, int>> movegen_1(const std::vector<std::string>& map, int x, int y) {
    auto w = map.front().size();
    auto h = map.size();

    std::vector<std::pair<int, int>> result;

    if (x > 0 && map[y][x - 1] != '#') result.push_back({ -1, 0 });
    if (y > 0 && map[y - 1][x] != '#') result.push_back({ 0, -1 });
    if (x < w - 1 && map[y][x + 1] != '#') result.push_back({ 1, 0 });
    if (y < h - 1 && map[y + 1][x] != '#') result.push_back({ 0, 1 });

    return result;
}

struct Node {
    int x;
    int y;
    int g;
    int h;
};

int astar_1(const std::vector<std::string>& map, int x, int y, int tx, int ty) {
    auto cal_h = [&] (int cx, int cy) {
        return std::abs(cx - tx) + std::abs(cy - ty);
    };

    auto w = map.front().size();
    auto h = map.size();

    std::vector<Node> queue;
    std::vector<std::vector<int>> cost;

    for (int i = 0; i < h; i++) {
        cost.emplace_back(w, INT32_MAX);
    }

    queue.push_back({ x, y, 0, cal_h(x, y) });

    while (!queue.empty()) {
        std::pop_heap(queue.begin(), queue.end(), [&] (const Node& a, const Node& b) { return a.g + a.h > b.g + b.h; });
        Node node = queue.back();
        queue.pop_back();

        auto moves = movegen_1(map, node.x, node.y);

        for (auto [dx, dy] : moves) {
            auto child = node;

            child.x += dx;
            child.y += dy;
            child.g += 1;
            child.h = cal_h(child.x, child.y);

            if (child.x == tx && child.y == ty) {
                return child.g;
            }

            if (child.g + child.h >= cost[child.y][child.x]) {
                continue;
            }

            cost[child.y][child.x] = child.g + child.h;

            queue.push_back(child);
            std::push_heap(queue.begin(), queue.end(), [&] (const Node& a, const Node& b) { return a.g + a.h > b.g + b.h; });
        }
    }

    return cost[ty][tx];
}

void part_1() {
    auto mazes = parse();

    i64 result = 1;

    for (auto& m : mazes) {
        int count = 0;

        for (int i = 0; i < m.robots.size(); i++) {
            count += astar_1(m.map, m.robots[i].first, m.robots[i].second, m.targets[i].first, m.targets[i].second);
        }

        result *= count;
    }

    std::cout << result << "\n";
}

std::vector<std::pair<int, int>> movegen_2(const std::vector<std::string>& map, const std::vector<Node>& robots) {
    auto w = map.front().size();
    auto h = map.size();

    std::vector<std::pair<int, int>> result;

    bool u = false;
    bool d = false;
    bool l = false;
    bool r = false;

    for (auto& robot : robots) {
        if (!l && robot.x > 0 && map[robot.y][robot.x - 1] != '#') result.push_back({ -1, 0 }), l = true;
        if (!u && robot.y > 0 && map[robot.y - 1][robot.x] != '#') result.push_back({ 0, -1 }), u = true;
        if (!r && robot.x < w - 1 && map[robot.y][robot.x + 1] != '#') result.push_back({ 1, 0 }), r = true;
        if (!d && robot.y < h - 1 && map[robot.y + 1][robot.x] != '#') result.push_back({ 0, 1 }), d = true;
    }

    return result;
}

void dfs(const std::vector<std::string>& map, std::vector<std::vector<int>>& dist, int x, int y, int cost) {
    if (map[y][x] == '#' || cost >= dist[y][x]) {
        return;
    }

    dist[y][x] = cost;

    dfs(map, dist, x + 1, y, cost + 1);
    dfs(map, dist, x - 1, y, cost + 1);
    dfs(map, dist, x, y + 1, cost + 1);
    dfs(map, dist, x, y - 1, cost + 1);
}

std::vector<std::vector<int>> distance(const std::vector<std::string>& map, std::vector<std::pair<int, int>> targets) {
    std::vector<std::vector<int>> result;

    auto w = map.front().size();
    auto h = map.size();

    for (int i = 0; i < h; i++) {
        result.emplace_back(w, INT32_MAX);
    }

    for (auto& t : targets) {
        dfs(map, result, t.first, t.second, 0);
    }

    return result;
}

int astar_2(const std::vector<std::string>& map, std::vector<std::pair<int, int>> starts, std::vector<std::pair<int, int>> targets) {
    auto dist = distance(map, targets);

    struct Team {
        std::vector<Node> robots;
        int g;
    };

    auto cal_f = [&] (const Team& team) {
        int result = 0;

        for (int i = 0; i < team.robots.size(); i++) {
            result = std::max(result, dist[team.robots[i].y][team.robots[i].x]);
        }

        return result + team.g;
    };

    auto hash_team = [&] (const Team& team) {
        std::string str;

        for (int i = 0; i < team.robots.size(); i++) {
            str += std::to_string(team.robots[i].x) + std::to_string(team.robots[i].y);
        }

        return str;
    };

    std::vector<Team> queue;
    std::map<std::string, int> cost;

    queue.emplace_back();

    for (auto& start : starts) {
        queue.back().robots.push_back({ start.first, start.second, 0, 0 });
    }

    queue.back().g = 0;
    cost[hash_team(queue.back())] = 0;

    while (!queue.empty()) {
        std::pop_heap(queue.begin(), queue.end(), [&] (const Team& a, const Team& b) { return cal_f(a) > cal_f(b); });
        auto node = queue.back();
        queue.pop_back();

        auto moves = movegen_2(map, node.robots);

        for (auto [dx, dy] : moves) {
            auto child = node;

            for (auto& robot : child.robots) {
                if (map[robot.y + dy][robot.x + dx] == '#') {
                    continue;
                }

                robot.x += dx;
                robot.y += dy;
            }

            child.g += 1;

            bool found = true;

            for (int i = 0; i < targets.size(); i++) {
                if (child.robots[i].x != targets[i].first || child.robots[i].y != targets[i].second) {
                    found = false;
                    break;
                }
            }

            if (found) {
                return child.g;
            }

            bool can_push = false;
            auto child_hash = hash_team(child);

            if (cost.find(child_hash) == cost.end() || child.g < cost[child_hash]) {
                can_push = true;
            }

            if (!can_push) {
                continue;
            }

            cost[child_hash] = child.g;

            queue.push_back(child);
            std::push_heap(queue.begin(), queue.end(), [&] (const Team& a, const Team& b) { return cal_f(a) > cal_f(b); });
        }
    }

    return 0;
}

void part_2() {
    auto mazes = parse();

    i64 result = 1;

    for (auto& m : mazes) {
        result *= astar_2(m.map, m.robots, m.targets);
    }

    std::cout << result << "\n";
}

int main() {
    part_1();
    part_2();

    return 0;
}