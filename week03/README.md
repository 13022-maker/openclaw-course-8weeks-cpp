# Week 03｜多檔處理：整理筆記

## 目標
- 讀取資料夾內多個檔案
- 統計篇數，輸出週摘要

## 分層
- Basic：列出檔名與篇數
- Plus：抓每篇第一行當標題
- Pro：抓第一段當摘要

## 執行
```bash
cd week03
g++ -std=c++17 -O2 src/main.cpp -o app
./app --in data/notes --out weekly_summary.md
```

## 範例
- `data/notes/`
- `expected/weekly_summary.md`
