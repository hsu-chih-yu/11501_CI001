# Code Review Report: [UVa] [10327] - [Flip Sort]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10327
- **Problem Title:** Flip Sort
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=1268
- **Exam:** Week 8 Midterm — No. 7 (Advanced)
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva10327.cpp](./src/uva10327.cpp)
- **Review Date:** 2026-10-28

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 多筆測資直到 EOF。每筆先給 $N$ ($N \le 1000$)，接著 $N$ 個整數。
- **預期的輸出是什麼？** 輸出 `Minimum exchange operations : X`，$X$ 為只交換相鄰元素時，排成遞增所需的最少次數。
- **主要的規則與限制是什麼？** 每次只能交換相鄰的兩個元素；沒有終止數字，以 EOF 結束。
- **必須解決的核心任務是什麼？** 計算數列的逆序對數量。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 這題在 Week 7（[Week7_28_UVa10327](../Week7_28_UVa10327/README.md)）已經練習過：只能交換相鄰元素的最少次數 = 逆序對數 = 泡沫排序的交換次數。
- 期中考時用相同思路重新實作。

### Final Strategy

- 用 `while (cin >> n)` 讀到 EOF。
- 泡沫排序：外層 `i` 跑 $n-1$ 回合，內層比較相鄰元素，交換時 `ans++`。
- 依格式輸出（冒號前後各有一個空白）。

### Complexity Analysis

- **Time Complexity:** $O(N^2)$ 每筆測資，$N = 1000$ 時約 $5 \times 10^5$ 次比較。
- **Space Complexity:** $O(N)$，陣列大小 1010。
- **解釋為何這些複雜度滿足問題限制：** 平方級演算法在 $N \le 1000$ 時仍然很快。

## 4. Pseudocode
```
START
WHILE read n successfully:
    READ array a[0..n-1]
    SET ans = 0
    FOR i = 0 TO n - 2:
        FOR j = 0 TO n - i - 2:
            IF a[j] > a[j + 1] THEN
                SWAP a[j], a[j + 1]
                ans = ans + 1
    PRINT "Minimum exchange operations : " + ans
END
```
## 5. Correct Code
```cpp
#include <iostream>


using namespace std;

int main(){

    int n;
    int a[1010] = {};
    while(cin >> n){
        for(int i = 0; i < n; i++){
            cin >> a[i];
        }
        int ans = 0;
        for(int i = 0; i < n - 1; i++){
            for(int j = 0; j < n - i - 1;j++){
                if(a[j] > a[j+1]){
                    int t = a[j];
                    a[j] = a[j+1];
                    a[j+1] = t;
                    ans++;
                }
            }
        }
        cout << "Minimum exchange operations : " << ans << "\n";
    }
    return 0;
}
```
**Why it works：**
- **關鍵條件：** 每次相鄰交換恰好消除一個逆序對，因此泡沫排序的交換次數就是最少操作次數；$N \le 1000$ 時答案最多約 $5 \times 10^5$，`int` 足以儲存。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 已排序 | `1 2 3` | `Minimum exchange operations : 0` | `Minimum exchange operations : 0` | 驗證不需交換的情況 |
| 一般情況 | `2 3 1` | `Minimum exchange operations : 2` | `Minimum exchange operations : 2` | 驗證逆序對計數 |

## 7. Reflection

- **根本原因：** 與 Week 7 相同，是逆序對計數問題。
- **解決辦法：** 泡沫排序計數，以 EOF 結束輸入。
- **改進：** 這次外層迴圈只跑 $n-1$ 回合（Week 7 版本跑 $n$ 回合），少了一輪多餘的比較；陣列宣告在迴圈外重複使用也沒問題，因為每筆都會覆蓋前 $n$ 個元素。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 10327 / Flip Sort | Claude | 幫助整理 README.md | 獨立以範例驗證泡沫排序計數 |
