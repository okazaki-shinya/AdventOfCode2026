// Advent of Code 2026 - Day template
// Usage: ./a.out [input-file]   (default: input.txt next to this source is NOT
// assumed;
//                                 pass the path explicitly, e.g. ./day01
//                                 day01/input.txt)
#include <bits/stdc++.h>
using namespace std;

#define toRed "\x1b[38;2;200;30;30m"
#define endRed "\x1b[m"

static vector<string> readLines(const string& path) {
    ifstream in(path);
    if (!in) {
        cerr << "cannot open input file: " << path << "\n";
        exit(1);
    }
    vector<string> lines;
    string line;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        lines.push_back(line);
    }
    return lines;
}

unordered_map<int, vector<int>> graph;

static long long getNum(const string& str, int& idx) {
    while (idx < str.length() && !isdigit(str.at(idx))) ++idx;
    if (idx >= str.length()) return -1;

    int ret = 0;
    while (idx < str.length() && isdigit(str.at(idx))) {
        ret *= 10;
        ret += str.at(idx) - '0';
        ++idx;
    }
    return ret;
}

static void toGraph(const vector<string>& lines) {
    for (const string& ln : lines) {
        int idx = 0;
        int u = getNum(ln, idx);
        --u;

        int v = getNum(ln, idx);
        while (v != -1) {
            --v;
            graph[u].push_back(v);
            graph[v].push_back(u);
            v = getNum(ln, idx);
        }
    }
}

//  上と左の共通の要素であり、左上と異なるもの
static int getLight(vector<vector<int>>& grid, int r, int c) {
    for (int v1 : graph.at(grid.at(r - 1).at(c))) {
        for (int v2 : graph.at(grid.at(r).at(c - 1))) {
            if (v1 == v2 && v1 != grid.at(r - 1).at(c - 1)) {
                return v1;
            }
        }
    }

    return -1;
}

static vector<vector<int>> getGrid(int siz) {
    vector<vector<int>> grid(siz, vector<int>(siz));

    //  角から考える : 次数が 2 のものから始める
    for (const auto& [u, vs] : graph) {
        if (vs.size() == 2) {
            grid.at(0).at(0) = u;
            grid.at(0).at(1) = graph.at(u).at(0);
            grid.at(1).at(0) = graph.at(u).at(1);
            break;
        }
    }

    //  1 行目
    for (int c = 2; c < siz; ++c) {
        for (int v : graph.at(grid.at(0).at(c - 1))) {
            if (grid.at(0).at(c - 2) != v && graph.at(v).size() < 4) {
                grid.at(0).at(c) = v;
                break;
            }
        }
    }

    //  1 列目
    for (int r = 2; r < siz; ++r) {
        for (int v : graph.at(grid.at(r - 1).at(0))) {
            if (grid.at(r - 2).at(0) != v && graph.at(v).size() < 4) {
                grid.at(r).at(0) = v;
                break;
            }
        }
    }

    for (int r = 1; r < siz; ++r) {
        for (int c = 1; c < siz; ++c) {
            grid.at(r).at(c) = getLight(grid, r, c);
        }
    }

    return grid;
}

static pair<int, int> getPosById(const vector<vector<int>>& grid, int id) {
    for (int r = 0; r < grid.size(); ++r) {
        for (int c = 0; c < grid.size(); ++c) {
            if (grid.at(r).at(c) == id) return {r, c};
        }
    }

    return {-1, -1};
}

static void rotate(int& dr, int& dc) {
    swap(dr, dc);
    dc *= -1;
}

static void flipGrid(vector<vector<int>>& grid) {
    for (int r = 0; r < grid.size(); ++r) {
        for (int c = r + 1; c < grid.size(); ++c) {
            swap(grid.at(r).at(c), grid.at(c).at(r));
        }
    }
}

static void rotateGrid(vector<vector<int>>& grid, int cnt) {
    cnt %= 4;
    if (cnt == 0) return;

    int siz = grid.size();
    vector<vector<int>> new_grid(siz, vector<int>(siz));
    for (int r = 0; r < siz; ++r) {
        for (int c = 0; c < siz; ++c) {
            int tr = 0;
            int tc = 0;
            switch (cnt) {
                case 1:
                    tr = siz - c - 1;
                    tc = r;
                    break;

                case 2:
                    tr = siz - r - 1;
                    tc = siz - c - 1;
                    break;

                case 3:
                    tr = c;
                    tc = siz - r - 1;
                    break;
            }

            new_grid.at(r).at(c) = grid.at(tr).at(tc);
        }
    }

    grid = move(new_grid);
}

static void showGrid(const vector<vector<int>>& grid,
                     unordered_set<int> coloring = {}) {
    cout << "   ";
    for (int c = 0; c < grid.size(); ++c) {
        cout << setw(4) << c + 1 << ':';
    }
    cout << endl;
    int r = 0;
    for (const auto& row : grid) {
        cout << setw(2) << ++r << ": ";
        for (int n : row) {
            int num = n + 1;
            if (coloring.count(num))
                cout << toRed << setw(4) << num << endRed << ' ';
            else
                cout << setw(4) << n + 1 << ' ';
        }
        cout << endl;
    }
    cout << endl;
}

static void rotFlipTest(vector<vector<int>>& grid) {
    auto test_grid = grid;

    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 4; ++j) {
            cout << "Flip : " << i << ", " << "Rotate : " << j << endl;
            showGrid(test_grid);
            rotateGrid(test_grid, 1);
        }
        flipGrid(test_grid);
    }
}

static long long solvePart1(const vector<string>& lines) {
    toGraph(lines);
    size_t siz = (size_t)sqrt(graph.size());
    int center = siz / 2;
    auto grid = getGrid(center + 1);

    return grid.at(center).at(center) + 1;
}

static long long solvePart2(const vector<string>& lines) {
    constexpr pair<int, int> kPos1 = {47, 30};
    constexpr pair<int, int> kPos2 = {29, 59};
    constexpr pair<int, int> kPos3 = {56, 35};
    constexpr pair<int, int> kDir12 = {kPos2.first - kPos1.first,
                                       kPos2.second - kPos1.second};
    constexpr pair<int, int> kDir13 = {kPos3.first - kPos1.first,
                                       kPos3.second - kPos1.second};

    size_t siz = (size_t)sqrt(graph.size());
    auto grid = getGrid(siz);

    // rotFlipTest(grid);

    auto [r1, c1] = getPosById(grid, 0);
    auto [r2, c2] = getPosById(grid, 1);
    auto [r3, c3] = getPosById(grid, 2);

    int dr_12 = r2 - r1;
    int dc_12 = c2 - c1;
    int dr_13 = r3 - r1;
    int dc_13 = c3 - c1;

    bool is_ok = false;
    int flip = 0;
    int rot = 0;
    for (; flip < 2; ++flip) {
        for (; rot < 4; ++rot) {
            if (make_pair(dr_12, dc_12) == kDir12 &&
                make_pair(dr_13, dc_13) == kDir13) {
                is_ok = true;
                break;
            }

            rotate(dr_12, dc_12);
            rotate(dr_13, dc_13);
        }

        if (is_ok) break;

        //  flip
        swap(dr_12, dc_12);
        swap(dr_13, dc_13);

        rot = 0;
    }

    cout << "Flip : " << flip << ", " << "Rotate : " << rot << endl;

    if (flip) flipGrid(grid);
    rotateGrid(grid, rot);

    showGrid(grid, {1, 2, 3, 2026});

    auto [nr1, nc1] = getPosById(grid, 0);
    auto [nrt, nct] = getPosById(grid, 2025);

    int dr_1t = nrt - nr1;
    int dc_1t = nct - nc1;

    cout << "Pos    1 : [" << nr1 << ' ' << nc1 << ']' << endl;
    cout << "Pos 2026 : [" << nrt << ' ' << nct << ']' << endl;
    cout << "Dir      : [" << dr_1t << ' ' << dc_1t << ']' << endl;

    cout << toRed << "ANSWER   : [" << kPos1.first + dr_1t << ' '
         << kPos1.second + dc_1t << ']' << endRed << endl;

    return 0;
}

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const string path = (argc > 1) ? argv[1] : "input.txt";
    vector<string> lines = readLines(path);

    auto run = [&](const char* name, auto&& fn) {
        auto t0 = chrono::steady_clock::now();
        auto ans = fn(lines);
        auto t1 = chrono::steady_clock::now();
        double ms = chrono::duration<double, milli>(t1 - t0).count();
        cout << name << ": " << ans << "  (" << fixed << setprecision(3) << ms
             << " ms)\n";
    };

    run("Part 1", solvePart1);
    run("Part 2", solvePart2);
    return 0;
}
