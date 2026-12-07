# Code Review Report: [UVa] [11942] - [Lumberjack Sequencing]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11942
- **Problem Title:** Lumberjack Sequencing
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=3093
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Final/Accepted):** [src/uva11942.cpp](./src/uva11942.cpp)
- **Review Date:** 2026-12-07

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 第一行為組數 $N$；每組一行，有 10 個整數代表伐木工的鬍子長度。
- **預期的輸出是什麼？** 先輸出 `Lumberjacks:`，接著每組輸出 `Ordered` 或 `Unordered`。
- **主要的規則與限制是什麼？** 若 10 個數字為嚴格遞增或嚴格遞減則為 `Ordered`。
- **必須解決的核心任務是什麼？** 判斷一列數字是否單調（遞增或遞減）。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 整行讀入後用 `stringstream` 拆數字，再分別檢查遞增與遞減。

### Final Strategy

- 先輸出 `Lumberjacks:`，`cin.ignore()` 吃掉第一行的換行。
- 每組用 `getline` + `stringstream` 把**全部** 10 個數字放進 `arr`。
- `f` 檢查嚴格遞減（遇到 `arr[i] >= arr[i-1]` 即失敗），`fs` 檢查嚴格遞增（遇到 `arr[i] <= arr[i-1]` 即失敗），任一成立就是 `Ordered`。

### Complexity Analysis

- **Time Complexity:** $O(10)$ 每組。
- **Space Complexity:** $O(10)$。
- **解釋為何這些複雜度滿足問題限制：** 每組只有 10 個數字。

## 4. Pseudocode
```
START
READ N, PRINT "Lumberjacks:"
REPEAT N times:
    READ line, parse all integers into arr
    dec = all arr[i] < arr[i-1]
    inc = all arr[i] > arr[i-1]
    IF dec OR inc THEN PRINT "Ordered" ELSE PRINT "Unordered"
END
```
## 5. Correct Code

> 考試中第 3 次提交 AC（另有 2 次誤選 C 語言導致 Compile Error）。前兩次 WA 是因為多寫了 `s >> p`，把每行第一個數字讀掉沒有比較。

```cpp
#include <iostream>
#include <vector>
#include <sstream>
#include <string>

using namespace std;

int main()
{
    int c;
    cin>>c;
    cout << "Lumberjacks:\n";
    cin.ignore();
    for(int i = 1; i <= c; i++){
        string a;
        getline(cin, a);
        stringstream s;
        s << a;
        int n;
        vector<int> arr;
        while(s >> n){
            arr.push_back(n);
        }
        int len = arr.size();
        bool f = true, fs = true;
        for(int i = 1; i < len; i++){
            if(arr[i] >= arr[i - 1]){
                f = false;
                break;
            }
        }
        for(int i = 1; i < len; i++){
            if(arr[i] <= arr[i - 1]){
                fs = false;
                break;
            }
        }
        if(f | fs){
            cout << "Ordered\n";
        }else{
            cout << "Unordered\n";
        }
    }
    return 0;
}
```
**Why it works:**
- **關鍵條件：** 刪除 `s >> p`，讓 10 個數字全部參與比較；比較條件使用嚴格大小（`>=` / `<=` 即判失敗）。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | 3 組 | `Ordered`、`Unordered`、`Ordered` | 與預期相同 | 基本功能 |
| 首項破壞單調 | `5 1 2 3 4 6 7 8 9 10` | `Unordered` | `Unordered` | 驗證第一個數字有被檢查 |

## 7. Reflection

- **根本原因：** 誤以為每行開頭有「數字個數」，多讀了一個數字；範例恰好測不出來。
- **解決辦法：** 依題目格式讀入全部數字。
- **改進：** 讀題時要確認輸入每一欄的意義，並自己設計「第一個元素就破壞規則」的邊界測資。`f | fs` 使用位元 OR，對 `bool` 雖然結果正確，但語意上應寫成邏輯 OR `||`。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 11942 / Lumberjack Sequencing | Claude | 幫助分析 WA 原因與整理 README.md | 獨立以首項破壞單調的測資驗證修正 |
