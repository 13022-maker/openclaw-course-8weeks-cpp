#!/usr/bin/env bash
set -euo pipefail

g++ -std=c++17 -O2 src/main.cpp -o app
# should fail
if ./app --grades data/bad_grades.csv; then
  echo "expected failure"; exit 1
fi
