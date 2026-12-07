# Code Review Report: [UVa] [11559] - [Event Planning]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11559
- **Problem Title:** Event Planning
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=2595
- **Exam:** Week 8 Midterm — No. 4 (Regular)
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva11559.cpp](./src/uva11559.cpp)
- **Review Date:** 2026-10-28

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 多筆測資直到 EOF。每筆第一行為參加人數 $N$ ($1 \le N \le 200$)、預算 $B$ ($1 \le B \le 500000$)、飯店數 $H$ ($1 \le H \le 18$)、可選週數 $W$ ($1 \le W \le 13$)。接著每間飯店先給每人價格 $p$，再給 $W$ 個整數代表每週的空床數。
- **預期的輸出是什麼？** 輸出在預算內能容納所有人的最低總花費；若沒有任何選擇符合，輸出 `stay home`。
- **主要的規則與限制是什麼？** 所有人必須住同一間飯店、同一週；總花費為 $N \times p$，且不能超過預算 $B$。
- **必須解決的核心任務是什麼？** 枚舉每間飯店的每一週，找出床位足夠且在預算內的最低花費。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 總花費只與飯店的價格有關（$N \times p$），週數只影響「床位夠不夠」。
- 因此只要某間飯店有任何一週床位 $\ge N$，就可以考慮它的總花費。

### Final Strategy

- 以 `mini = 500100`（大於預算上限 500000）作為「尚未找到」的初始值。
- 對每間飯店讀入價格 `cost`，再讀入 $W$ 週的床位 `p`；若 `p >= n` 且 `n * cost <= b`，就用 `n * cost` 更新最小值。
- 注意每間飯店都要讀完全部 $W$ 個數字，否則會讀錯下一間飯店的資料；程式用 `week` 保存 $W$ 原值，每間飯店重設 `w = week`。
- 最後若 `mini` 仍為初始值則輸出 `stay home`。

### Complexity Analysis

- **Time Complexity:** $O(H \times W)$ 每筆測資，最多 $18 \times 13 = 234$ 次比較。
- **Space Complexity:** $O(1)$，不需要儲存所有資料。
- **解釋為何這些複雜度滿足問題限制：** 資料量極小，運算可忽略。

## 4. Pseudocode
```
START
WHILE read n, b, h, w successfully:
    SET mini = 500100
    FOR each of h hotels:
        READ cost
        FOR each of w weeks:
            READ beds
            IF beds >= n AND n * cost <= b AND n * cost < mini THEN
                mini = n * cost
    IF mini == 500100 THEN PRINT "stay home"
    ELSE PRINT mini
END
```
## 5. Correct Code
```cpp
#include <iostream>

using namespace std;

int main(){
    int n, b, h, w;
    while(cin >> n >> b >> h >> w){
        long long mini = 500100;
        int week = w;
        while(h--){
            w = week;
            int cost;
            cin >> cost;
            while(w--){
                bool f = false;
                int p;
                cin >> p;
                if(p >= n){
                    int t = n * cost;
                    if(t <= b && t < mini){
                        mini = t;
                        f = 1;
                    }
                }
            }
        }
        if(mini == 500100){
            cout << "stay home\n";
        }else{
            cout << mini << "\n";
        }
    }
    return 0;
}
```
**Why it works：**
- **關鍵條件：** 每間飯店的每一週都完整讀入並檢查，不會讀錯資料；只有在床位足夠且不超過預算時才更新最小值。因為合法花費一定 $\le B \le 500000$，以 500100 作為哨兵值不會和真正的答案衝突。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 1 | `3 1000 2 3`，兩間飯店 | `900` | `900` | 驗證選出預算內最便宜的飯店 |
| 題目範例 2 | `5 2000 2 4`，兩間飯店 | `stay home` | `stay home` | 驗證沒有可行選擇時的輸出 |

## 7. Reflection

- **根本原因：** 這題的重點在於理解「總花費只取決於飯店價格」，以及正確讀取巢狀的輸入格式。
- **解決辦法：** 使用雙層迴圈枚舉飯店與週數，並保證每一行資料都被讀完。
- **改進：** 程式中的 `bool f` 沒有被使用，可以移除；哨兵值可以改成 `b + 1` 或 `INT_MAX`，比魔術數字 500100 更清楚。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 11559 / Event Planning | Claude | 幫助整理 README.md | 獨立以題目範例驗證輸入讀取與預算判斷 |
