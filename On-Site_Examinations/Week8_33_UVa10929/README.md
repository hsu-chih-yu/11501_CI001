# Code Review Report: [UVa] [10929] - [You can say 11]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10929
- **Problem Title:** You can say 11
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=1870
- **Exam:** Week 8 Midterm — No. 5 (Regular)
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva10929.cpp](./src/uva10929.cpp)
- **Review Date:** 2026-10-28

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 多行輸入，每行一個正整數，最多可達 1000 位數；讀到 `0` 時結束。
- **預期的輸出是什麼？** 輸出 `N is a multiple of 11.` 或 `N is not a multiple of 11.`，其中 $N$ 為原本輸入的數字。
- **主要的規則與限制是什麼？** 數字長達 1000 位，無法存進任何整數型態。
- **必須解決的核心任務是什麼？** 不使用大數運算，判斷超長數字是否為 11 的倍數。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 數字最多 1000 位，`long long` 也放不下，所以必須逐位處理。
- 利用 11 的倍數判別法：**奇數位數字和與偶數位數字和的差**是 11 的倍數，則原數就是 11 的倍數。

### Final Strategy

- 用 `cin >> c` 讀第一個非空白字元，若為 `'0'` 則結束；否則作為第一位加入 `a`（奇數位和）。
- 之後用 `getchar()` 逐字元讀到換行為止，以 `t` 正負交替決定加到 `b`（偶數位和）或 `a`（奇數位和）。
- 同時把讀到的字元串成字串 `s`，用來原樣輸出。
- 最後判斷 `(b - a) % 11 == 0`。

### Complexity Analysis

- **Time Complexity:** $O(L)$ 每筆測資，$L$ 為數字位數（最多 1000），每個字元處理一次。
- **Space Complexity:** $O(L)$，用字串 `s` 保存原數字以便輸出。
- **解釋為何這些複雜度滿足問題限制：** 每筆最多 1000 個字元，運算量極小。

## 4. Pseudocode
```
START
WHILE read first char c AND c != '0':
    a = digit(c), b = 0, s = c, t = -1
    c = next char
    WHILE c != newline:
        IF t > 0 THEN a = a + digit(c)
        ELSE b = b + digit(c)
        t = -t
        append c to s
        c = next char
    IF (b - a) % 11 == 0 THEN PRINT s + " is a multiple of 11."
    ELSE PRINT s + " is not a multiple of 11."
END
```
## 5. Correct Code
```cpp
#include <iostream>
#include <string>

using namespace std;

int main(){
    char c;
    while(cin >> c && c != '0'){
        int a = c - '0';
        string s ="";
        if(c != '\n')s += c;
        int b = 0;
        int t = -1;
        c = getchar();
        if(c != '\n')s += c;
        while(c != '\n'){
            if(t > 0){
                a += c - '0';
                t *= -1;
            }else{
                b += c - '0';
                t *= -1;
            }
            c = getchar();
            if(c != '\n')s += c;
        }
        int ans = b - a;
        if(ans % 11 == 0){
            cout << s << " is a multiple of 11.\n";
        }else{
            cout << s <<" is not a multiple of 11.\n";

        }
    }

    return 0;
}
```
**Why it works：**
- **關鍵條件：** 因為 $10 \equiv -1 \pmod{11}$，數字各位依位置交替帶正負號相加後的和，與原數對 11 同餘；因此只要奇偶位和的差為 11 的倍數，原數就是 11 的倍數，完全不需要大數運算。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | `112233` | `is a multiple of 11.` | `is a multiple of 11.` | 驗證判別法 |
| 題目範例 | `30800` | `is a multiple of 11.` | `is a multiple of 11.` | 驗證含 0 的數字 |
| 題目範例 | `2937` | `is a multiple of 11.` | `is a multiple of 11.` | 驗證差為 0 的情況 |
| 題目範例 | `323455693` | `is a multiple of 11.` | `is a multiple of 11.` | 驗證奇數位數長度 |
| 非倍數 | `112234` | `is not a multiple of 11.` | `is not a multiple of 11.` | 驗證否定輸出 |

## 7. Reflection

- **根本原因：** 超長數字無法用整數型態儲存，需要用數學性質逐位處理。
- **解決辦法：** 使用 11 的倍數判別法（奇偶位差）。
- **改進：** 混用 `cin` 與 `getchar()` 逐字元讀取行尾，遇到行尾多餘空白或 Windows 的 `\r\n` 時容易出錯（與 Week 5 的 UVa 11827 同類問題）。更穩健的寫法是 `while (cin >> s && s != "0")` 直接讀整個字串，再用 `for` 迴圈依索引奇偶加總，也能順便處理字串輸出。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 10929 / You can say 11 | Claude | 幫助整理 README.md | 獨立推導 11 倍數判別法並以範例驗證 |
