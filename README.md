# OpenClaw 校園 AI×軟工工作坊（8 週）— C++ 程式設計實習版

給高中/高職「程式設計實習（C++）」使用的作業素材包（繁體中文、校園情境）。

- 主線：C++（符合實習課）
- 每週分層：Basic（全班必做）/ Plus（選做）/ Pro（挑戰）
- 每週都有：`README.md / data / expected / src / tests / rubric.md`

## 建議環境
- g++ 或 clang++（支援 C++17）
- Windows / macOS / Linux 皆可

## 快速開始（以 week01 為例）
```bash
cd week01
# 編譯
g++ -std=c++17 -O2 src/main.cpp -o app
# 執行
./app --in data/learning_log_raw.txt --out daily_report.md
```

## 每週導覽
- Week01：檔案讀寫 + 固定格式輸出（學習日誌）
- Week02：資料結構（struct/vector）+ 題庫（固定格式/簡易 JSON）
- Week03：多檔處理（批次整理筆記）
- Week04：CSV 讀取 + 統計（出席/成績報表）
- Week05：一鍵流程（讀 config，產出週報）
- Week06：錯誤處理（檔案不存在/欄位缺失/格式錯誤）
- Week07：C++ 小工具 wordcount +（選）JSON輸出
- Week08：期末整合（校園助教小幫手：摘要/重點/小測）

## Teacher Pack（私有）
- Teacher Pack（投影片大綱、解答、評分表、老師講義）已獨立為私有 repo，避免學生直接取得解答。
- 如需存取，請由課程教師/助教向維護者申請權限。
- Repo：https://github.com/13022-maker/openclaw-course-8weeks-teacher（需要權限）

## License
MIT
