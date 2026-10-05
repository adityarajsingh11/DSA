# 📝 LeetCode 14 - Longest Common Prefix

### LeetCode Link

[14. Longest Common Prefix](https://leetcode.com/problems/longest-common-prefix/)

### GFG Link

[Longest Common Prefix in an Array](https://www.geeksforgeeks.org/problems/longest-common-prefix-in-an-array5129/1)

---

# Problem Statement

Given an array of strings, find the **longest common prefix** shared by all the strings.

If there is no common prefix, return an empty string `""`.

### Example

```text
strs = ["flower", "flow", "flight"]

Common prefix = "fl"

Output = "fl"
```

Why?

```text
flower
flow
flight
^^
||
common
```

After `"fl"`, the characters are different.

---

# Core Concept ⭐

We use the **first string as the reference string**.

For every character of the first string:

```text
First string character
        ↓
Compare with same position
        ↓
in every other string
        ↓
If all match → add to answer
If any mismatch → stop
```

### Main Pattern

**Vertical String Comparison**

We compare characters **column-wise**:

```text
flower
flow
flight
↑
Compare column 0 → f
Compare column 1 → l
Compare column 2 → o ❌
```

So answer:

```text
"fl"
```

---

# Full Code

```cpp
class Solution {
public:
    string longestCommonPrefix(vector<string>& strs) {

        int n = strs.size();
        string ans = "";

        // Traverse the first string
        for(int i = 0; i < strs[0].size(); i++) {

            char ch = strs[0][i];

            bool match = true;

            // Compare with remaining strings
            for(int j = 1; j < n; j++) {

                // Character doesn't match
                // or string is shorter
                if(i >= strs[j].size() ||
                   ch != strs[j][i]) {

                    match = false;
                    break;
                }
            }

            if(match == true) {
                ans.push_back(ch);
            }
            else {
                break;
            }
        }

        return ans;
    }
};
```

---

# Step-by-Step Explanation

## 1. Take First String as Reference

```cpp
for(int i = 0; i < strs[0].size(); i++)
```

Suppose:

```text
strs = ["flower", "flow", "flight"]
```

We traverse:

```text
flower
^^^^^^
```

The first string tells us which characters we need to check.


## 2. Store Current Character

```cpp
char ch = strs[0][i];
```

For:

```text
i = 0
```

we get:

```text
ch = 'f'
```

For:

```text
i = 1
```

we get:

```text
ch = 'l'
```

## 3. Compare With Remaining Strings

```cpp
for(int j = 1; j < n; j++)
```

We start from `j = 1` because:

```text
strs[0]
```

is already our reference string.

For:

```text
i = 0
```

we check:

```text
flower[0]  = f
flow[0]    = f
flight[0]  = f
```

All match.

Therefore:

```cpp
ans.push_back('f');
```

Answer:

```text
"f"
```

---

# Why `i >= strs[j].size()`? ⭐

This condition is very important:

```cpp
if(i >= strs[j].size() ||
   ch != strs[j][i])
```

Suppose:

```text
strs = ["flower", "flow"]
```

At some point:

```text
i = 4
```

But:

```text
"flow"
```

has only 4 characters:

```text
f l o w
0 1 2 3
```

There is no:

```text
flow[4]
```

If we directly access:

```cpp
strs[j][i]
```

we can access an invalid index.

So first we check:

```cpp
i >= strs[j].size()
```

If true:

```text
String is already finished
        ↓
No common character
        ↓
Stop
```

### Important

The `||` operator also helps here because if:

```cpp
i >= strs[j].size()
```

is true, C++ does **not** evaluate:

```cpp
ch != strs[j][i]
```

This prevents invalid access.

---

## 4. `match` Variable

```cpp
bool match = true;
```

Initially we assume:

```text
Current character matches everyone
```

If any string fails:

```cpp
match = false;
break;
```



## 5. Add Character If Everyone Matches

```cpp
if(match == true) {
    ans.push_back(ch);
}
```

If current character exists and matches in **every string**, add it.

Otherwise:

```cpp
else {
    break;
}
```

Because once a character doesn't match, no further character can be part of the common prefix.

---

# Dry Run

Take:

```text
strs = ["flower", "flow", "flight"]
```

### Initial

```text
ans = ""
```



### i = 0

```text
ch = 'f'
```

Compare:

```text
flower[0] = f
flow[0]   = f
flight[0] = f
```

All match.

```text
ans = "f"
```



### i = 1

```text
ch = 'l'
```

Compare:

```text
flower[1] = l
flow[1]   = l
flight[1] = l
```

All match.

```text
ans = "fl"
```



### i = 2

```text
ch = 'o'
```

Compare:

```text
flower[2] = o
flow[2]   = o
flight[2] = i   ❌
```

Mismatch.

```text
match = false
```

Then:

```cpp
break;
```

Outer loop also stops.

Final:

```text
ans = "fl"
```

---

# Dry Run Table

| `i` | `ch` | `flower` | `flow` | `flight` | Result          |
| --: | :--: | :------: | :----: | :------: | --------------- |
|   0 |  `f` |     f    |    f   |     f    | Match → `f`     |
|   1 |  `l` |     l    |    l   |     l    | Match → `fl`    |
|   2 |  `o` |     o    |    o   |     i    | Mismatch → Stop |

### Final Answer

```text
"fl"
```

---

# Another Example

```text
strs = ["dog", "racecar", "car"]
```

At:

```text
i = 0
```

```text
dog[0]      = d
racecar[0]  = r
```

Mismatch immediately.

Therefore:

```text
ans = ""
```

---

# Why Can We Stop Immediately? ⭐

Suppose:

```text
flower
flow
flight
```

At index `2`:

```text
o != i
```

So `"o"` cannot be part of common prefix.

And anything after index `2` also cannot become part of the prefix.

Therefore:

```cpp
break;
```

is correct.

---

# Pattern Used ⭐

### **Vertical String Comparison**

Think:

```text
String 1 → reference
String 2 → compare same index
String 3 → compare same index
String 4 → compare same index
...
```

Visual:

```text
flower
flow
flight
│││
││└── mismatch
│└─── match
└──── match
```

### Recognition Trick

If the question asks:

> Find the common starting part/prefix among multiple strings.

Think:

**First string + same-index comparison with all strings.**

---

# Complexity ⏱️

Let:

* `N` = number of strings
* `M` = length of the shortest string

### Time Complexity

**`O(N × M)`**

In the worst case, we may compare every character of every string.

### Space Complexity

**`O(1)` auxiliary space**

Apart from the returned answer string.
