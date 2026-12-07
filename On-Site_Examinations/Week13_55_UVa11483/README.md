# Code Review Report: [UVa] [11483] - [Code Creator]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11483
- **Problem Title:** Code Creator
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=2478
- **Language / Version:** C++
- **Submission Result:** Wrong Answer (initial) → Revised
- **Source Code (Initial/Fail):** [src/uva11483_fail.cpp](./src/uva11483_fail.cpp)
- **Source Code (Final/Revised):** [src/uva11483.cpp](./src/uva11483.cpp)
- **Review Date:** 2026-12-07

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 多筆測資，每筆先給行數 $n$，接著 $n$ 行文字；$n = 0$ 結束。
- **預期的輸出是什麼？** 對每筆輸出 `Case k:`，接著一段 C 程式碼，執行後會印出這 $n$ 行文字。
- **主要的規則與限制是什麼？** 每行文字輸出成 `printf("...\n");`，其中 `"` 要轉成 `\"`、`\` 要轉成 `\\`；程式碼結尾固定為 `printf("\n");`、`return 0;`、`}`。
- **必須解決的核心任務是什麼？** 依固定格式輸出程式碼，並對特殊字元做跳脫。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 用 `printf` 輸出固定的程式開頭與結尾，中間逐字元處理每一行：遇到 `"` 或 `\` 就在前面加反斜線。

### Final Strategy

- 讀入 $n$ 後 `cin.ignore()`，再用 `getline` 讀每一行。
- 輸出 `Case %d:`（**冒號後面不能有空白**）與固定的程式開頭。
- 逐字元輸出，`"` → `\"`、`\` → `\\`，行尾補上 `\n");`，最後輸出固定結尾。

### Complexity Analysis

- **Time Complexity:** $O(L)$，$L$ 為文字總長度。
- **Space Complexity:** $O(1)$（不計輸入字串）。
- **解釋為何這些複雜度滿足問題限制：** 資料量很小。

## 4. Pseudocode
```
START
k = 1
WHILE read n AND n != 0:
    PRINT "Case k:" and program header
    REPEAT n times:
        READ line s
        PRINT 'printf("'
        FOR each c in s:
            IF c is '"' OR c is '\' THEN PRINT '\' + c ELSE PRINT c
        PRINT '\n");'
    PRINT 'printf("\n");', "return 0;", "}"
    k++
END
```
## 5. Fail Code vs Correct Code

> 考試中提交 3 次皆為 WA：第 1 次沒處理反斜線，第 2、3 次（即下方 Fail Code）已處理 `"` 與 `\`，但仍 WA。考後找到原因並修正為下方 Revised Code。

### Fail Code
```cpp
#include <iostream>
#include <string>

using namespace std;

int main()
{
    int n;
    int cases = 1;
    //cout<< "\\\"";
    //printf("\\\\\n");
    while(cin >> n && n != 0){
        cin.ignore();
        printf("Case %d: \n#include<string.h>\n#include<stdio.h>\nint main()\n{\n", cases);
        while(n --){
            string s;
            getline(cin,s);
            string a = "";
            printf("printf(\"");
            for(char c: s){
                if(c == '"'){
                    cout<< "\\\"";
                }else if(c == '\\'){
                    cout<< "\\\\";
                }else{
                    cout << c;
                }

            }
            cout << "\\" << "n\");\n";
        }
        printf("printf(\"\\");
        printf("n\");\nreturn 0;\n}\n");
        cases++;
    }
    return 0;
}
```
**Why it failed:**
- **技術原因：** 輸出格式寫成 `"Case %d: \n"`，冒號後面多了一個空白，評測採嚴格比對，每一筆的第一行都不符，因此整題 WA；跳脫字元的處理本身是正確的。
- **暴露問題的測資：** 題目範例即可看出：正確第一行為 `Case 1:`，錯誤程式輸出 `Case 1: `（行尾多空白）。

### Correct Code (Revised)
```cpp
#include <iostream>
#include <string>

using namespace std;

int main()
{
    int n;
    int cases = 1;
    //cout<< "\\\"";
    //printf("\\\\\n");
    while(cin >> n && n != 0){
        cin.ignore();
        printf("Case %d:\n#include<string.h>\n#include<stdio.h>\nint main()\n{\n", cases);
        while(n --){
            string s;
            getline(cin,s);
            string a = "";
            printf("printf(\"");
            for(char c: s){
                if(c == '"'){
                    cout<< "\\\"";
                }else if(c == '\\'){
                    cout<< "\\\\";
                }else{
                    cout << c;
                }

            }
            cout << "\\" << "n\");\n";
        }
        printf("printf(\"\\");
        printf("n\");\nreturn 0;\n}\n");
        cases++;
    }
    return 0;
}
```
**Why it works:**
- **關鍵條件：** 刪除 `Case %d:` 後多餘的空白，其餘輸出（含 `"` 與 `\` 的跳脫）與題目要求完全一致。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | 2 筆測資（含雙引號） | `Case 1:` … `printf("\"I like to solve\"\n");` … | 與預期相同 | 驗證格式與雙引號跳脫（錯誤版本第一行多空白） |
| 反斜線 | `a\b` | `printf("a\\b\n");` | `printf("a\\b\n");` | 驗證反斜線跳脫 |

## 7. Reflection

- **根本原因：** 輸出格式多了一個肉眼看不到的行尾空白，花了不少時間在檢查跳脫邏輯。
- **解決辦法：** 逐字元比對範例輸出，刪掉多餘空白。
- **改進：** 遇到「格式輸出」題時，先把自己的輸出與範例用工具（例如 `diff` 或顯示不可見字元）比對；同一個程式混用 `printf` 與 `cout` 雖然在預設同步下沒問題，但建議統一使用一種；未使用的變數 `a` 與註解掉的除錯程式可以刪除。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 11483 / Code Creator | Claude | 幫助找出 WA 原因（行尾空白）並整理 README.md | 獨立以範例與含反斜線的測資驗證修正 |
