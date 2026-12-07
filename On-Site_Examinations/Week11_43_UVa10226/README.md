# Code Review Report: [UVa] [10226] - [Hardwood Species]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10226
- **Problem Title:** Hardwood Species
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=1167
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva10226.cpp](./src/uva10226.cpp)
- **Review Date:** 2026-12-07

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 第一行為測資數，之後一個空行；每筆測資是一串樹種名稱（每行一個），測資之間以空行分隔。
- **預期的輸出是什麼？** 每筆測資依字典序輸出每個樹種名稱與其所佔百分比（小數點後 4 位）。
- **主要的規則與限制是什麼？** 相鄰兩筆測資的輸出之間要空一行；樹種名稱可能含空白，需整行讀取。
- **必須解決的核心任務是什麼？** 計數每個樹種出現次數，並依名稱排序輸出比例。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 用 `map<string, float>` 計數，`map` 會自動依鍵排序，剛好符合字典序輸出。
- 名稱有空白，用 `getline` 讀，讀到空行代表本筆測資結束。

### Final Strategy

- 讀入測資數後，用兩次 `getline` 吃掉第一行剩下的換行與空行。
- 每筆測資用 `getline` 讀到空行為止，`m[s]++` 並累計總數 `nums`。
- 依 `map` 順序輸出 `名稱 百分比`（`fixed << setprecision(4)`），**每筆測資後再輸出一個空行**。

### Complexity Analysis

- **Time Complexity:** $O(N \log K)$，$N$ 為樹的總數，$K$ 為樹種數。
- **Space Complexity:** $O(K)$。
- **解釋為何這些複雜度滿足問題限制：** 最多約一百萬棵樹、一萬種樹種，`map` 的對數操作足夠快。

## 4. Pseudocode
```
START
READ T, skip rest of line and the blank line
REPEAT T times:
    CREATE map m, total = 0
    WHILE read line s AND s not empty:
        m[s]++, total++
    FOR each (name, cnt) in m (sorted):
        PRINT name, cnt / total * 100 with 4 decimals
    PRINT blank line
END
```
## 5. Correct Code

> 考試中第 3 次提交 AC。前兩次 WA 分別是多印了除錯輸出，以及每筆測資後沒有輸出空行。

```cpp
#include <iostream>
#include <iomanip>
#include <map>
#include <string>
using namespace std;

int main()
{
    int c;
    cin >> c;
    string k;
    getline(cin, k);
    getline(cin, k);
    while(c--){
        map<string, float> m;
        string s;
        int nums = 0;
        while(getline(cin, s)){
            int c = s.size();
            if(c == 0)break;
            m[s]++;
            nums++;
        }
        for(auto& a : m){
            float ans = a.second / nums *100;
            cout << a.first << " " << fixed << setprecision(4) << ans << "\n";
        }
        cout << "\n";
    }

    return 0;
}
```
**Why it works:**
- **關鍵條件：** 在每筆測資輸出後補上 `cout << "\n";`，多筆測資之間就有空行分隔。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | 1 筆測資、29 棵樹 | `Ash 13.7931` … `Yellow Birch 3.4483` | 與預期相同 | 驗證排序與百分比格式 |
| 多筆測資 | 2 筆：`Ash Ash Oak` / `Pine` | `Ash 66.6667`、`Oak 33.3333`、空行、`Pine 100.0000` | 與預期相同 | 驗證測資之間的空行 |

## 7. Reflection

- **根本原因：** 範例只有一筆測資，看不出「測資之間要空行」的格式要求。
- **解決辦法：** 每筆測資後輸出空行。
- **改進：** 題目要求的是「之間」空行，最後一筆後面不該有空行；目前的寫法在最後也多印一行，這次被評測接受，但較嚴謹的寫法是在第 2 筆起「輸出前」先印空行。另外 `float` 只有約 7 位有效數字，計算百分比時建議改用 `double`；內層的 `int c` 與外層測資數 `c` 同名，容易混淆。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 10226 / Hardwood Species | Claude | 幫助分析 WA 原因與整理 README.md | 獨立以多筆測資驗證空行格式 |
