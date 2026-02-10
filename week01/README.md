# Week 01｜檔案讀寫 + 固定格式輸出（學習日誌）

## 目標
- 學會用 C++ 讀取文字檔並輸出 Markdown
- 學會用命令列參數 `--in` / `--out`

## 作業分層
### Basic（必做）
- 讀取 `data/learning_log_raw.txt`
- 輸出 `daily_report.md`，包含四段：TL;DR / 今日完成 / 今日卡點 / 明日計畫

### Plus（選做）
- 如果某段沒有內容，輸出「（無）」而不是空白

### Pro（挑戰）
- 支援 `--date YYYY-MM-DD`，把日期放到標題

## 執行方式
```bash
cd week01
g++ -std=c++17 -O2 src/main.cpp -o app
./app --in data/learning_log_raw.txt --out daily_report.md
```

## 範例檔案
- `data/learning_log_raw.txt`
- `expected/daily_report.md`

## 驗收
- `daily_report.md` 格式與 `expected/daily_report.md` 類似（允許內容略不同，但結構要一致）
