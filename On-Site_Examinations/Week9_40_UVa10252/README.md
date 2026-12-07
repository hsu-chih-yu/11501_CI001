# Code Review Report: [UVa] [10252] - [Common Permutation]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10252
- **Problem Title:** Common Permutation
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=1193
- **Exam:** Week 9 Advanced 1
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva10252.cpp](./src/uva10252.cpp)
- **Review Date:** 2026-11-04

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 多組測資直到 EOF，每組兩行，各為一個由小寫字母組成的字串 $a$、$b$（長度最多 1000，可能為空字串）。
- **預期的輸出是什麼？** 輸出最長的字串 $x$，使得 $x$ 的某個排列是 $a$ 的子序列、另一個排列是 $b$ 的子序列；若有多個答案，輸出字典序最小的。
- **主要的規則與限制是什麼？** 只看字母出現次數，與順序無關；輸出要按字母順序排列。
- **必須解決的核心任務是什麼？** 計算兩字串中每個字母的共同出現次數（取最小值），並由 a 到 z 輸出。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 「排列後為子序列」代表只要字母數量足夠即可，順序不重要。
- 每個字母能用的次數 = 它在 $a$ 中的次數與在 $b$ 中的次數取較小值。

### Final Strategy

- 用 `a[26][2]` 分別計算兩個字串的字母次數。
- 由 a 到 z 掃描，兩邊都還有就輸出該字母並各減一，直到其中一邊用完，等同輸出 `min(cntA, cntB)` 次。
- 由 a 到 z 輸出保證了字典序最小。

### Complexity Analysis

- **Time Complexity:** $O(|a| + |b|)$ 每組，計數與輸出都是線性。
- **Space Complexity:** $O(1)$，固定大小的計數陣列。
- **解釋為何這些複雜度滿足問題限制：** 字串長度最多 1000，運算量極小。

## 4. Pseudocode
```
START
WHILE read line a successfully:
    READ line b
    count letters of a into cnt[ch][0]
    count letters of b into cnt[ch][1]
    FOR ch = 'a' TO 'z':
        REPEAT min(cnt[ch][0], cnt[ch][1]) times:
            PRINT ch
    PRINT newline
END
```
## 5. Correct Code
```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
    string s;
    while(getline(cin, s)){
        int a[30][30] = {};
        for(char &c : s){
            a[c - 'a'][0] += 1;
        }
        getline(cin, s);
        for(char &c : s){
            a[c - 'a'][1] += 1;
        }
        for(int i = 0; i <= 26; i++){
            if(a[i][0] > 0 && a[i][1] > 0){
                char k = 'a'+i;
                while(a[i][0] > 0 && a[i][1] > 0){
                cout << k;
                a[i][0]--;
                a[i][1]--;
                }
            }
        }
        cout << '\n';
    }

    return 0;
}
```
**Why it works：**
- **關鍵條件：** 共同排列的最大長度由每個字母在兩字串中的最小次數決定；按 a→z 順序輸出即為字典序最小的答案，空字串時自然輸出空行。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | `pretty` / `women` | `e` | `e` | 驗證單一共同字母 |
| 題目範例 | `walking` / `down` | `nw` | `nw` | 驗證按字母順序輸出 |
| 題目範例 | `the` / `street` | `et` | `et` | 驗證多個共同字母 |

## 7. Reflection

- **根本原因：** 題目看似與排列、子序列有關，本質其實是字母計數取交集。
- **解決辦法：** 雙計數陣列取最小值，由小到大輸出。
- **改進：** 迴圈 `i <= 26` 多跑了一格（只需 0~25），因陣列開 30 格所以沒有越界，但應改為 `i < 26`；若輸入含非小寫字母（例如 Windows 的 `\r`），`c - 'a'` 會變成負索引，可先檢查 `'a' <= c && c <= 'z'`。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 10252 / Common Permutation | Claude | 幫助整理 README.md | 獨立以範例驗證計數取最小值的邏輯 |
