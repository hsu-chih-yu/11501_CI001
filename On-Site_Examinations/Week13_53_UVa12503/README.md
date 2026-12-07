# Code Review Report: [UVa] [12503] - [Robot Instructions]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 12503
- **Problem Title:** Robot Instructions
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=3947
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva12503.cpp](./src/uva12503.cpp)
- **Review Date:** 2026-12-07

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 第一行為測資數；每筆先給指令數 $n$，接著 $n$ 行指令：`LEFT`、`RIGHT` 或 `SAME AS i`。
- **預期的輸出是什麼？** 每筆輸出機器人最後的位置（起點為 0）。
- **主要的規則與限制是什麼？** `LEFT` 位置 −1、`RIGHT` 位置 +1、`SAME AS i` 表示執行與第 $i$ 個指令相同的動作；$n \le 100$。
- **必須解決的核心任務是什麼？** 記錄每個指令的實際動作並模擬。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- `SAME AS i` 只會參照之前的指令，所以把每個指令「實際的方向」存起來，遇到 SAME AS 時查表即可。

### Final Strategy

- 陣列 `a[i]` 記錄第 $i$ 個指令的實際方向（`-1` 代表左、`-2` 代表右）。
- `SAME AS k` 時讀掉 `AS` 與 `k`，依 `a[k]` 移動，並令 `a[i] = a[k]`，讓之後的參照也能正確展開。

### Complexity Analysis

- **Time Complexity:** $O(n)$ 每筆。
- **Space Complexity:** $O(n)$。
- **解釋為何這些複雜度滿足問題限制：** $n \le 100$。

## 4. Pseudocode
```
START
READ T
REPEAT T times:
    READ n, x = 0
    FOR i = 1 TO n:
        READ cmd
        IF cmd == "LEFT" THEN dir[i] = L
        ELSE IF cmd == "RIGHT" THEN dir[i] = R
        ELSE READ "AS", k; dir[i] = dir[k]
        x += (dir[i] == L ? -1 : +1)
    PRINT x
END
```
## 5. Correct Code

```cpp
#include <iostream>

using namespace std;

int main()
{
    int cases;
    cin >> cases;
    while(cases--){
        int x = 0;
        int a[120] = {};
        int n;
        cin >> n;
        cin.ignore();
        for(int i = 1; i <= n; i++){
            string s;
            cin >> s;
            if(s == "LEFT"){
                a[i]= -1;
                x -= 1;
            }else if(s == "RIGHT"){
                a[i] = -2;
                x += 1;
            }else{
                cin >> s;
                int k;
                cin >> k;
                if(a[k] == -1){
                    x -= 1;
                }else{
                    x += 1;
                }
                a[i] = a[k];
            }
        }
        cout << x << "\n";
    }
    return 0;
}
```
**Why it works:**
- **關鍵條件：** 把 `SAME AS` 展開成實際方向後存回 `a[i]`，連鎖參照（SAME AS 一個 SAME AS）也能正確處理。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | 2 筆測資，含連鎖 SAME AS | `1`、`-5` | `1`、`-5` | 驗證連鎖參照 |

## 7. Reflection

- **根本原因：** 關鍵是存「實際方向」而不是存原始指令。
- **解決辦法：** 陣列記錄每步方向。
- **改進：** 用 `-1`、`-2` 代表左右較難讀，可直接存位移量 `-1` / `+1`，移動時 `x += a[k]` 即可；`cin.ignore()` 在使用 `cin >>` 讀字串時並非必要。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 12503 / Robot Instructions | Claude | 幫助整理 README.md | 獨立以範例驗證輸出 |
