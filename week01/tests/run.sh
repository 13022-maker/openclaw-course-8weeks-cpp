#!/usr/bin/env bash
set -euo pipefail

g++ -std=c++17 -O2 src/main.cpp -o app
./app --in data/learning_log_raw.txt --out /tmp/daily_report.md

grep -q "# 今日學習日報" /tmp/daily_report.md
