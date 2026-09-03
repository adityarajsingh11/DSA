

# 📝 Leetcode 77 - Combinations

### Leetcode Link

[LeetCode 77 - Combinations](https://leetcode.com/problems/combinations/?utm_source=chatgpt.com)

### GFG Link

[GFG - Combinations](https://www.geeksforgeeks.org/dsa/print-all-possible-combinations-of-r-elements-in-a-given-array-of-size-n/?utm_source=chatgpt.com)

---

# Problem Statement

Given two integers **n** and **k**, return all possible combinations of `k` numbers chosen from the range:

```text
[1, n]
```

### Important Conditions

* Har number **1 se n** ke beech hoga.
* Exactly **k numbers** choose karne hain.
* Same number ko repeat nahi karna.
* Order matter nahi karta.

### Example

```text
n = 4
k = 2
```

Possible combinations:

```text
[1,2]
[1,3]
[1,4]
[2,3]
[2,4]
[3,4]
```

❌ `[2,1]` nahi aayega because `[1,2]` aur `[2,1]` same combination hain.

---

# Core Concept ⭐

## 🔥 Backtracking

Is question ka main concept hai:

> **Choose → Explore → Undo**

Ya code mein:

```cpp
push_back()
solve()
pop_back()
```

### Basic Pattern

```text
                 []
          /    |    |    \
         1     2    3     4
       / | \   / \    |
      2  3  4 3   4   4
      |  |  | |   |   |
    [1,2][1,3][1,4][2,3][2,4][3,4]
```

---

# 💡 Why Backtracking?

Humein har possible combination try karna hai.

Example:

```text
n = 4, k = 2
```

Pehle `1` choose karo:

```text
[1]
```

Ab `1` ke saath possible:

```text
[1,2]
[1,3]
[1,4]
```

`1` ki saari possibilities complete hone ke baad **1 ko remove** karo.

```text
[1] → []
```

Ab `2` choose karo:

```text
[2]
```

Then:

```text
[2,3]
[2,4]
```

Isi process ko **backtracking** kehte hain.

---

# 🧑‍💻 Code

```cpp
class Solution {
public:

    void solve(int start, int n, int k,
               vector<int>& curr,
               vector<vector<int>>& ans) {

        // Combination complete
        if (curr.size() == k) {
            ans.push_back(curr);
            return;
        }

        // Try all possible choices
        for (int i = start; i <= n; i++) {

            // Choose
            curr.push_back(i);

            // Explore
            solve(i + 1, n, k, curr, ans);

            // Undo / Backtrack
            curr.pop_back();
        }
    }

    vector<vector<int>> combine(int n, int k) {

        vector<vector<int>> ans;
        vector<int> curr;

        solve(1, n, k, curr, ans);

        return ans;
    }
};
```

---

# 🔍 Code Explanation

## 1. `ans`

```cpp
vector<vector<int>> ans;
```

Ye saare valid combinations store karega.

Initially:

```text
ans = []
```

Eventually:

```text
ans = [
    [1,2],
    [1,3],
    [1,4],
    [2,3],
    [2,4],
    [3,4]
]
```

---

## 2. `curr`

```cpp
vector<int> curr;
```

Current combination ko store karta hai.

Example:

```text
curr = [1]
```

Then:

```text
curr = [1,3]
```

Jab size `k` ho jaati hai, ye valid combination hai.

---

# 3. `start`

```cpp
int start
```

Batata hai ki **next number kaha se start karna hai**.

Example:

```text
curr = [1]
```

Agar `1` select kiya hai, next number:

```text
2
```

se start hoga.

That's why:

```cpp
solve(i + 1, ...)
```

---

# ⭐ Why `i + 1`?

Suppose:

```text
curr = [1]
```

and we choose:

```text
i = 3
```

Then:

```text
curr = [1,3]
```

Ab next recursion mein:

```cpp
solve(4, ...)
```

Because:

```text
i + 1 = 4
```

So we cannot choose:

```text
1
2
3
```

again.

This prevents:

```text
[1,1]
[3,3]
[3,1]
```

and maintains combination order.

---

# 4. Base Case ⭐

```cpp
if (curr.size() == k)
```

Matlab:

> Agar exactly `k` elements choose ho gaye, combination complete hai.

Example:

```text
k = 2

curr = [1,3]
```

Size:

```text
2
```

Therefore:

```cpp
ans.push_back(curr);
return;
```

---

# 5. `push_back()` → Choose

```cpp
curr.push_back(i);
```

Matlab:

> Current number ko combination mein choose karo.

Example:

```text
curr = [1]

i = 3

push_back(3)

curr = [1,3]
```

---

# 6. Recursive Call → Explore

```cpp
solve(i + 1, n, k, curr, ans);
```

Matlab:

> Ab next position ke liye possibilities explore karo.

Example:

```text
[1]
 ↓
choose 3
 ↓
[1,3]
```

---

# 7. `pop_back()` → Backtrack ⭐⭐⭐

```cpp
curr.pop_back();
```

Ye sabse important line hai.

Matlab:

> Jo choice abhi ki thi, usko undo karo.

Example:

```text
curr = [1,3]
```

After recursion:

```cpp
curr.pop_back();
```

Now:

```text
curr = [1]
```

Ab hum `4` try kar sakte hain:

```text
[1,4]
```

### Remember:

```text
PUSH
  ↓
RECURSE
  ↓
POP
```

🔥 **This is Backtracking.**

---

# 🔥 Complete Dry Run

Take:

```text
n = 4
k = 2
```

Initial:

```text
ans = []
curr = []

solve(1,4,2)
```

### Choice 1

```text
i = 1

curr = [1]
```

Call:

```text
solve(2,4,2)
```

### Choice 2

```text
i = 2

curr = [1,2]
```

Size = 2 → answer.

```text
ans = [[1,2]]
```

Backtrack:

```text
curr = [1]
```

### Choice 3

```text
curr = [1,3]
```

Answer:

```text
ans = [
 [1,2],
 [1,3]
]
```

Backtrack:

```text
curr = [1]
```

### Choice 4

```text
curr = [1,4]
```

Answer:

```text
ans = [
 [1,2],
 [1,3],
 [1,4]
]
```

Backtrack:

```text
curr = [1]
```

All choices with `1` complete.

Backtrack again:

```text
curr = []
```

---

### Now choose `2`

```text
curr = [2]
```

Next starts from `3`.

```text
[2,3] → answer
[2,4] → answer
```

Now:

```text
ans = [
 [1,2],
 [1,3],
 [1,4],
 [2,3],
 [2,4]
]
```

Backtrack:

```text
curr = []
```

---

### Now choose `3`

```text
curr = [3]
```

Only `4` is available.

```text
curr = [3,4]
```

Add:

```text
ans = [
 [1,2],
 [1,3],
 [1,4],
 [2,3],
 [2,4],
 [3,4]
]
```

Done.

---

# 🌳 Recursion Tree

```
solve(1)
│
├── i = 1
│   │
│   └── curr = [1]
│       │
│       └── solve(2)
│           │
│           ├── i = 2
│           │   └── [1,2] ✅
│           │       ↓ return
│           │       pop 2
│           │       [1]
│           │
│           ├── i = 3
│           │   └── [1,3] ✅
│           │       ↓ return
│           │       pop 3
│           │       [1]
│           │
│           └── i = 4
│               └── [1,4] ✅
│                   ↓ return
│                   pop 4
│                   [1]
│
│   solve(2) FINISHED
│   ↓
│   pop 1
│   ↓
│   curr = []
│
├── i = 2  ← ⭐ FOR LOOP MOVES HERE
│   │
│   └── curr = [2]
│       │
│       └── solve(3)
│           │
│           ├── i = 3 → [2,3] ✅
│           │
│           └── i = 4 → [2,4] ✅
│
├── i = 3
│   │
│   └── curr = [3]
│       │
│       └── i = 4 → [3,4] ✅
│
└── i = 4
    │
    └── [4]
        ↓
        no second elemente
```

---

# 📊 Dry Run Table

| Step | `curr`  | Action    |
| ---: | ------- | --------- |
|    1 | `[1]`   | Choose 1  |
|    2 | `[1,2]` | Answer    |
|    3 | `[1]`   | Backtrack |
|    4 | `[1,3]` | Answer    |
|    5 | `[1]`   | Backtrack |
|    6 | `[1,4]` | Answer    |
|    7 | `[]`    | Backtrack |
|    8 | `[2]`   | Choose 2  |
|    9 | `[2,3]` | Answer    |
|   10 | `[2,4]` | Answer    |
|   11 | `[]`    | Backtrack |
|   12 | `[3]`   | Choose 3  |
|   13 | `[3,4]` | Answer    |
|   14 | `[]`    | Finished  |

---

# ⭐ Most Important Concept: Backtracking

Backtracking means:

> **Try a choice → solve further → undo the choice → try another choice.**

Example:

```text
          []
          |
          1
        / | \
       2  3  4
       ↓  ↓  ↓
     [1,2][1,3][1,4]
```

After `[1,2]`:

```text
[1,2]
  ↓
pop()
  ↓
[1]
  ↓
try 3
  ↓
[1,3]
```

So `pop_back()` allows us to **go back and try another possibility**.

---

# ⏱️ Time Complexity

Number of combinations:

$$
C(n,k)=\frac{n!}{k!(n-k)!}
$$

There are `C(n,k)` answers, and copying each combination takes `O(k)`.

Therefore:

```text
Time = O(C(n,k) × k)
```

---

# 💾 Space Complexity

### Recursion + current combination:

```text
O(k)
```

### Output:

```text
O(C(n,k) × k)
```

So overall, including output:

```text
Space = O(C(n,k) × k)
```
