#!/bin/sh
# Usage: ./new_day.sh 2   -> creates day02/ from template/
set -e
d=$(printf 'day%02d' "$1")
if [ -e "$d" ]; then echo "$d already exists" >&2; exit 1; fi
mkdir "$d"
cp template/main.cpp "$d/main.cpp"
: > "$d/input.txt"
: > "$d/sample.txt"
echo "created $d"
