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

vector<pair<int, long long>> sorter;

static long long solvePart1(const vector<string>& lines) {
    unordered_map<long long, int> counts;
    for (const string& line : lines) {
        ++counts[stoll(line)];
    }

    sorter.reserve(counts.size());
    for (const auto& [num, cnt] : counts) {
        sorter.emplace_back(cnt, num);
    }

    sort(sorter.begin(), sorter.end(), greater());

    long long ans = 1;
    for (int i = 0; i < 3; ++i) ans *= sorter.at(i).second;

    return ans;
}

static long long solvePart2(const vector<string>& lines) {
    long long ans = 1;
    for (int i = 0; i < 3; ++i) ans *= sorter.at(sorter.size() - i - 1).second;

    return ans;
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
