
# 📝 LeetCode 830 - Positions of Large Groups

### Leetcode Link

[https://leetcode.com/problems/positions-of-large-groups/](https://leetcode.com/problems/positions-of-large-groups/)

### GFG Link

Exact same GFG problem available nahi hai.

---

# Problem Statement

Humein ek string `s` di gayi hai.

String mein **consecutive same characters** ka group find karna hai.

Agar kisi group ka size **3 ya usse zyada** hai, to us group ke:

```text
[starting index, ending index]
```

answer mein add karne hain.

### Example

```text
s = "abbxxxxzzy"
```

Groups:

```text
a       → size 1 ❌
bb      → size 2 ❌
xxxx    → size 4 ✅
zz      → size 2 ❌
y       → size 1 ❌
```

So answer:

```text
[[3,6]]
```

---

# Core Concept ⭐

Is question ka main concept hai:

> **Consecutive same characters ko ek group ki tarah process karna.**

Hum **2 pointers** use karenge:

```text
i → group ka starting index
j → group ke end ko find karega
```

Example:

```text
s = "abbxxxxzzy"
     ↑
     i
```

`j` ko aage move karte rahenge jab tak same character mil raha hai.

```text
xxxx
↑  ↑
i  j
```

Jab different character mil jaata hai, current group complete ho gaya.

---

# Important Formula ⭐⭐

```cpp
j - i
```

Group ka size batata hai.

Why?

Suppose:

```text
i = 3
j = 7
```

Characters:

```text
3 4 5 6
x x x x
```

Group size:

```text
7 - 3 = 4
```

Notice `j = 7` actual group ka index nahi hai.

`j` **next different character ke index** par hota hai.

Therefore last character ka index:

```cpp
j - 1
```

So answer mein:

```cpp
ans.push_back({i, j - 1});
```

---

# Code

```cpp
class Solution {
public:
    vector<vector<int>> largeGroupPositions(string s) {

        vector<vector<int>> ans;

        int n = s.size();
        int i = 0;

        while(i < n) {

            int j = i;

            // Same characters ko count karo
            while(j < n && s[j] == s[i]) {
                j++;
            }

            // Group ka size = j - i
            if(j - i >= 3) {
                ans.push_back({i, j - 1});
            }

            // Next group par jao
            i = j;
        }

        return ans;
    }
};
```

---

# Code Explanation

## 1. Answer vector

```cpp
vector<vector<int>> ans;
```

Isme large groups ke starting aur ending indices store honge.

Example:

```text
[[3,6], [9,11]]
```

---

## 2. String ki length

```cpp
int n = s.size();
```

Example:

```text
s = "abbxxxxzzy"
n = 10
```

---

## 3. `i = 0`

```cpp
int i = 0;
```

`i` current group ka **starting index** hai.

```text
s = abbxxxxzzy
    ↑
    i
```

---

# 4. Outer While Loop

```cpp
while(i < n)
```

Ye har group ko process karega.

Important:

```text
i = group ka starting point
```

---

# 5. `j = i`

```cpp
int j = i;
```

`j` current group ke andar aage move karega.

Example:

```text
s = "abbxxxxzzy"

i
↓
a b b x x x x z z y
```

Initially:

```text
i = 0
j = 0
```

---

# 6. Same Characters Find Karna ⭐

```cpp
while(j < n && s[j] == s[i]) {
    j++;
}
```

Ye loop tab tak chalega jab tak:

1. `j` string ke andar hai
2. `s[j]` same character hai jo `s[i]` hai

---

# 🔥 Detailed Dry Run

Take:

```text
s = "abbxxxxzzy"
```

Indexes:

```text
Index:  0 1 2 3 4 5 6 7 8 9
        a b b x x x x z z y
```

---

## Group 1 → `"a"`

Initially:

```text
i = 0
j = 0
```

Check:

```cpp
s[j] == s[i]
s[0] == s[0]
a == a
```

True:

```cpp
j++;
```

Now:

```text
j = 1
```

Again check:

```text
s[1] == s[0]
b == a
```

False.

So inner loop stops.

Current group:

```text
a
```

Starting index:

```text
i = 0
```

Ending index:

```text
j - 1 = 0
```

Size:

```text
j - i = 1 - 0 = 1
```

Since:

```text
1 < 3
```

❌ Not a large group.

Then:

```cpp
i = j;
```

So:

```text
i = 1
```

---

## Group 2 → `"bb"`

Now:

```text
i = 1
j = 1
```

```text
s[1] = b
s[2] = b
```

Same, so `j` moves:

```text
j = 3
```

Now:

```text
s[3] = x
s[1] = b
```

Different.

So group:

```text
bb
```

Indices:

```text
1 → 2
```

Size:

```text
j - i
= 3 - 1
= 2
```

`2 < 3`

❌ Not large.

Then:

```cpp
i = j;
```

So:

```text
i = 3
```

---

## Group 3 → `"xxxx"` ⭐

Now:

```text
i = 3
j = 3
```

String:

```text
0 1 2 3 4 5 6 7 8 9
a b b x x x x z z y
      ↑       ↑
      i       group
```

### j = 3

```text
s[3] == s[3]
x == x
```

Move:

```text
j = 4
```

### j = 4

```text
s[4] == s[3]
x == x
```

Move:

```text
j = 5
```

### j = 5

```text
s[5] == s[3]
x == x
```

Move:

```text
j = 6
```

### j = 6

```text
s[6] == s[3]
x == x
```

Move:

```text
j = 7
```

Now:

```text
s[7] == s[3]

z == x
```

❌ Different.

So inner loop stops.

Now:

```text
i = 3
j = 7
```

Group:

```text
xxxx
```

Starting index:

```text
i = 3
```

Ending index:

```text
j - 1 = 6
```

Size:

```text
j - i
= 7 - 3
= 4
```

Since:

```text
4 >= 3
```

✅ Large group.

So:

```cpp
ans.push_back({3, 6});
```

Answer:

```text
[[3,6]]
```

Then:

```cpp
i = j;
```

So:

```text
i = 7
```

---

## Group 4 → `"zz"`

```text
i = 7
j = 7
```

Characters:

```text
z z
↑ ↑
```

`j` moves:

```text
7 → 8 → 9
```

So:

```text
i = 7
j = 9
```

Size:

```text
j - i
= 9 - 7
= 2
```

❌ Not large.

Then:

```cpp
i = 9;
```

---

## Group 5 → `"y"`

```text
i = 9
j = 9
```

`j` moves:

```text
j = 10
```

because string ends.

Size:

```text
j - i
= 10 - 9
= 1
```

❌ Not large.

Then:

```text
i = 10
```

Now:

```cpp
i < n
10 < 10
```

False.

Loop ends.

---

# Final Answer

```text
[[3,6]]
```

---

# 🔥 Dry Run Summary Table

| Group  | `i` | `j` | Size `j-i` | Large? | Range   |
| ------ | --: | --: | ---------: | ------ | ------- |
| `a`    |   0 |   1 |          1 | ❌      | —       |
| `bb`   |   1 |   3 |          2 | ❌      | —       |
| `xxxx` |   3 |   7 |          4 | ✅      | `[3,6]` |
| `zz`   |   7 |   9 |          2 | ❌      | —       |
| `y`    |   9 |  10 |          1 | ❌      | —       |

---

# Why `j - 1`? ⭐⭐⭐

Ye question ka **most important point** hai.

Suppose:

```text
s = "xxxx"
```

Indexes:

```text
3 4 5 6
x x x x
```

`i = 3`

`j` same characters ke baad:

```text
j = 7
```

But index `7` par `x` hai hi nahi.

```text
3 4 5 6 7
x x x x ?
        ↑
        j
```

Therefore:

```text
Last index = j - 1
           = 7 - 1
           = 6
```

Hence:

```cpp
ans.push_back({i, j - 1});
```

---

# Why `i = j`?

After current group complete ho gaya:

```text
a b b x x x x z z y
↑     ↑
i     j
```

`j` exactly **next group ke starting index** par hai.

So:

```cpp
i = j;
```

means:

> Ab next group se processing start karo.

Agar `i++` karte, to kuch characters skip/reprocess ho sakte hain.

---

# Complexity

Har character ko maximum ek baar `j` traverse karta hai.

Therefore:

```text
Time Complexity  = O(n)
Space Complexity = O(1)
```

`ans` mein output store karne ki space ko exclude karke.
