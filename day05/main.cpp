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

static function<int(int)> getFunc(const string& str) {
    if (str.length() == 1) {
        int d = str.front() - '0';
        return [d](int n) -> int { return n * 10 + d; };
    } else if (str.front() == '*') {
        int k = stoi(string(str.begin() + 1, str.end()));
        return [k](int n) -> int { return n * k; };
    } else if (str.front() == '/') {
        int k = stoi(string(str.begin() + 1, str.end()));
        return [k](int n) -> int { return n / k; };
    } else if (isdigit(str.front())) {
        int tg = str.front() - '0';
        int r = str.back() - '0';
        return [tg, r](int n) -> int {
            if (n == 0 && tg == 0) return r;

            int ret = 0;
            int mul = 1;
            while (n > 0) {
                int d = n % 10;
                ret += (d == tg ? r : d) * mul;
                mul *= 10;
                n /= 10;
            }

            return ret;
        };
    } else if (str == "oct")
        return [](int n) -> int {
            int mul = 1;
            int ret = 0;

            while (n > 0) {
                int r = n % 8;
                ret += r * mul;
                mul *= 10;
                n /= 8;
            }

            return ret;
        };
    else
        return [](int n) -> int { return n / 10; };
}

static vector<function<int(int)>> getFuncs(const string& line) {
    vector<function<int(int)>> ret;
    for (int i = 0; i < line.length(); ++i) {
        if (line.at(i) == '[') {
            int s = i + 1;
            while (line.at(++i) != ']');
            ret.push_back(getFunc(string(line.begin() + s, line.begin() + i)));
        }
    }

    return ret;
}

static long long solvePart1(const vector<string>& lines) {
    auto funcs = getFuncs(lines.front());

    set<int> s;
    auto dfs = [&](auto self, int curr, int layer) -> void {
        s.insert(curr);
        if (layer == 3) return;

        for (const auto& f : funcs) self(self, f(curr), layer + 1);
    };

    dfs(dfs, 0, 0);

    long long sum = 0;
    for (int n : s) sum += n;

    return sum;
}

static long long solvePart2(const vector<string>& lines) {
    const int kLimit = 10000;
    auto funcs = getFuncs(lines.front());

    vector<bool> can_reach(kLimit);
    can_reach.at(0) = true;
    queue<int> que;
    que.push(0);

    while (!que.empty()) {
        int n = que.front();
        que.pop();

        for (const auto& f : funcs) {
            int new_num = f(n);
            if (new_num < kLimit && !can_reach.at(new_num)) {
                can_reach.at(new_num) = true;
                que.push(new_num);
            }
        }
    }

    int sum = 0;
    for (int i = 0; i < kLimit; ++i)
        if (can_reach.at(i)) sum += i;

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
