# Week 07｜C++ 小工具：wordcount（stdin → stdout）

## 目標
- 寫一個命令列工具：讀 stdin、輸出統計

## 分層
- Basic：輸出 lines/words/bytes
- Plus：支援 `--json`

## 執行
```bash
cd week07
g++ -std=c++17 -O2 src/main.cpp -o wordcount
cat data/big_text.txt | ./wordcount
cat data/big_text.txt | ./wordcount --json
```
