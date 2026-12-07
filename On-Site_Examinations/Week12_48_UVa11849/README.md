# Code Review Report: [UVa] [11849] - [CD]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11849
- **Problem Title:** CD
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=2949
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva11849.cpp](./src/uva11849.cpp)
- **Review Date:** 2026-12-07

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 多筆測資，每筆先給 $N$、$M$，接著 $N$ 個 Jack 擁有的 CD 編號與 $M$ 個 Jill 擁有的 CD 編號；`0 0` 結束。
- **預期的輸出是什麼？** 每筆輸出兩人都有的 CD 數量。
- **主要的規則與限制是什麼？** $N, M \le 1{,}000{,}000$，各自的編號皆為遞增且不重複。
- **必須解決的核心任務是什麼？** 計算兩個集合的交集大小。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 把 Jack 的 CD 放進集合，再逐一查 Jill 的 CD 是否存在。

### Final Strategy

- Jack 的編號存入 `set<int>`。
- 讀 Jill 的編號時用 `s.count(n)` 判斷，存在就 `ans++`。

### Complexity Analysis

- **Time Complexity:** $O((N + M) \log N)$。
- **Space Complexity:** $O(N)$。
- **解釋為何這些複雜度滿足問題限制：** 百萬筆資料、時限 3 秒，`set` 可以通過。

## 4. Pseudocode
```
START
WHILE read N, M AND NOT (N == 0 AND M == 0):
    INSERT N numbers into set s
    ans = 0
    REPEAT M times:
        READ x
        IF x in s THEN ans++
    PRINT ans
END
```
## 5. Correct Code

> 考試中另有 1 次誤選 C 語言導致 Compile Error，改選 C++ 後即 AC。

```cpp
#include <iostream>
#include <set>

using namespace std;

int main()
{
    int a, b;
    while(cin >> a >> b){
        set<int> s;
        if(a == 0 && b ==0)break;
        for(int i = 0; i < a; i++){
            int n;
            cin >> n;
            s.insert(n);
        }
        int ans = 0;
        for(int i = 0; i < b; i++){
            int n;
            cin >> n;
            if(s.count(n))ans++;
        }
        cout << ans << "\n";
    }
    return 0;
}
```
**Why it works:**
- **關鍵條件：** 集合查詢判斷是否重複擁有，計數即為交集大小。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | `3 3`，Jack `1 2 3`、Jill `1 2 4` | `2` | `2` | 驗證交集計數 |

## 7. Reflection

- **根本原因：** 本質是集合交集。
- **解決辦法：** `set` 查詢。
- **改進：** 題目保證編號遞增，其實可以不存集合，直接用雙指標 $O(N+M)$ 合併比較；或用 `unordered_set` / 排序後二分搜。資料量大時建議加上 `ios::sync_with_stdio(false)` 加速輸入。提交前要確認語言選擇正確。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 11849 / CD | Claude | 幫助整理 README.md | 獨立以範例驗證輸出 |
