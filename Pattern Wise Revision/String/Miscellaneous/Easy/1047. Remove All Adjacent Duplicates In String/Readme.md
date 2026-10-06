# 📝 LeetCode 1047 - Remove All Adjacent Duplicates In String

### LeetCode Link

[1047. Remove All Adjacent Duplicates In String](https://leetcode.com/problems/remove-all-adjacent-duplicates-in-string/)

### GFG Link

[Remove Consecutive Duplicate Pairs from String](https://www.geeksforgeeks.org/dsa/remove-all-duplicate-adjacent-characters-from-a-string-using-stack/)

---

# Problem Statement

Given a string `s`, whenever **two adjacent characters are equal**, remove both characters.

Continue this process until there are no adjacent duplicate characters left.

Return the final string.

### Example

```text
Input:
s = "abbaca"

Output:
"ca"
```

### Why?

```text
abbaca
 ↓
aaca       remove "bb"
 ↓
ca         remove "aa"
```

Final:

```text
"ca"
```

Another example:

```text
Input:
"azxxzy"

xx → remove

"azzy"

zz → remove

"ay"
```

Output:

```text
"ay"
```

The LeetCode constraints allow `s.length` up to `10^5`, which is why an efficient linear solution is important.

---

# 1️⃣ Your Optimized Solution ⭐

Tumhara first solution best approach hai:

```cpp
class Solution {
public:
    string removeDuplicates(string s) {
        int n = s.size();
        string ans = "";

        for (int i = 0; i < n; i++) {
            if (!ans.empty() && ans.back() == s[i]) {
                ans.pop_back();
            } 
            else {
                ans.push_back(s[i]);
            }
        }

        return ans;
    }
};
```

---

# 🔍 Code Explanation

## Step 1 — Empty result

```cpp
string ans = "";
```

`ans` mein hum ab tak ka **final processed string** store karenge.

Initially:

```text
ans = ""
```



## Step 2 — Traverse string

```cpp
for (int i = 0; i < n; i++)
```

Har character ko one by one process karenge.



## Step 3 — Check previous remaining character

```cpp
if (!ans.empty() && ans.back() == s[i])
```

Yahan 2 conditions hain.

### Condition 1

```cpp
!ans.empty()
```

Check karta hai ki `ans` empty nahi hai.

Kyun?

Because agar:

```cpp
ans.back()
```

empty string par call kiya, to invalid access ho sakta hai.

### Condition 2

```cpp
ans.back() == s[i]
```

Current character aur `ans` ke last character ko compare karte hain.



## Step 4 — Duplicate mila

```cpp
ans.pop_back();
```

Agar same character mila, current character ko add nahi karte.

Instead previous same character ko remove kar dete hain.

Example:

```text
ans = "ab"
current = 'b'

ans.back() = 'b'

same → pop_back()

ans = "a"
```

Current `b` bhi effectively remove ho gaya because humne usse `ans` mein add hi nahi kiya.


## Step 5 — Duplicate nahi mila

```cpp
ans.push_back(s[i]);
```

Agar same nahi hai, current character ko add kar do.

---

# 🧪 Detailed Dry Run

Input:

```text
s = "abbaca"
```

| i | Current | `ans` before | Action          | `ans` after |
| - | ------- | ------------ | --------------- | ----------- |
| 0 | `a`     | `""`         | push `a`        | `"a"`       |
| 1 | `b`     | `"a"`        | `a != b` → push | `"ab"`      |
| 2 | `b`     | `"ab"`       | `b == b` → pop  | `"a"`       |
| 3 | `a`     | `"a"`        | `a == a` → pop  | `""`        |
| 4 | `c`     | `""`         | push `c`        | `"c"`       |
| 5 | `a`     | `"c"`        | `c != a` → push | `"ca"`      |

Final:

```text
"ca"
```

---

# ⭐ Important: Why does `pop_back()` remove BOTH duplicates?

This is the most important part to understand.

Suppose:

```text
s = "abb"
```

After processing first `a`:

```text
ans = "a"
```

After first `b`:

```text
ans = "ab"
```

Now second `b` comes.

```text
ans = "ab"
current = 'b'
```

We find:

```text
ans.back() == current
      b   ==   b
```

So:

```cpp
ans.pop_back();
```

Result:

```text
ans = "a"
```

The previous `b` is removed by `pop_back()`.

The current `b` was **never inserted**, so it is also removed.

Therefore:

```text
bb → completely removed
```

---

# 🔥 The Most Important Concept

This problem has a **chain reaction**.

Example:

```text
"abbaca"
```

First:

```text
bb → remove
```

Then:

```text
aaca
```

Now:

```text
aa → remove
```

Then:

```text
ca
```

Our `ans` automatically handles this chain reaction.

That's why this technique is sometimes called a **stack/backtracking approach**.

---

# 2️⃣ Your Second Solution

You also wrote:

```cpp
class Solution {
public:
    string removeDuplicates(string s) {
        int n = s.size();

        for (int i = 0; i < n - 1; ++i) {

            if (s[i] == s[i+1]) {

                s.erase(i, 2);

                n = s.size();

                i = max(-1, i - 2);
            }
        }

        return s;
    }
};
```

This approach directly modifies the original string.

---

# 🔍 How Your Second Approach Works

Suppose:

```text
s = "abbaca"
```

At:

```text
i = 1
```

We have:

```text
a b b a c a
  ↑ ↑
```

Since:

```cpp
s[i] == s[i+1]
```

we do:

```cpp
s.erase(i, 2);
```

So:

```text
abbaca
 ↓↓
aaca
```

Then:

```cpp
i = max(-1, i - 2);
```

This moves the index backward because after deletion, **new adjacent duplicates can form on the left side**.

---

# ⚠️ Why Second Approach Is Not Preferred

The problem is:

```cpp
s.erase(i, 2);
```

Deleting characters from the middle of a `string` can require shifting the remaining characters.

For example:

```text
abcdefghi
   ↓↓
abcghi
```

Characters after the erased portion have to move.

Therefore repeated `erase()` operations can make the solution **O(n²)** in the worst case.

The GFG discussion similarly distinguishes repeated string modification as an `O(n²)` approach from the stack approach, which is linear.

So for `n = 10^5`, your **first solution is much better**.

---

# 🆚 Both Approaches

| Approach | Technique                  |                 Time |              Space |
| -------- | -------------------------- | -------------------: | -----------------: |
| Your 1st | `ans` as stack             |             **O(n)** |           **O(n)** |
| Your 2nd | `erase()` + backward index | **O(n²)** worst case | **O(1)** auxiliary |

### Best choice:

```cpp
ans.back()
ans.pop_back()
ans.push_back()
```

This is the cleanest solution.

---

# 🧠 Why `ans` Works Like a Stack

Think of:

```cpp
string ans;
```

as:

```text
       TOP
        ↓
      ┌───┐
      │ c │ ← ans.back()
      ├───┤
      │ a │
      ├───┤
      │ b │
      └───┘
```

Operations:

```cpp
ans.push_back(x);
```

➡️ Push

```cpp
ans.back();
```

➡️ Top

```cpp
ans.pop_back();
```

➡️ Pop

So this is basically:

> **Stack implementation using string.**

---

---

# ⏱️ Time Complexity

For your **first solution**:

```cpp
for(int i = 0; i < n; i++)
```

Every character is processed once.

`push_back()` → amortized `O(1)`

`pop_back()` → `O(1)`

Therefore:

### **Time: O(n)**

### **Space: O(n)**

Because `ans` can contain up to `n` characters.
