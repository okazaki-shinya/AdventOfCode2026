// Advent of Code 2026 - Day template
// Usage: ./a.out [input-file]   (default: input.txt next to this source is NOT assumed;
//                                 pass the path explicitly, e.g. ./day01 day01/input.txt)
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

// TODO: write the solution here. Receives the input lines.
static long long solvePart1(const vector<string>& lines) {
    // Placeholder so the template runs end-to-end: returns the line count.
    return (long long)lines.size();
}

static long long solvePart2(const vector<string>& lines) {
    // TODO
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
        cout << name << ": " << ans << "  (" << fixed << setprecision(3) << ms << " ms)\n";
    };

    run("Part 1", solvePart1);
    run("Part 2", solvePart2);
    return 0;
}
