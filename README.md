# Advent of Code 2026 (C++)

C++ で解くための最小限のスターターです。解法は各パズルの公開後に書きます。

## 構成

- `template/main.cpp` — 入力読み込み（行単位）と実行時間の計測を含む雛形
- `day01/` — 最初のパズル用。`main.cpp`、`input.txt`（本番入力をここに貼る）、`sample.txt`（サンプル入力）
- `new_day.sh` — `./new_day.sh 2` で `day02/` を雛形から作成
- `new_day.ps1` / `new_day.bat` — PowerShell 用。`.\new_day.bat 2` で同じく `day02/` を作成

## ビルドと実行

```sh
g++ -std=c++20 -O2 -o day01/day01 day01/main.cpp
./day01/day01 day01/sample.txt   # サンプルで確認
./day01/day01 day01/input.txt    # 本番入力
```

引数を省略すると `input.txt` をカレントディレクトリから読みます。
出力は `Part 1: <答え>  (<時間> ms)` の形式で、計測は標準の chrono で行います。

## 使い方

1. その日のパズルが公開されたら、入力を `dayNN/input.txt` に保存する
2. `dayNN/main.cpp` の `solvePart1` / `solvePart2` に解法を書く
3. まず `sample.txt` で確認してから本番入力で実行する
