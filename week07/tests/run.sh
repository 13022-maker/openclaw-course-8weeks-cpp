#!/usr/bin/env bash
set -euo pipefail

g++ -std=c++17 -O2 src/main.cpp -o wordcount
cat data/big_text.txt | ./wordcount | grep -q "lines="
cat data/big_text.txt | ./wordcount --json | grep -q "\"lines\""
