#include <bits/stdc++.h>

struct Coord {
    double x = 0;
    double y = 0;
};

struct Table {
    std::vector<std::vector<double>> coefs;
    std::vector<Coord> results;
};

Coord operator + (const Coord& a, const Coord& b) {
    return { a.x + b.x, a.y + b.y };
}

Coord operator - (const Coord& a, const Coord& b) {
    return { a.x - b.x, a.y - b.y };
}

Coord operator * (const Coord& a, double b) {
    return { a.x * b, a.y * b };
}

Coord operator / (const Coord& a, double b) {
    return { a.x / b, a.y / b };
}

std::map<std::string, int> get_variables() {
    auto input = std::ifstream("input.txt");
    std::string line;
    std::map<std::string, int> map;

    while (std::getline(input, line)) {
        std::stringstream ss(line);
        std::string str;

        while (std::getline(ss, str, ' ')) {
            if (str == "is" || str == "between" || str == "from" || str == "at" || str == "and" || str.find(',') < str.size()) {
                continue;
            }

            if (map.find(str) != map.end()) {
                continue;
            }

            map.insert({ str, map.size() });
        }
    }

    return map;
}

Table get_table(const std::map<std::string, int>& vars) {
    Table table;

    auto input = std::ifstream("input.txt");
    std::string line;
    std::map<std::string, int> map;

    while (std::getline(input, line)) {
        std::replace(line.begin(), line.end(), ',', ' ');
        std::vector coefs(vars.size(), 0.0);
        std::stringstream ss(line);
        std::string a, b, c, x, y;

        if (line.find("at") != std::string::npos) {
            ss >> a >> x >> x >> x >> y;
            coefs[vars.at(a)] = 1.0;
            table.coefs.push_back(coefs);
            table.results.push_back(Coord { .x = std::stod(x), .y = std::stod(y) });
        }

        if (line.find("from") != std::string::npos) {
            ss >> a >> x >> x >> y >> b >> b;
            coefs[vars.at(a)] = 1.0;
            coefs[vars.at(b)] = -1.0;
            table.coefs.push_back(coefs);
            table.results.push_back(Coord { .x = std::stod(x), .y = std::stod(y) });
        }

        if (line.find("between") != std::string::npos) {
            ss >> a >> b >> b >> b >> c >> c;
            coefs[vars.at(a)] = 2.0;
            coefs[vars.at(b)] = -1.0;
            coefs[vars.at(c)] = -1.0;
            table.coefs.push_back(coefs);
            table.results.push_back(Coord { .x = 0.0, .y = 0.0 });
        }
    }

    return table;
}

bool back_sub(Table& table, int target) {
    while (true) {
        bool found = false;

        for (int i = table.coefs.size() - 1; i >= 0; i--) {
            auto count = std::count_if(table.coefs[i].begin(), table.coefs[i].end(), [] (double d) { return d != 0.0; });

            if (count > 1) {
                continue;
            }

            found = true;

            auto index = std::find_if(table.coefs[i].begin(), table.coefs[i].end(), [] (double d) { return d != 0.0; }) - table.coefs[i].begin();
            auto value = table.results[i] / table.coefs[i][index];

            if (index == target) {
                std::cout << value.x << "," << value.y << std::endl;
                return true;
            }

            for (int k = 0; k < table.coefs.size(); k++) {
                if (table.coefs[k][index] != 0.0) {
                    table.results[k] = table.results[k] - (value * table.coefs[k][index]);
                    table.coefs[k][index] = 0.0;
                }
            }

            table.coefs.erase(table.coefs.begin() + i);
            table.results.erase(table.results.begin() + i);
        }

        if (!found) {
            break;
        }
    }

    return false;
}

void elminate_down(Table& table) {
    int vars = table.coefs.front().size();
    int equations = table.coefs.size();
    int start = 0;

    for (int i = 0; i < vars; i++) {
        for (int k = start; k < equations; k++) {
            if (table.coefs[k][i] != 0.0) {
                std::swap(table.coefs[k], table.coefs[start]);
                std::swap(table.results[k], table.results[start]);
                start += 1;
            }
        }
    }

    for (int i = 0; i < equations - 1; i++) {
        int index = std::find_if(table.coefs[i].begin(), table.coefs[i].end(), [] (double d) { return d != 0.0; }) - table.coefs[i].begin();

        for (int k = i + 1; k < equations; k++) {
            if (table.coefs[k][index] == 0.0) {
                continue;
            }

            auto mul = table.coefs[k][index] / table.coefs[i][index];

            for (int n = 0; n < vars; n++) {
                table.coefs[k][n] -= table.coefs[i][n] * mul;
            }

            table.results[k] = table.results[k] - (table.results[i] * mul);
        }
    }
}

void part_1() {
    auto vars = get_variables();
    auto table = get_table(vars);

    back_sub(table, vars.at("SHOVEL"));
}

void part_2() {
    auto vars = get_variables();
    auto table = get_table(vars);

    while (true) {
        auto found = back_sub(table, vars.at("X"));

        if (found) {
            break;
        }

        elminate_down(table);
    }
}

int main() {
    part_1();
    part_2();

    return 0;
}