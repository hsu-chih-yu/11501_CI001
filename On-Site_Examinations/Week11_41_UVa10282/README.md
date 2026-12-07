# Code Review Report: [UVa] [10282] - [Babelfish]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10282
- **Problem Title:** Babelfish
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=1223
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva10282.cpp](./src/uva10282.cpp)
- **Review Date:** 2026-12-07

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 字典對照表若干行（每行「英文單字 外語單字」），接著一個空行，再來是若干個要查詢的外語單字，直到 EOF。
- **預期的輸出是什麼？** 每個查詢輸出對應的英文單字；查不到則輸出 `eh`。
- **主要的規則與限制是什麼？** 字典最多 100,000 筆，查詢最多 100,000 個；單字皆為小寫、長度不超過 10。
- **必須解決的核心任務是什麼？** 建立「外語 → 英文」的對照表，快速查詢。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 查詢量大，逐筆線性搜尋會太慢，需要雜湊表或平衡樹。
- 字典與查詢之間以空行分隔，所以字典部分要用 `getline` 逐行讀，讀到空行就停止。

### Final Strategy

- 用 `getline` 讀字典行，遇到空字串就 `break`；每行用 `stringstream` 拆成 `a`（英文）與 `b`（外語），存入 `unordered_map<string,string> m`，鍵為 `b`。
- 之後用 `cin >> s` 讀查詢，`m.count(s)` 判斷是否存在，存在輸出 `m[s]`，否則輸出 `eh`。

### Complexity Analysis

- **Time Complexity:** $O(N + Q)$ 平均，$N$ 為字典筆數，$Q$ 為查詢數（雜湊表平均 $O(1)$ 查詢）。
- **Space Complexity:** $O(N)$，存放字典。
- **解釋為何這些複雜度滿足問題限制：** 十萬筆資料的雜湊插入與查詢都在毫秒等級，遠低於 3 秒限制。

## 4. Pseudocode
```
START
CREATE hash map m
WHILE read line s AND s is not empty:
    SPLIT s into english, foreign
    m[foreign] = english
WHILE read word w:
    IF w in m THEN PRINT m[w]
    ELSE PRINT "eh"
END
```
## 5. Correct Code

```cpp
#include <iostream>
#include <unordered_map>
#include <string>
#include <sstream>
using namespace std;

int main()
{
    unordered_map<string, string> m;
    string s;
    while(getline(cin, s) && s != "\n"){
        int c = s.size();
        if(c == 0)break;
        stringstream ss;
        ss << s;
        string a, b;
        ss >> a;
        ss >> b;
        m.insert({b, a});
        //cout << a <<" " << b << endl;
    }
    while(cin >> s){
        if(m.count(s) > 0){
            cout << m[s] << "\n";
        }else{
            cout << "eh\n";
        }


    }
    return 0;
}
```
**Why it works:**
- **關鍵條件：** 用空行作為字典與查詢的分界，`unordered_map` 讓每次查詢平均 $O(1)$。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | 5 筆字典 + 3 個查詢 | `cat`、`eh`、`loops` | `cat`、`eh`、`loops` | 驗證查得到 / 查不到兩種情況 |

## 7. Reflection

- **根本原因：** 這題的重點在輸入格式：字典與查詢以空行分隔。
- **解決辦法：** 用 `getline` + 空行判斷切換讀取模式，再用 `unordered_map` 查表。
- **改進：** `while(getline(cin, s) && s != "\n")` 中的 `s != "\n"` 永遠成立（`getline` 不會保留換行），真正起作用的是後面的 `s.size() == 0` 判斷，可以刪掉以免誤導；另外若輸入為 Windows 換行，空行會讀到 `"\r"` 而不是空字串，較保險的寫法是先去掉結尾的 `\r`。`m[s]` 會在查詢時多做一次雜湊，可改用 `find` 的回傳值。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 10282 / Babelfish | Claude | 幫助整理 README.md 並檢查潛在問題 | 獨立以範例驗證查詢結果 |
