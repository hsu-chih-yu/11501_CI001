# Code Review Report: [UVa] [12250] - [Language Detection]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 12250
- **Problem Title:** Language Detection
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=3402
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva12250.cpp](./src/uva12250.cpp)
- **Review Date:** 2026-12-07

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 多行，每行一個單字，`#` 表示結束。
- **預期的輸出是什麼？** 每個單字輸出 `Case i: 語言`。
- **主要的規則與限制是什麼？** `HELLO`→ENGLISH、`HOLA`→SPANISH、`HALLO`→GERMAN、`BONJOUR`→FRENCH、`CIAO`→ITALIAN、`ZDRAVSTVUJTE`→RUSSIAN，其餘為 UNKNOWN。
- **必須解決的核心任務是什麼？** 字串比對對照表。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 六種固定字串，用 if-else 逐一比對即可。

### Final Strategy

- `cin >> s` 讀單字，遇到 `#` 結束。
- 依 if-else 輸出對應語言，案例編號 `c` 遞增。

### Complexity Analysis

- **Time Complexity:** $O(L)$ 每個單字。
- **Space Complexity:** $O(1)$。
- **解釋為何這些複雜度滿足問題限制：** 資料量很小。

## 4. Pseudocode
```
START
c = 1
WHILE read s AND s != "#":
    lang = lookup(s) or "UNKNOWN"
    PRINT "Case c: lang"
    c++
END
```
## 5. Correct Code

```cpp
#include <iostream>

using namespace std;

int main()
{
    int c = 1;
    string s;
    while(cin >> s){
        if(s == "#"){
            break;
        }else if(s == "HELLO"){
            printf("Case %d: ENGLISH\n", c);
            c++;
        }else if(s == "BONJOUR"){
            printf("Case %d: FRENCH\n", c);
            c++;
        }else if(s == "CIAO"){
            printf("Case %d: ITALIAN\n", c);
            c++;
        }else if(s == "HOLA"){
            printf("Case %d: SPANISH\n", c);
            c++;
        }else if(s == "HALLO"){
            printf("Case %d: GERMAN\n", c);
            c++;
        }else if(s == "ZDRAVSTVUJTE"){
            printf("Case %d: RUSSIAN\n", c);
            c++;
        }else {
            printf("Case %d: UNKNOWN\n", c);
            c++;
        }
    }
    return 0;
}
```
**Why it works:**
- **關鍵條件：** 六種問候語與語言一一對應，其他字串歸為 UNKNOWN。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | 6 種問候語 | `ENGLISH` … `RUSSIAN` | 與預期相同 | 驗證全部對照 |
| 未知字串 | `XYZ` | `Case 7: UNKNOWN` | `Case 7: UNKNOWN` | 驗證預設分支 |

## 7. Reflection

- **根本原因：** 簡單的字串對照題。
- **解決辦法：** if-else 比對。
- **改進：** 可改用 `map<string,string>` 建表，程式較短也較好維護；每個分支都有 `c++`，可移到 if-else 外面統一處理。程式混用 `cin` 與 `printf`，且沒有 `#include <cstdio>`、`<string>`，依賴編譯器間接引入，換環境可能編譯失敗。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 12250 / Language Detection | Claude | 幫助整理 README.md | 獨立以範例驗證輸出 |
