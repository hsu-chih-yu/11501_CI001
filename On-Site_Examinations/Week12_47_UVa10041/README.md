# Code Review Report: [UVa] [10041] - [Vito's Family]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10041
- **Problem Title:** Vito's Family
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=982
- **Language / Version:** C++
- **Submission Result:** Wrong Answer (initial) → Revised
- **Source Code (Initial/Fail):** [src/uva10041_fail.cpp](./src/uva10041_fail.cpp)
- **Source Code (Final/Revised):** [src/uva10041.cpp](./src/uva10041.cpp)
- **Review Date:** 2026-12-07

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 第一行為測資數；每筆測資先給親戚數 $r$，接著 $r$ 個親戚住的門牌號碼 $s_i$。
- **預期的輸出是什麼？** 每筆輸出 Vito 新家到所有親戚家距離總和的最小值。
- **主要的規則與限制是什麼？** $0 < r < 500$，$0 < s_i < 30000$；距離為 $|s_i - s_j|$。
- **必須解決的核心任務是什麼？** 找出使 $\sum |s_i - x|$ 最小的 $x$（中位數），並計算總距離。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 距離總和最小的位置是中位數；偶數個時取兩個中位數的平均值。

### Final Strategy

- 排序後直接取 `a[n/2]` 當作新家位置（偶數個時，兩個中位數之間任一點的距離總和都相同，取其中一個即可）。
- 全部使用整數運算：`int m`、`long long d`，避免浮點數造成的截斷誤差。

### Complexity Analysis

- **Time Complexity:** $O(r \log r)$ 每筆。
- **Space Complexity:** $O(r)$。
- **解釋為何這些複雜度滿足問題限制：** $r < 500$，排序非常快。

## 4. Pseudocode
```
START
READ T
REPEAT T times:
    READ r and r house numbers into a
    SORT a
    m = a[r / 2]
    d = sum of |a[i] - m|
    PRINT d
END
```
## 5. Fail Code vs Correct Code

> 考試中提交 4 次皆為 WA（嘗試過偶數取平均、只取 `a[n/2]`、把 `d` 改成 `long long` 等組合，但 `m` 一直是 `float`），考後修正為下方 Revised Code。下方 Fail Code 為最後一次提交。

### Fail Code
```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

int main()
{
    int c;
    cin >> c;
    while(c--){
        vector<int> a;
        int n;
        cin >> n;

        for(int i = 0; i < n; i++){
            int b;
            cin >> b;
            a.push_back(b);
        }
        sort(a.begin(), a.end());
        float m;
        if(n % 2 == 1){
            m = a[n / 2];
        }else{
            m = (a[n/2] + a[n/2-1])/ 2.0;
        }
        long long d = 0;
        for(int i = 0; i < n; i++){
            d += abs(a[i] - m);
        }
        cout << d << "\n";
    }
    return 0;
}
```
**Why it failed:**
- **技術原因：** `m` 宣告為 `float`，偶數個時 `m` 會是 `x.5`，`abs(a[i] - m)` 得到 `x.5` 的浮點數；而 `d += ...` 中 `d` 是 `long long`，每次相加後都會被**截斷**成整數，每一項各損失 0.5，總和因此偏小。
- **暴露問題的測資：** `4 1 2 3 4` → 正確答案為 4（中位數取 2 或 3：$1+0+1+2 = 4$），錯誤程式以 2.5 為中心，每次累加都被截斷，輸出 2。
- **補充：** 其他幾次提交（只取 `a[n/2]`）雖然每一項都是整數，但仍以 `float` 計算，屬於不必要的浮點運算風險；修正版改為完全整數運算。

### Correct Code (Revised)
```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>

using namespace std;

int main()
{
    int c;
    cin >> c;
    while(c--){
        vector<int> a;
        int n;
        cin >> n;

        for(int i = 0; i < n; i++){
            int b;
            cin >> b;
            a.push_back(b);
        }
        sort(a.begin(), a.end());
        int m = a[n / 2];
        long long d = 0;
        for(int i = 0; i < n; i++){
            d += abs(a[i] - m);
        }
        cout << d << "\n";
    }
    return 0;
}
```
**Why it works:**
- **關鍵條件：** 中位數取 `a[n/2]`（整數），距離總和以 `long long` 整數累加，沒有任何浮點截斷。偶數個時取任一個中位數，距離總和都相同，不需要取平均。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | `2 2 4`、`3 2 4 6` | `2`、`4` | `2`、`4` | 基本功能 |
| 偶數個親戚 | `4 1 2 3 4` | `4` | `4` | 驗證偶數情況（錯誤版本輸出 `2`） |

## 7. Reflection

- **根本原因：** 誤以為偶數個時必須取「兩個中位數的平均」，因而引入浮點數，又在整數累加時被截斷。
- **解決辦法：** 理解「兩中位數之間任一點的距離總和皆相同」，直接取整數中位數並全程用整數計算。
- **改進：** 答案必為整數的題目，盡量全程使用整數運算；混用 `float` 與整數時要注意每一次隱式轉型。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 10041 / Vito's Family | Claude | 幫助分析 WA 原因、撰寫修正版本與整理 README.md | 獨立以偶數個親戚的測資驗證修正 |
