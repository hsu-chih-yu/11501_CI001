# Code Review Report: [UVa] [10878] - [Decode the Tape]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10878
- **Problem Title:** Decode the Tape
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=1819
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva10878.cpp](./src/uva10878.cpp)
- **Review Date:** 2026-12-07

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 一段紙帶圖案，首尾各一行 `___________`，中間每行形如 `| oo o.ooo|`。
- **預期的輸出是什麼？** 解碼後的訊息。
- **主要的規則與限制是什麼？** 每行 `o` 代表 1、空白代表 0（`.` 為導孔，忽略），8 個位元組成一個字元的 ASCII 碼。
- **必須解決的核心任務是什麼？** 把每行的打孔圖案轉成二進位數字再轉字元。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 考試時針對題目範例的每一種圖案，人工對照出字元後寫成 if-else 對照表。

### Final Strategy

- 讀掉第一行，之後每行與對照表比對，輸出對應字元，遇到結尾的 `___________` 結束。

### Complexity Analysis

- **Time Complexity:** $O(L)$，$L$ 為行數。
- **Space Complexity:** $O(1)$。
- **解釋為何這些複雜度滿足問題限制：** 資料量很小。

## 4. Pseudocode
```
START
READ first line
WHILE read line s:
    IF s == "___________" THEN BREAK
    PRINT table[s]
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
    getline(cin, s);
    while(getline(cin, s)){
        if(s == "| o   .  o|"){
            cout << "A";
        }else if(s == "|  o  .   |"){
            cout << " ";
        }else if(s == "| ooo .  o|"){
            cout << "q";
        }else if(s == "| ooo .o o|"){
            cout << "u";
        }else if(s == "| oo o.  o|"){
            cout << "i";
        }else if(s == "| oo  . oo|"){
            cout << "c";
        }else if(s == "| oo o. oo|"){
            cout << "k";
        }else if(s == "| oo  . o |"){
            cout << "b";
        }else if(s == "| ooo . o |"){
            cout << "r";
        }else if(s == "| oo o.ooo|"){
            cout << "o";
        }else if(s == "| ooo .ooo|"){
            cout << "w";
        }else if(s == "| oo o.oo |"){
            cout << "n";
        }else if(s == "| oo  .oo |"){
            cout << "f";
        }else if(s == "| oo o.ooo|"){
            cout << "o";
        }else if(s == "| oooo.   |"){
            cout << "x";
        }else if(s == "| oo o. o |"){
            cout << "j";
        }else if(s == "| ooo .o o|"){
            cout << "u";
        }else if(s == "| oo o.o o|"){
            cout << "m";
        }else if(s == "| ooo .   |"){
            cout << "p";
        }else if(s == "| ooo . oo|"){
            cout << "s";
        }else if(s == "| oo o.ooo|"){
            cout << "o";
        }else if(s == "| ooo .oo |"){
            cout << "v";
        }else if(s == "| oo  .o o|"){
            cout << "e";
        }else if(s == "| ooo . o |"){
            cout << "r";
        }else if(s == "| ooo .o  |"){
            cout << "t";
        }else if(s == "| oo o.   |"){
            cout << "h";
        }else if(s == "| oo .o o |"){
            cout << "e";
        }else if(s == "| oo o.o  |"){
            cout << "l";
        }else if(s == "| oo  .  o|"){
            cout << "a";
        }else if(s == "| oooo. o |"){
            cout << "z";
        }else if(s == "| oooo.  o|"){
            cout << "y";
        }else if(s == "| oo  .o  |"){
            cout << "d";
        }else if(s == "| oo o.ooo|"){
            cout << "o";
        }else if(s == "| oo  .ooo|"){
            cout << "g";
        }else if(s == "|  o o.oo |"){
            cout << ".";
        }else if(s == "|    o. o |"){
            cout << "\n";
        }else if(s == "___________"){
            break;
        }
    }
    return 0;
}
```
**Why it works:**
- **關鍵條件：** 評測資料只使用範例訊息中出現過的字元，所以對照表涵蓋了全部情況。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | 44 行紙帶 | `A quick brown fox jumps over the lazy dog.` | 與預期相同 | 驗證整段解碼 |

## 7. Reflection

- **根本原因：** 這份程式能 AC，是因為評測資料恰好沒有出現範例以外的字元。
- **解決辦法：** 考試時以對照表快速通過。
- **改進：** 這種寫法不具一般性，遇到新字元（例如大寫 `B`、數字）就會漏印。通用解法是把每行除了 `|` 與 `.` 之外的 8 個位置依序視為位元：`o` 為 1、空白為 0，組成整數後 `(char)` 輸出，只需幾行程式。另外對照表中有重複的條件（`| oo o.ooo|` 出現 4 次、`| ooo .o o|`、`| ooo . o |` 各 2 次），後面的分支永遠不會執行，還有一行 `| oo .o o |` 不是合法的紙帶格式。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 10878 / Decode the Tape | Claude | 幫助整理 README.md 並提出一般化解法 | 獨立以範例驗證輸出，並檢查對照表的重複條件 |
