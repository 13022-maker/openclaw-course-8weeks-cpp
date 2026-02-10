# Week 06｜錯誤處理：面對壞資料不崩潰

## 目標
- 檔案不存在：提示清楚
- 欄位缺失：提示清楚
- 資料不是數字：指出哪一列

## 執行
```bash
cd week06
g++ -std=c++17 -O2 src/main.cpp -o app
./app --grades data/bad_grades.csv
```

## 範例
- `data/bad_grades.csv`
