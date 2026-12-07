# Code Review Report: [UVa] [10222] - [Decode the Mad man]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10222
- **Problem Title:** Decode the Mad man
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=1163
- **Language / Version:** C++
- **Submission Result:** Wrong Answer (initial) → Revised
- **Source Code (Initial/Fail):** [src/uva10222_fail.cpp](./src/uva10222_fail.cpp)
- **Source Code (Final/Revised):** [src/uva10222.cpp](./src/uva10222.cpp)
- **Review Date:** 2026-11-04

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 一段經過編碼的文字（可能有多行），由鍵盤上的字元組成。
- **預期的輸出是什麼？** 解碼後的文字：每個字元換成鍵盤上「往左兩格」的按鍵，輸出小寫；空白保持不變。
- **主要的規則與限制是什麼？** 大小寫視為同一個按鍵；鍵盤順序為 ``` `1234567890-= ```、`qwertyuiop[]\`、`asdfghjkl;'`、`zxcvbnm,./`。
- **必須解決的核心任務是什麼？** 建立正確的鍵盤順序表，查出每個字元的位置後輸出往左兩格的字元。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 把鍵盤按鍵依序寫成字串，找到字元的索引 `i` 後輸出 `a[i-2]`。
- 一開始準備了小寫與大寫兩個字串分別查詢，且只讀取一行輸入。

### Final Strategy

- 鍵盤字串必須完整：`]` 右邊還有反斜線 `\`，開頭還有反引號 `` ` ``，少了任何一個都會讓後面的對應位移。C++ 中正確的表為 ``"`1234567890-=qwertyuiop[]\\asdfghjkl;'zxcvbnm,./"``（字串中的 `\\` 代表一個反斜線）。
- 先用 `tolower` 轉小寫，就只需要一個表。
- 用 `key.find(lc)` 找位置，找得到且位置 $\ge 2$ 才輸出 `key[p - 2]`；空白或其他字元原樣輸出。
- 用 `while (getline(cin, s))` 處理所有行，而不是只讀一行。

### Complexity Analysis

- **Time Complexity:** $O(L \times K)$，$L$ 為文字長度，$K = 47$ 為鍵盤表長度。
- **Space Complexity:** $O(L)$，儲存一行字串。
- **解釋為何這些複雜度滿足問題限制：** 鍵盤表長度固定，運算量極小。

## 4. Pseudocode
```
START
SET key = "`1234567890-=qwertyuiop[]\\asdfghjkl;'zxcvbnm,./"
WHILE read line s successfully:
    FOR each char c in s:
        p = position of tolower(c) in key
        IF p found AND p >= 2 THEN PRINT key[p - 2]
        ELSE PRINT c
    PRINT newline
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
    string a = "1234567890-=qwertyuiop[]asdfghjkl;'zxcvbnm,./";
    string A = "1234567890-=QWERTYUIOP[]ASDFGHJKL;'ZXCVBNM,./";
    string s;
    getline(cin, s);
    for(char &c : s){
        bool f = false;
        if(c == ' '){
            cout << " ";
            continue;
        }
        for(int i = 0; i <=44; i++){
            if(a[i] == c){
                cout << a[i-2];
                f = true;

            }
        }
        if(!f){
            for(int i = 0; i <=44; i++){
                if(A[i] == c){
                    cout << a[i-2];
                }
            }
        }
    }
  cout << endl;
    return 0;
}
```
**Why it failed:**
- **技術原因：**
  1. 鍵盤表缺少 `]` 右邊的反斜線 `\`，導致 `a`、`s` 對應錯誤：`a` 應解碼為 `]`、`s` 應解碼為 `\`，錯誤程式卻分別輸出 `[` 和 `]`。
  2. 只用 `getline` 讀一行，若輸入有多行，第二行之後都不會處理。
  3. 字元在表中的位置為 0 或 1 時（`1`、`2`），`a[i-2]` 會存取負索引，屬於未定義行為。
- **暴露問題的測資：** 第二行為 `d` 的兩行輸入 → 錯誤程式只輸出第一行；輸入 `a s` → 應輸出 `] \`，錯誤程式輸出 `[ ]`。

### Correct Code
```cpp
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main()
{
    // 鍵盤由左到右、由上到下的順序，注意 ']' 後面還有 '\'
    string key = "`1234567890-=qwertyuiop[]\\asdfghjkl;'zxcvbnm,./";
    string s;
    while(getline(cin, s)){
        for(char c : s){
            char lc = tolower(c);
            size_t p = key.find(lc);
            if(p != string::npos && p >= 2){
                cout << key[p - 2];
            }else{
                cout << c;   // 空白或其他不在表中的字元原樣輸出
            }
        }
        cout << "\n";
    }
    return 0;
}
```
**Why it works:**
- **關鍵條件：** 使用完整的鍵盤順序表，並以 `getline` 迴圈處理所有行；`find` 找不到或位置小於 2 時原樣輸出，避免越界。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | `k[r dyt I[o` | `how are you` | `how are you` | 驗證基本解碼與大寫處理 |
| 多行輸入 | `k[r dyt I[o` + `d` | 兩行：`how are you`、`a` | 兩行：`how are you`、`a` | 驗證所有行都會處理（錯誤版本只處理第一行） |
| 反斜線位置 | `a s` | `] \` | `] \` | 驗證鍵盤表包含反斜線（錯誤版本輸出 `[ ]`） |

## 7. Reflection

- **根本原因：** 對照表少了反斜線，且沒注意到輸入可能有多行；題目範例剛好只有一行、也沒用到受影響的按鍵，所以範例能過。
- **解決辦法：** 補齊鍵盤表、改用 `getline` 迴圈、處理找不到與邊界的情況。
- **改進：** 建對照表時要對照實際鍵盤逐一核對；注意 C++ 字串中反斜線要寫成 `\\`。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 10222 / Decode the Mad man | Claude | 幫助分析 WA 原因與整理 README.md | 獨立以範例與多行測資驗證 |
