# Week 04｜CSV 讀取 + 統計（出席 + 成績）

## 目標
- 讀取 CSV（固定欄位）
- 計算：平均出席率、缺席 Top3、平均分、補救名單

## 分層
- Basic：能讀 CSV，算出全班平均出席率、平均分
- Plus：缺席 Top3、補救名單（<60）
- Pro：輸出整齊格式（對齊/排序）

## 執行
```bash
cd week04
g++ -std=c++17 -O2 src/main.cpp -o app
./app --attendance data/attendance.csv --grades data/grades.csv --out report.md
```

## 範例
- `data/attendance.csv`
- `data/grades.csv`
- `expected/report.md`
