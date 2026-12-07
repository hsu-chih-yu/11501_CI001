# Code Review Report: [UVa] [10684] - [The Jackpot]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10684
- **Problem Title:** The Jackpot
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=1625
- **Language / Version:** C++
- **Submission Result:** Wrong Answer (initial) → Revised
- **Source Code (Initial/Fail):** [src/uva10684_fail.cpp](./src/uva10684_fail.cpp)
- **Source Code (Final/Revised):** [src/uva10684.cpp](./src/uva10684.cpp)
- **Review Date:** 2026-12-07

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 多筆測資，每筆先給下注次數 $N$，接著 $N$ 個整數（正為贏、負為輸）；$N = 0$ 結束。
- **預期的輸出是什麼？** 輸出最大連續區間和：`The maximum winning streak is X.`；若沒有正的區間和，輸出 `Losing streak.`。
- **主要的規則與限制是什麼？** $N \le 10000$，每次輸贏的絕對值不超過 1000。
- **必須解決的核心任務是什麼？** 最大子陣列和（Maximum Subarray Sum）。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 考試時把「連勝」理解成連續的正數，只要遇到輸（非正數）就把累計歸零。

### Final Strategy

- 使用 Kadane 演算法：`t` 為以目前位置結尾的最大和，`t += k`，若 `t < 0` 則歸零；`m` 記錄 `t` 的最大值。
- 區間中**可以包含輸的局**，只要整體和仍為正就該繼續累加。

### Complexity Analysis

- **Time Complexity:** $O(N)$ 每筆。
- **Space Complexity:** $O(1)$。
- **解釋為何這些複雜度滿足問題限制：** 線性掃描即可。

## 4. Pseudocode
```
START
WHILE read N AND N > 0:
    best = 0, cur = 0
    REPEAT N times:
        READ k
        cur = cur + k
        IF cur < 0 THEN cur = 0
        best = max(best, cur)
    IF best <= 0 THEN PRINT "Losing streak."
    ELSE PRINT "The maximum winning streak is best."
END
```
## 5. Fail Code vs Correct Code

> 考試中提交 2 次皆為 WA，考後改為 Kadane 演算法（下方 Revised Code）。下方 Fail Code 為最後一次提交。

### Fail Code
```cpp
#include <iostream>
#include <set>
#include <algorithm>
#include <cmath>

using namespace std;

int main()
{
    int n;
    while(cin >> n && n > 0){
        int m = -1;
        int t = -1;
        for(int i = 0; i < n; i++){
            int k;
            cin >> k;
            if(k > 0){
                if(t == -1){
                    t = k;
                }else{
                    t += k;
                }
                if(m < t) m = t;
            }else{
                if(t > 0){
                    if(m < t) m = t;
                    t = -1;
                }
            }
        }
        if(m <= 0){
            cout << "Losing streak.\n";
        }else{
            cout << "The maximum winning streak is " << m << ".\n";
        }
    }
    return 0;
}
```
**Why it failed:**
- **技術原因：** 遇到任何輸的局（`k <= 0`）就把累計 `t` 重設，因此只計算「連續正數」的和。但題目要的是最大連續區間和，區間中可以有輸的局，只要後面贏回來更多。
- **暴露問題的測資：** `5 -1 -1 5` → 正確為 8（整段 $5-1-1+5$），錯誤程式輸出 5。（題目範例中 `12 -4 -10 4 9` 的最佳解剛好是 `4 9 = 13`，與連續正數的結果相同，所以看不出錯誤。）

### Correct Code (Revised)
```cpp
#include <iostream>

using namespace std;

int main()
{
    int n;
    while(cin >> n && n > 0){
        int m = 0;
        int t = 0;
        for(int i = 0; i < n; i++){
            int k;
            cin >> k;
            t += k;
            if(t < 0) t = 0;
            if(m < t) m = t;
        }
        if(m <= 0){
            cout << "Losing streak.\n";
        }else{
            cout << "The maximum winning streak is " << m << ".\n";
        }
    }
    return 0;
}
```
**Why it works:**
- **關鍵條件：** Kadane 演算法只在累計和變成負數時才重新開始，保留「先小輸、再大贏」的區間。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | `12 -4 -10 4 9`、`-2 -1 -2` | `13`、`Losing streak.` | 與預期相同 | 基本功能 |
| 區間含輸局 | `5 -1 -1 5` | `8` | `8` | 驗證可跨越輸局（錯誤版本輸出 `5`） |

## 7. Reflection

- **根本原因：** 誤解題意，把「最大連勝金額」當成「連續贏的局」。
- **解決辦法：** 改用最大子陣列和的 Kadane 演算法。
- **改進：** 讀到「連續區間的最大和」時要想到 Kadane；並設計「中間有小負數」的測資驗證。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 10684 / The Jackpot | Claude | 幫助分析 WA 原因、撰寫修正版本與整理 README.md | 獨立以含輸局的測資驗證修正 |
