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

const string kOrder = "roygbv";
const unordered_map<char, int> kPos = {{'r', 0}, {'o', 1}, {'y', 2},
                                       {'g', 3}, {'b', 4}, {'v', 5}};

static long long solvePart1(const vector<string>& lines) {
    const string& inst = lines.front();

    long long sum = 0;
    int prev = 0;
    for (char c : inst) {
        int n = kPos.at(c);
        if (n == prev)
            sum += 6;
        else
            sum += (n - prev + 6) % 6;
        prev = n;
    }

    return sum;
}

static long long solvePart2(const vector<string>& lines) {
    const string& inst = lines.front();

    unordered_map<char, long long> cnts;
    for (const auto& [c, _] : kPos) cnts[c] = 0;
    for (char c : inst) ++cnts.at(c);

    long long sum = (cnts.at('r') != 0 ? 6 : 0);
    int idx = 0;
    int prev = 0;
    for (int i = 0; i < 6; ++i) {
        long long& n = cnts.at(kOrder.at(idx));

        if (n != 0) {
            sum += 6 * (n - 1);
            n = 0;
        }

        idx = (idx - 1 + 6) % 6;
        if (cnts.at(kOrder.at(idx)) != 0) {
            sum += (idx - prev + 6) % 6;
            prev = idx;
        }
    }

    return sum;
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
