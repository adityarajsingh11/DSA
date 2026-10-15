# 📝 LeetCode 1528 — Shuffle String

🔗 [1528. Shuffle String — LeetCode](https://leetcode.com/problems/shuffle-string/)

### 🟢 Approach: Direct Mapping

Given string `s` and array `indices`, place each character `s[i]` at position `indices[i]` in the answer.

**Example:**

```cpp
s = "code"
indices = [3, 1, 2, 0]
```

Mapping:

```text
s[0] = 'c' → ans[3]
s[1] = 'o' → ans[1]
s[2] = 'd' → ans[2]
s[3] = 'e' → ans[0]

ans = "eodc"
```

### 💻 Code

```cpp
class Solution {
public:
    string restoreString(string s, vector<int>& indices) {
        int n = s.size();
        string ans;
        ans.resize(n);

        for (int i = 0; i < n; i++) {
            ans[indices[i]] = s[i];
        }

        return ans;
    }
};
```

### 🔍 Key Points

* `ans.resize(n)` creates a string of length `n`, so assigning characters using `ans[indices[i]]` is safe.
* `indices[i]` tells us the **correct position** of `s[i]`.
* We don't need sorting; direct mapping is enough.

### 📈 Complexity

* **Time:** `O(n)` — visit each character once.
* **Space:** `O(n)` — store the answer string.

### ⚡ Quick Revision

**Pattern:** Array Index Mapping

Remember: `ans[indices[i]] = s[i];` — place each character at its correct position.
