# Code Review Report: [UVa] [10062] - [Tell me the frequencies!]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10062
- **Problem Title:** Tell me the frequencies!
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=1003
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva10062.cpp](./src/uva10062.cpp)
- **Review Date:** 2026-11-04

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 多行文字直到 EOF，每行最多 1000 個字元。
- **預期的輸出是什麼？** 對每一行，輸出每個出現過的字元的「ASCII 碼 + 空白 + 出現次數」；不同測資之間以空行分隔。
- **主要的規則與限制是什麼？** 依出現次數由少到多排序；次數相同時，ASCII 碼大的先輸出。字元範圍為 ASCII 32~127。
- **必須解決的核心任務是什麼？** 字元計數，並依「次數遞增、ASCII 遞減」的順序輸出。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 與 UVa 10008 類似，用陣列 `a[130]` 以 ASCII 碼當索引計數。
- 只是排序方向相反：次數由小到大、同次數時 ASCII 由大到小。

### Final Strategy

- 每行用 `getline` 讀入並重設計數陣列，對每個字元 `a[c]++`。
- 找出上限 `m`，外層 `i` 從 1 到 `m`（次數遞增），內層 `j` 從 128 往下到 31（ASCII 遞減），輸出 `a[j] == i` 的字元。
- 每筆測資後輸出一個空行。

### Complexity Analysis

- **Time Complexity:** $O(L + 98 \times m)$ 每行，$L \le 1000$ 為行長。
- **Space Complexity:** $O(1)$，固定大小的計數陣列。
- **解釋為何這些複雜度滿足問題限制：** 每行運算量極小。

## 4. Pseudocode
```
START
WHILE read line s successfully:
    SET count[...] = 0
    FOR each char c in s:
        count[c]++
    SET m = upper bound of counts
    FOR i = 1 TO m:
        FOR j = 128 DOWNTO 31:
            IF count[j] == i THEN PRINT j + " " + i
    PRINT blank line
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
        int a[130] = {};


        for(char &c : s){

            a[c]++;

        }
        int m = 0;
        for(int i = 30; i <= 128; i++){
            if(m < a[i]){
                m = i;
            }
        }

        for(int i = 1; i <= m; i++){
            for(int j = 128; j > 30; j--){
                if(a[j] == i){
                    cout << j << " " << i << "\n";
                }
            }
        }
        cout << "\n";
    }



    return 0;
}
```
**Why it works：**
- **關鍵條件：** 外層依次數遞增、內層依 ASCII 遞減掃描，輸出順序自然符合題目的排序規則，不需要額外排序。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | `AAABBC` | `67 1`、`66 2`、`65 3` | `67 1`、`66 2`、`65 3` | 驗證次數遞增排序 |
| 題目範例 | `122333` | `49 1`、`50 2`、`51 3` | `49 1`、`50 2`、`51 3` | 驗證數字字元計數 |

## 7. Reflection

- **根本原因：** 這題與 UVa 10008 是同一類「計數 + 依規則排序輸出」的題目。
- **解決辦法：** 用雙層迴圈依規則掃描，取代排序。
- **改進：** 這份程式雖然 AC，但有幾個潛在問題：
  1. 找上限時寫成 `m = i`（記錄的是 ASCII 碼而不是次數），與 10008 的 WA 是同一個錯誤。這裡沒出錯是因為 `i` 是從 1 往上掃到 `m`，只要最大次數不超過該字元的 ASCII 碼（約 32~127）就不會漏掉；但一行最多 1000 字元，若某字元出現超過 127 次就會漏印。應改為 `m = a[i]`。
  2. 題目要求測資「之間」空一行，程式卻在每筆後面都輸出空行（最後一筆也有），在較嚴格的評測下可能判錯。
  3. `a[c]` 若遇到非 ASCII 字元（負值的 `char`）會存取陣列負索引；另外 `getline` 讀到 Windows 換行時會留下 `\r`（ASCII 13），也會被計入。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 10062 / Tell me the frequencies! | Claude | 幫助整理 README.md 並檢查潛在問題 | 獨立以範例驗證排序規則 |
