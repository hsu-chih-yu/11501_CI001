# Code Review Report: [UVa] [11462] - [Age Sort]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11462
- **Problem Title:** Age Sort
- **Problem Link:** https://onlinejudge.org/external/114/11462.pdf
- **Language / Version:** C++
- **Submission Result:** Wrong Answer (initial) → Accepted
- **Source Code (Initial/Fail):** [src/uva11462_fail.cpp](./src/uva11462_fail.cpp)
- **Source Code (Final/Accepted):** [src/uva11462.cpp](./src/uva11462.cpp)
- **Review Date:** 2026-12-07

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 多筆測資，每筆先給人數 $n$，接著 $n$ 個年齡；$n = 0$ 時結束。
- **預期的輸出是什麼？** 每筆輸出由小到大排序後的年齡，以單一空白分隔。
- **主要的規則與限制是什麼？** $n \le 2{,}000{,}000$，年齡介於 1~99；行尾不能有多餘空白。
- **必須解決的核心任務是什麼？** 大量整數排序並以正確格式輸出。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 讀進 `vector` 後用 `sort` 排序再輸出。

### Final Strategy

- 用 `vector<int>` 存年齡，`sort` 排序。
- 前 `c-1` 個數字輸出「數字 + 空白」，最後一個數字直接接換行，避免行尾空白。

### Complexity Analysis

- **Time Complexity:** $O(n \log n)$ 每筆。
- **Space Complexity:** $O(n)$。
- **解釋為何這些複雜度滿足問題限制：** 時間限制 5 秒，`sort` 兩百萬筆資料約數百毫秒。

## 4. Pseudocode
```
START
WHILE read n AND n != 0:
    READ n ages into a
    SORT a
    FOR i = 0 TO n-2: PRINT a[i] + " "
    PRINT a[n-1] + newline
END
```
## 5. Fail Code vs Correct Code

> 考試中提交 2 次：第 1 次行尾多一個空白（WA，即下方 Fail Code），第 2 次修正後 AC。

### Fail Code
```cpp
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
    int c;
    while(cin >> c && c != 0){
        vector<int> a;
        for(int i = 0; i < c; i++){
            int n;
            cin >> n;
            a.push_back(n);
        }
        sort(a.begin(), a.end());
        for(int i = 0; i < c; i++){
            cout << a[i] << " ";
        }
        cout << "\n";
    }
    return 0;
}
```
**Why it failed:**
- **技術原因：** 迴圈對每個數字都輸出 `a[i] << " "`，最後一個數字後面也多了一個空白，評測採嚴格比對，行尾空白導致 WA。
- **暴露問題的測資：** `3` / `3 1 2` → 正確輸出 `1 2 3`，錯誤程式輸出 `1 2 3 `（行尾多空白）。

### Correct Code
```cpp
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
    int c;
    while(cin >> c && c != 0){
        vector<int> a;
        for(int i = 0; i < c; i++){
            int n;
            cin >> n;
            a.push_back(n);
        }
        sort(a.begin(), a.end());
        for(int i = 0; i < c - 1; i++){
            cout << a[i] << " ";
        }
        cout << a[c-1] << "\n";
    }
    return 0;
}
```
**Why it works:**
- **關鍵條件：** 最後一個元素單獨輸出並接換行，行尾不再有空白。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | 2 筆測資 | `1 2 3 4 5`、`1 2 2 3 3` | 與預期相同（行尾無空白） | 驗證排序與輸出格式 |

## 7. Reflection

- **根本原因：** 忽略了輸出格式中「以空白分隔」代表行尾不能有空白。
- **解決辦法：** 最後一個元素分開處理。
- **改進：** 年齡只有 1~99，可改用計數排序（counting sort）達到 $O(n)$ 並省下大量記憶體；資料量高達兩百萬筆，建議加上 `ios::sync_with_stdio(false); cin.tie(nullptr);` 加速輸入輸出。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 11462 / Age Sort | Claude | 幫助分析 WA 原因與整理 README.md | 獨立比對行尾空白並以範例驗證 |
