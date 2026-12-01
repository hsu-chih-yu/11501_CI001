# Code Review Report: [UVa] [11461] - [Square Numbers]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11461
- **Problem Title:** Square Numbers
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=2456
- **Exam:** Week 8 Midterm — No. 2 (Easy)
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva11461.cpp](./src/uva11461.cpp)
- **Review Date:** 2026-10-28

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 多行輸入，每行兩個整數 $a$、$b$ ($0 < a \le b \le 100000$)，讀到 `0 0` 時結束。
- **預期的輸出是什麼？** 輸出區間 $[a, b]$ 內完全平方數的個數。
- **主要的規則與限制是什麼？** 區間包含兩端點；$b$ 最大為 $10^5$。
- **必須解決的核心任務是什麼？** 判斷一個整數是否為完全平方數，並計算區間內的數量。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 這題在 Week 5（[Week5_16_UVa11461](../Week5_16_UVa11461/README.md)）已經練習過，期中考時用相同的思路重新實作。
- 逐一檢查區間內每個數是否為完全平方數。

### Final Strategy

- 函式 `s(n)`：用 `round(sqrt(n))` 取得最接近的整數根 `k`，再檢查 `k * k == n`，避免浮點數誤差造成誤判。
- 主程式讀入 $a$、$b$，遇到 `0 0` 時 `break`；否則從 $a$ 到 $b$ 逐一呼叫 `s(i)` 並計數。

### Complexity Analysis

- **Time Complexity:** $O(b - a)$ 每筆測資，最多 $10^5$ 次開根號運算。
- **Space Complexity:** $O(1)$。
- **解釋為何這些複雜度滿足問題限制：** 每筆最多十萬次運算，在時間限制內可以輕鬆完成。

## 4. Pseudocode
```
START
FUNCTION s(n):
    k = round(sqrt(n))
    RETURN k * k == n

WHILE read a, b successfully:
    IF a == 0 AND b == 0 THEN BREAK
    SET ans = 0
    FOR i = a TO b:
        IF s(i) THEN ans = ans + 1
    PRINT ans
END
```
## 5. Correct Code
```cpp
#include <iostream>
#include <cmath>

using namespace std;

bool s(long long n){
    int k = round(sqrt(n));
    return (k * k == n);
}

int main(){
    int a, b;
    while(cin >> a >> b){
        int ans = 0;
        if(a == 0 && b == 0)break;
        for(int i = a; i <= b; i++){
            bool f = s(i);
            if(f) ans++;
        }
        cout << ans << "\n";
    }
    return 0;
}
```
**Why it works：**
- **關鍵條件：** `round` 將浮點數平方根四捨五入到最近整數，再以整數乘法 `k * k == n` 驗證，排除了浮點誤差；$b \le 10^5$ 時 `k * k` 不會超過 `int` 範圍。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | `1 4` | `2` | `2` | 驗證包含兩端點 (1, 4) |
| 題目範例 | `1 10` | `3` | `3` | 驗證一般區間 (1, 4, 9) |
| 最大範圍 | `1 100000` | `316` | `316` | 驗證最大範圍與效能 |

## 7. Reflection

- **根本原因：** 判斷完全平方數時直接比較 `sqrt(n)` 的浮點結果容易出錯，必須轉回整數驗證。
- **解決辦法：** 使用 `round(sqrt(n))` 搭配整數平方驗證。
- **改進：** 與 Week 5 的版本相比，這次的程式更精簡（沒有多餘的負數判斷）。若要更快，可直接用公式 $\lfloor\sqrt{b}\rfloor - \lfloor\sqrt{a-1}\rfloor$ 在 $O(1)$ 內求出答案。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 11461 / Square Numbers | Claude | 幫助整理 README.md | 獨立以範例與最大範圍測資驗證 |
