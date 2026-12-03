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
    int height = lines.size();
    int width = lines.at(0).size();
    int cnt = 0;
    for (int top = 0; top < height - 1; ++top) {
        for (int left = 0; left < width - 1; ++left) {
            if (lines.at(top).at(left) == '.') continue;
            for (int size = 1; size < min(height - top, width - left); ++size) {
                int bottom = top + size;
                int right = left + size;
                if (lines.at(top).at(right) == '#' &&
                    lines.at(bottom).at(left) == '#' &&
                    lines.at(bottom).at(right) == '#')
                    ++cnt;
            }
        }
    }

    return cnt;
}

static long long solvePart2(const vector<string>& lines) {
    int height = lines.size();
    int width = lines.at(0).size();
    int cnt = 0;

    auto isValid = [height, width](int r, int c) {
        return r >= 0 && r < height && c >= 0 && c < width;
    };

    for (int sr = 0; sr < height - 1; ++sr) {
        for (int sc = 0; sc < width - 1; ++sc) {
            if (lines.at(sr).at(sc) == '.') continue;
            for (int dr = 0; dr < height; ++dr) {
                for (int dc = 1; dc < width; ++dc) {
                    int ndr = dr;
                    int ndc = dc;
                    int nr = sr;
                    int nc = sc;
                    bool is_ok = true;
                    for (int i = 0; i < 3; ++i) {
                        nr += ndr;
                        nc += ndc;
                        if (!isValid(nr, nc) || lines.at(nr).at(nc) == '.') {
                            is_ok = false;
                            break;
                        }

                        swap(ndr, ndc);
                        ndc *= -1;
                    }

                    if (is_ok) ++cnt;
                }
            }
        }
    }

    return cnt;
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
