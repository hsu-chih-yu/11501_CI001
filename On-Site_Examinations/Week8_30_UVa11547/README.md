# Code Review Report: [UVa] [11547] - [Automatic Answer]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11547
- **Problem Title:** Automatic Answer
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=2542
- **Exam:** Week 8 Midterm — No. 1 (Easy)
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva11547.cpp](./src/uva11547.cpp)
- **Review Date:** 2026-10-28

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 第一行為測資筆數 $t$，接下來每行一個整數 $n$ ($-1000 \le n \le 1000$)。
- **預期的輸出是什麼？** 將 $n$ 依序乘以 567、除以 9、加 7492、乘以 235、除以 47、減 498 後，輸出結果的「十位數」數字。
- **主要的規則與限制是什麼？** 除法為整數除法；結果可能為負數，十位數要取絕對值輸出。
- **必須解決的核心任務是什麼？** 照題目步驟模擬計算，並正確取出（可能為負數的）十位數。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 題目就是一連串固定的四則運算，直接照順序模擬即可。
- 數值最大約 $1000 \times 567 \times 235 \approx 1.3 \times 10^8$，`int` 也放得下，但保險起見使用 `long long`。

### Final Strategy

- 依題目順序執行 `*567`、`/9`、`+7492`、`*235`、`/47`、`-498`。
- 取十位數：`n / 10` 去掉個位數，再 `% 10` 取出十位數。
- C++ 中負數取餘數結果也是負的（例如 `-23 / 10 % 10 = -2`），所以若結果小於 0 就乘以 -1。
- 程式中 `0 <= n < 10` 時直接輸出 `0` 的判斷，其實一般流程也會得到 0，屬於多餘但無害的特判。

### Complexity Analysis

- **Time Complexity:** $O(1)$ 每筆測資，只做固定次數的運算。
- **Space Complexity:** $O(1)$。
- **解釋為何這些複雜度滿足問題限制：** 每筆測資常數時間，運算量極小。

## 4. Pseudocode
```
START
READ t
WHILE t > 0:
    READ n
    n = n * 567 / 9 + 7492
    n = n * 235 / 47 - 498
    tens = (n / 10) % 10
    IF tens < 0 THEN tens = -tens
    PRINT tens
    t = t - 1
END
```
## 5. Correct Code
```cpp
#include <iostream>

using namespace std;

int main(){
    int c;
    cin >> c;
    while(c--){
        long long n;
        cin >> n;
        n *= 567;
        n /= 9;
        n += 7492;
        n *= 235;
        n /= 47;
        n -= 498;
        if(n > -1 && n < 10){
            cout << "0\n";
            continue;
        }
        n /=10;
        n = n % 10;
        if(n <0) n *= -1;
        cout << n << "\n";
    }
    return 0;
}
```
**Why it works：**
- **關鍵條件：** 完全依題目的運算順序使用整數除法模擬；`/10 %10` 取出十位數，再處理負數餘數為負的情況，確保輸出為 0~9。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | `637` | `1` | `1` | 驗證正數的運算流程 |
| 題目範例 | `-120` | `3` | `3` | 驗證負數十位數取絕對值 |
| 邊界值 | `-1000` | `3` | `3` | 驗證最小輸入 |
| 邊界值 | `1000` | `6` | `6` | 驗證最大輸入不溢位 |

## 7. Reflection

- **根本原因：** 本題是純模擬題，關鍵在於整數除法的順序與負數取餘數的行為。
- **解決辦法：** 依序模擬，最後對十位數取絕對值。
- **改進：** `n > -1 && n < 10` 的特判可以移除，直接寫 `cout << abs(n / 10 % 10)` 會更簡潔；也要記得 C++ 的 `%` 對負數會得到負的餘數。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 11547 / Automatic Answer | Claude | 幫助整理 README.md | 獨立以題目範例與上下界測資驗證 |
