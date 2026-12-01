# Code Review Report: [UVa] [494] - [Kindergarten Counting Game]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 494
- **Problem Title:** Kindergarten Counting Game
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=435
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva494.cpp](./src/uva494.cpp)
- **Review Date:** 2026-11-04

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 多行文字直到 EOF，每行可能包含字母、數字、空白與標點符號。
- **預期的輸出是什麼？** 每行輸出一個整數，代表該行的「單字」數量。
- **主要的規則與限制是什麼？** 單字定義為「連續的英文字母（大小寫皆可）」，任何非字母字元（空白、數字、標點）都會把單字切開。
- **必須解決的核心任務是什麼？** 逐字元掃描，計算連續字母區段的數量。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 不能只用空白切割，因為像 `tot.`、`Heh...` 這類標點也會分隔單字，例如 `a-b` 算兩個單字。
- 只要計算「從非字母進入字母」的次數，就是單字數。

### Final Strategy

- 用 `getline` 讀入整行。
- 以布林值 `f` 記錄目前是否在單字內：
  - 若 `f` 為 false 且遇到字母，代表新單字開始，`ans++` 並設 `f = true`。
  - 若 `f` 為 true 且遇到非字母，代表單字結束，設 `f = false`。
- 每行處理完輸出 `ans`。

### Complexity Analysis

- **Time Complexity:** $O(L)$ 每行，$L$ 為該行長度，每個字元檢查一次。
- **Space Complexity:** $O(L)$，儲存一整行字串。
- **解釋為何這些複雜度滿足問題限制：** 線性掃描，速度極快。

## 4. Pseudocode
```
START
WHILE read line s successfully:
    SET ans = 0, inWord = false
    FOR each char c in s:
        IF NOT inWord AND c is letter THEN
            inWord = true
            ans = ans + 1
        ELSE IF inWord AND c is not letter THEN
            inWord = false
    PRINT ans
END
```
## 5. Correct Code
```cpp
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main()
{
    string s;

    while(getline(cin,s)){
        int ans = 0;
        bool f = false;
        for(char &c : s){
            if(!f && isalpha(c)){
                f = true;
                ans++;
            }else if(f && !isalpha(c)){
                f = false;
            }
        }
        cout << ans << endl;
    }
    return 0;
}
```
**Why it works：**
- **關鍵條件：** 每個單字都恰好有一個「由非字母（或行首）進入字母」的位置，用狀態 `f` 計算這個轉換次數，就能正確數出單字數，不受空白、數字或標點影響。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | `Meep Meep!` | `2` | `2` | 驗證標點不影響計數 |
| 題目範例 | `I tot I taw a putty tat.` | `7` | `7` | 驗證一般句子 |
| 題目範例 | `Shsssssssssssh ... I am hunting wabbits. Heh Heh Heh Heh ...` | `9` | `9` | 驗證連續標點與多個空白 |

## 7. Reflection

- **根本原因：** 題目的「單字」定義和一般以空白切割不同，需要仔細看定義。
- **解決辦法：** 使用狀態變數追蹤是否位於單字中。
- **改進：** `isalpha` 遇到非 ASCII 字元（負值的 `char`）是未定義行為，較嚴謹的寫法是 `isalpha((unsigned char)c)`。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 494 / Kindergarten Counting Game | Claude | 幫助整理 README.md | 獨立以範例驗證狀態轉換計數 |
