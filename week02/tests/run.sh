#!/usr/bin/env bash
set -euo pipefail

g++ -std=c++17 -O2 src/main.cpp -o app
./app --out /tmp/quiz.md

grep -q "小測題庫" /tmp/quiz.md
