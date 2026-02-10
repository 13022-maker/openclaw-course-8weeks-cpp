#!/usr/bin/env bash
set -euo pipefail

g++ -std=c++17 -O2 src/main.cpp -o app
./app --in data/notes --out /tmp/weekly.md

grep -q "篇數" /tmp/weekly.md
