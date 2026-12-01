# Code Review Report: [UVa] [10008] - [What's Cryptanalysis?]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10008
- **Problem Title:** What's Cryptanalysis?
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=949
- **Language / Version:** C++
- **Submission Result:** Wrong Answer (initial) → Revised
- **Source Code (Initial/Fail):** [src/uva10008_fail.cpp](./src/uva10008_fail.cpp)
- **Source Code (Final/Revised):** [src/uva10008.cpp](./src/uva10008.cpp)
- **Review Date:** 2026-11-04

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 第一行為行數 $n$，接下來 $n$ 行文字。
- **預期的輸出是什麼？** 統計所有行中每個英文字母（不分大小寫）出現的次數，每行輸出「大寫字母 + 空白 + 次數」。
- **主要的規則與限制是什麼？** 依次數由多到少排序；次數相同時依字母順序（A→Z）；沒有出現的字母不輸出。
- **必須解決的核心任務是什麼？** 字母計數，並依「次數遞減、字母遞增」的順序輸出。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 用陣列 `a[130]`，以字元的 ASCII 碼當索引計數；先用 `toupper` 統一轉成大寫。
- 找出最大次數 `m`，再從 `m` 往下到 1，每個次數都從 A 掃到 Z，輸出次數相符的字母，就能自動符合排序規則。

### Final Strategy

- 讀入行數後用 `cin.ignore()` 吃掉換行，再用 `getline` 讀每一行。
- 對每個字母 `toupper` 後 `a[c]++`。
- 找最大值時必須記錄「次數」`m = a[i]`，而不是「字母的索引」`m = i`。
- 從 `i = m` 往下到 1，內層 `j` 從 65 (A) 到 90 (Z)，輸出 `a[j] == i` 的字母。

### Complexity Analysis

- **Time Complexity:** $O(L + 26 \times M)$，$L$ 為所有文字總長度，$M$ 為最大出現次數。
- **Space Complexity:** $O(1)$，固定大小的計數陣列。
- **解釋為何這些複雜度滿足問題限制：** 輸入文字量不大，計數與輸出都很快。

## 4. Pseudocode
```
START
READ n, consume newline
SET count[...] = 0
REPEAT n times:
    READ line s
    FOR each char c in s:
        IF c is letter THEN count[toupper(c)]++
SET m = max of count['A'..'Z']
FOR i = m DOWNTO 1:
    FOR j = 'A' TO 'Z':
        IF count[j] == i THEN PRINT j + " " + i
END
```
## 5. Fail Code vs Correct Code

### Fail Code
```cpp
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main()
{
    int c;
    int a[130] = {0};
    cin >> c;
    cin.ignore();
    while(c--){
        string s;
        getline(cin, s);

        for(char &c : s){
            if(isalpha(c)){
                c = toupper(c);
                a[c]++;
            }
        }
    }

    int m = 0;
    for(int i = 65; i <= 90; i++){
        if(m < a[i]){
            m = i;
        }
    }
    for(int i = m; i > 0; i--){
        for(int j = 65; j <= 90; j++){
            if(a[j] == i){
                char k = j;
                cout << k << " " << i << "\n";
            }
        }
    }
    return 0;
}
```
**Why it failed:**
- **技術原因：** 找最大值時寫成 `m = i`，存到的是「出現最多次的字母的 ASCII 碼」（65~90），而不是「最大次數」。之後的輸出迴圈從 `i = m` 開始往下，因此任何出現次數超過該 ASCII 碼的字母都不會被輸出；即使次數不大，`m < a[i]` 的比較也是拿索引和次數比，邏輯錯誤。
- **暴露問題的測資：** 一行 100 個 `a` 加上 95 個 `b` → 正確應輸出 `A 100`、`B 95`，錯誤程式什麼都沒輸出（`m = 66`，從 66 往下找不到任何次數相符的字母）。

### Correct Code
```cpp
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main()
{
    int c;
    int a[130] = {0};
    cin >> c;
    cin.ignore();
    while(c--){
        string s;
        getline(cin, s);

        for(char &c : s){
            if(isalpha(c)){
                c = toupper(c);
                a[c]++;
            }
        }
    }

    int m = 0;
    for(int i = 65; i <= 90; i++){
        if(m < a[i]){
            m = a[i];
        }
    }
    for(int i = m; i > 0; i--){
        for(int j = 65; j <= 90; j++){
            if(a[j] == i){
                char k = j;
                cout << k << " " << i << "\n";
            }
        }
    }
    return 0;
}
```
**Why it works:**
- **關鍵條件：** 將 `m = i` 改為 `m = a[i]`，`m` 正確代表最大出現次數，輸出迴圈從最大次數往下掃，涵蓋所有出現過的字母；內層由 A 到 Z 掃描，保證次數相同時依字母順序輸出。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | 3 行範例文字 | `S 7`、`T 6`、`I 5`…`Y 1` | 與預期相同 | 驗證排序規則與大小寫合併 |
| 次數很大 | 100 個 `a` + 95 個 `b` | `A 100`、`B 95` | `A 100`、`B 95` | 驗證最大值為次數而非索引（錯誤版本無輸出） |

## 7. Reflection

- **根本原因：** 找最大值時混淆了「索引」與「值」，題目範例的次數都很小所以沒發現。
- **解決辦法：** 改為記錄 `a[i]` 的值。
- **改進：** 寫「找最大值」時要先想清楚要的是「最大的值」還是「最大值所在的位置」，並設計次數很大的測資驗證。另外 `for(char &c : s)` 與外層的 `int c` 同名，容易混淆，建議改名。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 10008 / What's Cryptanalysis? | Claude | 幫助分析 WA 原因與整理 README.md | 獨立以大次數測資驗證修正 |
