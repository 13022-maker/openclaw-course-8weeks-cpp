# Week 05｜一鍵流程：讀 config 產出週報

## 目標
- 讀取簡單設定檔（key=value）
- 一鍵跑出報表

## 分層
- Basic：讀 config，取得路徑，直接產出報表
- Plus：支援 `--dry-run`（只印出會做什麼）
- Pro：輸出 log

## 執行
```bash
cd week05
g++ -std=c++17 -O2 src/main.cpp -o app
./app --config data/config.txt --out weekly_report.md
```
