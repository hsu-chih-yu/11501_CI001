# Code Review Report: [UVa] [12403] - [Save Setu]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 12403
- **Problem Title:** Save Setu
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=3834
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva12403.cpp](./src/uva12403.cpp)
- **Review Date:** 2026-12-07

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 第一行為操作數 $T$；每行為 `donate K` 或 `report`。
- **預期的輸出是什麼？** 每次 `report` 輸出目前累計的捐款總額。
- **主要的規則與限制是什麼？** $T \le 100$，$K \le 10000$。
- **必須解決的核心任務是什麼？** 累加並在指定時機輸出總和。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 用一個變數累加捐款，遇到 `report` 就輸出。

### Final Strategy

- `cin >> s` 讀指令；`donate` 再讀金額累加到 `long long c`；`report` 輸出 `c`。

### Complexity Analysis

- **Time Complexity:** $O(T)$。
- **Space Complexity:** $O(1)$。
- **解釋為何這些複雜度滿足問題限制：** 操作數很少。

## 4. Pseudocode
```
START
READ T, total = 0
REPEAT T times:
    READ cmd
    IF cmd == "donate" THEN READ k, total += k
    ELSE IF cmd == "report" THEN PRINT total
END
```
## 5. Correct Code

```cpp
#include <iostream>

using namespace std;

int main()
{
    int n;
    cin >> n;
    long long c = 0;
    while(n --){
        string s;
        cin >> s;
        if(s == "donate"){
            long long k;
            cin >> k;
            c += k;
        }else if(s == "report"){
            cout << c << "\n";
        }
    }
    return 0;
}
```
**Why it works:**
- **關鍵條件：** 逐行模擬，累計值即為答案。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | 4 個操作 | `1000`、`1500` | 與預期相同 | 驗證累加與輸出 |

## 7. Reflection

- **根本原因：** 直接模擬題。
- **解決辦法：** 累加器。
- **改進：** 依題目範圍 `int` 已足夠，使用 `long long` 更保險；建議補上 `#include <string>`。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 12403 / Save Setu | Claude | 幫助整理 README.md | 獨立以範例驗證輸出 |
