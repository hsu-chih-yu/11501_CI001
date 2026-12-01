# Code Review Report: [UVa] [10394] - [Twin Primes]

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10394
- **Problem Title:** Twin Primes
- **Problem Link:** https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=1335
- **Exam:** Week 8 Midterm — No. 8 (Elite)
- **Language / Version:** C++
- **Submission Result:** Wrong Answer (initial) → Revised
- **Source Code (Initial/Fail):** [src/uva10394_fail.cpp](./src/uva10394_fail.cpp)
- **Source Code (Final/Revised):** [src/uva10394.cpp](./src/uva10394.cpp)
- **Review Date:** 2026-10-28

## 2. Problem Statement in My Own Words

- **輸入是什麼？** 多行輸入直到 EOF，每行一個整數 $S$ ($1 \le S \le 100000$)。
- **預期的輸出是什麼？** 輸出第 $S$ 組孿生質數，格式為 `(p, p+2)`（逗號後有一個空白）。
- **主要的規則與限制是什麼？** 孿生質數是相差 2 的兩個質數，例如 (3, 5)、(5, 7)、(11, 13)。第 100000 組為 (18409199, 18409201)，因此需要找出 2000 萬以內的質數。
- **必須解決的核心任務是什麼？** 有效率地找出 2000 萬以內的所有質數，並依序記錄前 100000 組孿生質數。

## 3. Thinking Logic and Solution Strategy

### Initial Thoughts

- 一開始用 gcd 判斷質數：若 $i$ 與所有 $3 \le j < i$ 的 gcd 都是 1，則 $i$ 是質數；並記錄相鄰兩個奇質數 $(i-2, i)$ 為一組孿生質數。
- 但迴圈只跑到 100，只能找到 8 組孿生質數，而題目要求到第 100000 組。

### Final Strategy

- 改用**埃拉托斯特尼篩法（Sieve of Eratosthenes）**：
  - 建立大小 $2 \times 10^7$ 的 `vector<bool> isComposite`。
  - 對每個質數 $i$（$i^2 \le$ 上限），把 $i^2, i^2+i, \dots$ 全部標記為合數。
- 篩完後從 3 開始掃描奇數，若 $i$ 與 $i+2$ 都是質數就加入 `twin`，收集到 100000 組就停止。
- 所有預處理在讀入詢問前完成，之後每個詢問直接輸出 `twin[S-1]` 與 `twin[S-1] + 2`。
- 使用 `vector<bool>`（每個元素只佔 1 bit，約 2.5 MB）避免記憶體過大，並加上 `ios::sync_with_stdio(false)` 加速輸出入。

### Complexity Analysis

- **Time Complexity:** 篩法 $O(M \log \log M)$，$M = 2 \times 10^7$；每個詢問 $O(1)$。實測約 0.1 秒。
- **Space Complexity:** $O(M)$ bits（約 2.5 MB）加上 100000 個整數的孿生質數表。
- **解釋為何這些複雜度滿足問題限制：** 篩法只需執行一次，之後所有詢問都是查表；原本 gcd 試除法每個數需 $O(i \log i)$，在 2000 萬的範圍內完全不可行。

## 4. Pseudocode
```
START
SET M = 20000000
MARK isComposite[0] = isComposite[1] = true
FOR i = 2 WHILE i * i <= M:
    IF NOT isComposite[i] THEN
        FOR j = i * i TO M STEP i:
            isComposite[j] = true

SET twin = empty list
FOR i = 3 TO M - 2 STEP 2, WHILE size(twin) < 100000:
    IF NOT isComposite[i] AND NOT isComposite[i + 2] THEN
        APPEND i to twin

WHILE read S successfully:
    PRINT "(" + twin[S - 1] + ", " + (twin[S - 1] + 2) + ")"
END
```
## 5. Fail Code vs Correct Code

### Fail Code
```cpp
#include <iostream>


using namespace std;

int gcd(int a, int b){
    while(a != 0){
        b = b % a;
        int t = b;
        b = a;
        a = t;
    }
    return b;
}

int main(){

    int n;
    int a[1000] = {0};
    int k[500][2];
    int c = 0;
    for(int i = 3; i <=100; i = i+2){
        bool f = false;
        for(int j = 3; j<i; j++){
            if(gcd(j, i) != 1){
                f = true;
                break;
            }
        }
        if(!f){
            a[i] = 1;
            if(a[i-2] == 1){
                k[c][0] = i-2;
                k[c][1] = i;
                c++;

            }
        }
    }
    while(cin >> n){
        cout << "(" << k[n-1][0] << ", " <<k[n-1][1] << ")\n";
    }

    return 0;
}
```
**Why it failed:**
- **技術原因：**
  1. 質數只找到 100 以內，只能得到 8 組孿生質數，但題目的 $S$ 最大為 100000；當 $S > 8$ 時會讀取未初始化的 `k[S-1]`，輸出亂碼（若 $S > 500$ 更會超出陣列範圍）。
  2. 用 gcd 逐一試除判斷質數，每個數需要 $O(i)$ 次 gcd，即使把上限改成 2000 萬也一定會超時（TLE）。
  3. 陣列 `a[1000]` 與 `k[500][2]` 的大小也遠遠不足。
- **暴露問題的測資：** `30` → 錯誤程式輸出 `(-1362231890, 4095)` 之類的亂碼；正確答案應為 `(659, 661)`。

### Correct Code
```cpp
#include <iostream>
#include <vector>

using namespace std;

const int MAXN = 20000000;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 埃拉托斯特尼篩法：isComposite[i] = true 代表 i 不是質數
    vector<bool> isComposite(MAXN + 1, false);
    isComposite[0] = isComposite[1] = true;
    for(long long i = 2; i * i <= MAXN; i++){
        if(!isComposite[i]){
            for(long long j = i * i; j <= MAXN; j += i){
                isComposite[j] = true;
            }
        }
    }

    // 依序收集前 100000 組孿生質數 (p, p + 2)
    vector<int> twin;
    for(int i = 3; i + 2 <= MAXN && twin.size() < 100000; i += 2){
        if(!isComposite[i] && !isComposite[i + 2]){
            twin.push_back(i);
        }
    }

    int n;
    while(cin >> n){
        cout << "(" << twin[n - 1] << ", " << twin[n - 1] + 2 << ")\n";
    }
    return 0;
}
```
**Why it works:**
- **關鍵條件：** 篩法一次找出 2000 萬以內所有質數，涵蓋第 100000 組孿生質數 (18409199, 18409201)；先預處理再查表，讓每筆詢問都是 $O(1)$。

## 6. Test Evidence

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| 題目範例 | `1` | `(3, 5)` | `(3, 5)` | 驗證第一組 |
| 題目範例 | `2` | `(5, 7)` | `(5, 7)` | 驗證輸出格式 |
| 題目範例 | `3`, `4` | `(11, 13)`, `(17, 19)` | `(11, 13)`, `(17, 19)` | 驗證跳過非孿生質數 |
| 最大值 | `100000` | `(18409199, 18409201)` | `(18409199, 18409201)` | 驗證篩法範圍足夠，約 0.1 秒 |

## 7. Reflection

- **根本原因：** 沒有先估算第 100000 組孿生質數有多大，只用 100 的範圍測試；且判斷質數的方法太慢。
- **解決辦法：** 改用埃拉托斯特尼篩法預處理，並把孿生質數存成表格查詢。
- **改進：** 遇到「第 N 個質數 / 質數對」這類題目，先估算答案的數量級（可先寫小程式找出上限），再決定篩法範圍；多筆詢問的題目一律「先預處理、再查表」。

## 8. AI Usage Disclaimer

- 若有使用 AI 工具，僅用於輔助學習，例如釐清概念或檢查解釋。
- 本報告中的解決方案與反思皆由本人獨立理解、驗證並完成。

### AI Usage Record

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| 10394 / Twin Primes | Claude | 幫助分析 WA 原因、說明篩法並整理 README.md | 獨立以最大值測資驗證篩法範圍與效能 |
