# Code Review Report: [UVa] [10057] - [A Mid-Summer Night's Dream]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10057
- **Problem Title:** A Mid-Summer Night's Dream
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=998
- **Language / Version:** C++
- **Submission Result:** Wrong Answer (initial) → Revised
- **Source Code (Initial/Fail):** [src/uva10057_fail.cpp](./src/uva10057_fail.cpp)
- **Source Code (Final/Revised):** [src/uva10057.cpp](./src/uva10057.cpp)
- **Review Date:** 2026-12-07

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 多筆測資直到 EOF；每筆先給 $n$，接著 $n$ 個整數 $X_1 \dots X_n$。
- **預期的輸出是什麼？** 每筆輸出三個數：使 $\sum |X_i - A|$ 最小的最小 $A$；輸入中有幾個數字也能當作這樣的 $A$；共有幾個整數 $A$ 能達到最小值。
- **主要的規則與限制是什麼？** $n \le 1{,}000{,}000$，$0 \le X_i < 65536$。
- **必須解決的核心任務是什麼？** 找出中位數的範圍 $[lo, hi]$，並計算範圍內的輸入個數與整數個數。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 考試時用「平均數」作為 $A$，並用平均數是否為 `x.5` 判斷有幾個解。

### Final Strategy

- 使 $\sum |X_i - A|$ 最小的是**中位數**而不是平均數。
- 排序後：$lo = X_{(n-1)/2}$、$hi = X_{n/2}$（奇數時兩者相同，偶數時為兩個中位數）。
- 第一個輸出為 $lo$；第二個為輸入中落在 $[lo, hi]$ 的個數；第三個為 $hi - lo + 1$。

### Complexity Analysis

- **Time Complexity:** $O(n \log n)$ 每筆。
- **Space Complexity:** $O(n)$。
- **解釋為何這些複雜度滿足問題限制：** 時限 30 秒，排序一百萬筆資料綽綽有餘。

## 4. Pseudocode
```
START
WHILE read n:
    READ n numbers into s
    SORT s
    lo = s[(n-1)/2], hi = s[n/2]
    cnt = number of s[i] with lo <= s[i] <= hi
    PRINT lo, cnt, hi - lo + 1
END
```
## 5. Fail Code vs Correct Code

> 考試中提交 3 次皆為 WA（都以平均數為基礎），考後改為中位數解法（下方 Revised Code）。下方 Fail Code 為最後一次提交。

### Fail Code
```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

int main()
{
    float n;
    while(cin >> n){
        vector<int> s;
        float sum = 0;
        for(int i = 0; i < n; i++){
            int t;
            cin >> t;
            s.push_back(t);
            sum += t;
        }
        float a;
        a = sum / n;
        int thr = 1;
       
        a = floor(a);
        int total = 0;
        for(int i =0; i < n; i++){
            if(s[i] == a){
                total++;
            }
        }
        cout << a << " " << total << " " << thr << "\n";
    }
    return 0;
}
```
**Why it failed:**
- **技術原因：** 使 $\sum |X_i - A|$ 最小的是中位數，平均數只會使 $\sum (X_i - A)^2$ 最小。程式以 `floor(平均數)` 當答案，第三個輸出也固定為 1，與題意不符。
- **暴露問題的測資：** `4` / `1 3 7 9` → 正確為 `3 2 5`（3~7 之間任一整數皆可，共 5 個；輸入中 3 與 7 兩個可用），錯誤程式輸出 `5 0 1`。（題目範例的平均數恰好落在中位數附近，所以看不出錯誤。）

### Correct Code (Revised)
```cpp
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
    int n;
    while(cin >> n){
        vector<int> s;
        for(int i = 0; i < n; i++){
            int t;
            cin >> t;
            s.push_back(t);
        }
        sort(s.begin(), s.end());
        int lo = s[(n - 1) / 2];
        int hi = s[n / 2];
        int total = 0;
        for(int i = 0; i < n; i++){
            if(s[i] >= lo && s[i] <= hi){
                total++;
            }
        }
        int thr = hi - lo + 1;
        cout << lo << " " << total << " " << thr << "\n";
    }
    return 0;
}
```
**Why it works:**
- **關鍵條件：** 排序後取兩個中位數界定範圍，三個輸出都由此範圍直接計算。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | `10 10`、`1 2 2 4` | `10 2 1`、`2 2 1` | 與預期相同 | 基本功能 |
| 中位數範圍較大 | `1 3 7 9` | `3 2 5` | `3 2 5` | 驗證以中位數而非平均數（錯誤版本輸出 `5 0 1`） |

## 7. Reflection

- **根本原因：** 把「絕對值距離和最小」與「平均數」混淆。
- **解決辦法：** 改用中位數，並理解偶數個時兩中位數之間的所有整數都是解。
- **改進：** 遇到 $\sum |x - a|$ 最小化要想到中位數（與 UVa 10041 同一個觀念）；範例通過不代表演算法正確，要設計平均數與中位數不同的測資。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 10057 / A Mid-Summer Night's Dream | Claude | 幫助分析 WA 原因、撰寫修正版本與整理 README.md | 獨立以平均數與中位數不同的測資驗證修正 |
