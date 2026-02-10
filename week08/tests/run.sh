#!/usr/bin/env bash
set -euo pipefail

g++ -std=c++17 -O2 src/main.cpp -o app
./app --in data/handout.md --out /tmp/output.md

grep -q "TL;DR" /tmp/output.md
grep -q "小測" /tmp/output.md
