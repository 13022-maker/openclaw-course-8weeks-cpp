# Week 02｜資料結構（struct/vector）+ 題庫輸出

## 目標
- 用 struct/vector 表示題庫資料
- 輸出固定格式（建議先 Markdown，再挑戰 JSON）

## 分層
- Basic：輸出 2 題小測（固定題目也可以）
- Plus：支援 `--n` 控制題數
- Pro：輸出簡易 JSON（手刻字串即可，先不要求 JSON parser）

## 執行
```bash
cd week02
g++ -std=c++17 -O2 src/main.cpp -o app
./app --out quiz.md
```

## 範例
- `data/lesson_notes.md`
- `expected/quiz.md`
