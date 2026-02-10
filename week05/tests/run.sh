#!/usr/bin/env bash
set -euo pipefail

g++ -std=c++17 -O2 src/main.cpp -o app
./app --config data/config.txt --dry-run | grep -q "attendance="
