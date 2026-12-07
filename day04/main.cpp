// Advent of Code 2026 - Day template
// Usage: ./a.out [input-file]   (default: input.txt next to this source is NOT
// assumed;
//                                 pass the path explicitly, e.g. ./day01
//                                 day01/input.txt)
#include <bits/stdc++.h>
using namespace std;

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

static long long solvePart1(const vector<string>& lines) {
    //  10 文字、4000 行程度なので繰り返しの長さを 1 から順に試していく
    int sum = 0;
    for (const string& line : lines) {
        for (int i = 1; i <= line.length(); ++i) {
            bool is_ok = true;
            string str = line;
            for (int j = i; j < line.length(); ++j) {
                char& focus = str.at(j);
                if (focus == '?') continue;

                char& base = str.at(j % i);
                if (base == '?')
                    base = focus;
                else if (focus != base) {
                    is_ok = false;
                    break;
                }
            }

            if (is_ok) {
                sum += i;
                break;
            }
        }
    }

    return sum;
}

static long long solvePart2(const vector<string>& lines) {
    vector<pair<char, int>> v;
    int idx = -1;
    for (const auto& line : lines) {
        for (char c : line) {
            ++idx;
            if (c == '?') continue;
            v.emplace_back(c, idx);
        }
    }

    vector<char> base;
    int idx_v = 0;
    for (int i = 0; i <= idx; ++i) {
        if (v.at(idx_v).second == i)
            base.push_back(v.at(idx_v++).first);
        else
            base.push_back('?');

        bool is_ok = true;
        map<int, char> mp;  //  base の ? の部分の仮置きを保持する
        for (int j = idx_v; j < v.size(); ++j) {
            auto [c, ci] = v.at(j);

            int bi = ci % (i + 1);
            if (base.at(bi) == '?') {
                if (base.at(bi) == '?') {
                    auto it = mp.find(bi);
                    if (it == mp.end()) {
                        mp[bi] = c;
                    } else if (it->second != c) {
                        is_ok = false;
                        break;
                    }
                } else if (base.at(bi) != c) {
                    is_ok = false;
                    break;
                }
            }
        }

        if (is_ok) return i + 1;
    }

    return -1;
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
