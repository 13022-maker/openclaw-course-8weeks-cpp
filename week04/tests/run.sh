#!/usr/bin/env bash
set -euo pipefail

g++ -std=c++17 -O2 src/main.cpp -o app
./app --attendance data/attendance.csv --grades data/grades.csv --out /tmp/report.md

grep -q "全班平均出席率" /tmp/report.md
grep -q "需要補救" /tmp/report.md
