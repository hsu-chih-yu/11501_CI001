# Code Review Report: [UVa] [11875] - [Brick Game]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11875
- **Problem Title:** Brick Game
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=2986
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva11875.cpp](./src/uva11875.cpp)
- **Review Date:** 2026-12-07

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 第一行為測資數 $T$；每筆測資一行，先是隊伍人數 $N$（奇數），接著 $N$ 個依序排列（遞增或遞減）的年齡。
- **預期的輸出是什麼？** 每筆輸出 `Case i: 隊長年齡`。
- **主要的規則與限制是什麼？** 隊長是年齡位於正中間的人；年齡已排序，$N$ 為奇數。
- **必須解決的核心任務是什麼？** 取出已排序序列的中位數。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 年齡已經排序，中位數就是第 $N/2+1$ 個（1-based）。

### Final Strategy

- 讀入 $N$，計算 `ansp = n / 2 + 1`。
- 逐一讀入年齡，第 `ansp` 個即為答案。

### Complexity Analysis

- **Time Complexity:** $O(N)$ 每筆。
- **Space Complexity:** $O(1)$，不需存整個陣列。
- **解釋為何這些複雜度滿足問題限制：** $N$ 很小，線性讀取即可。

## 4. Pseudocode
```
START
READ T
FOR i = 1 TO T:
    READ N
    mid = N / 2 + 1
    FOR j = 1 TO N:
        READ t
        IF j == mid THEN ans = t
    PRINT "Case i: ans"
END
```
## 5. Correct Code

```cpp
#include <iostream>
#include <vector>

using namespace std;

int main()
{
    int c;
    cin>>c;
    for(int i = 1; i <= c; i++){
        int n;
        cin >> n;
        int ansp = n / 2 +1;
        int a;
        for(int j = 1; j <= n; j++){
            int t;
            cin >>t;
            if(j == ansp) a = t;
        }
        cout << "Case " << i << ": " << a << "\n";
    }
    return 0;
}
```
**Why it works:**
- **關鍵條件：** 序列已排序且 $N$ 為奇數，正中間的元素就是中位數，不論遞增或遞減都一樣。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | 2 筆，遞減與遞增 | `Case 1: 16`、`Case 2: 16` | 與預期相同 | 驗證兩種排序方向 |

## 7. Reflection

- **根本原因：** 題目的關鍵在「已排序」與「奇數」兩個條件，直接取中間即可。
- **解決辦法：** 邊讀邊記錄第 `n/2+1` 個元素。
- **改進：** 引入了 `<vector>` 但沒有使用，可以刪除；變數 `a` 未初始化，若輸入異常會輸出不確定的值，可初始化為 0。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 11875 / Brick Game | Claude | 幫助整理 README.md | 獨立以範例驗證輸出 |
