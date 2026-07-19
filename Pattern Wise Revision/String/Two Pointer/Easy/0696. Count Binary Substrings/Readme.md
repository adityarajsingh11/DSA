# 📘 LeetCode 696: Count Binary Substrings

## 🔗 Question Link

**Link:** [LeetCode 696 - Count Binary Substrings](https://leetcode.com/problems/count-binary-substrings/?utm_source=chatgpt.com)

---

# 📝 Problem Summary

Given a binary string `s` containing only `'0'` and `'1'`.

Count the number of **substrings** such that:

* Number of `0`s = Number of `1`s
* All `0`s are together.
* All `1`s are together.

---

### Example 1

```text
Input:
s = "00110011"

Output:
6

Valid Substrings:
0011
01
1100
10
0011
01
```

---

### Example 2

```text
Input:
s = "10101"

Output:
4

Valid Substrings:
10
01
10
01
```
---

# Main Observation

Every valid substring is formed by **exactly two adjacent groups**.

Example

```text
00110011

↓

00 | 11 | 00 | 11
```

Group Sizes

```text
2 | 2 | 2 | 2
```

#### Another Example

```text
0001111

↓

000 | 1111

↓

3 | 4
```

---

# 🧠 Intuition (How to Think)

Instead of checking every substring,

break the string into **groups**.

Example

```text
00011

↓

000 | 11

↓

3 | 2
```

Possible valid substrings

```text
01

0011
```

Only **2**

Why?

Because the smaller group finishes first.

```text
Answer = min(3,2)

= 2
```
#### Another Example

```text
001111

↓

00 | 1111

↓

2 | 4
```

Possible

```text
01

0011
```

Answer

```text
min(2,4)

=

2
```

---

# Important Observation

For every adjacent group,

```text
Answer += min(previousGroupLength, currentGroupLength)
```

Example

```text
00110011

↓

2 | 2 | 2 | 2

↓

min(2,2)
+
min(2,2)
+
min(2,2)

=

6
```

---

# ❓ Why Minimum?

Example

```text
00000 | 11

↓

5 | 2
```

We can only pair

```text
0 ↔ 1

0 ↔ 1
```

Extra

```text
0 0 0
```

cannot be used.

Therefore

```text
Answer = min(5,2)

= 2
```


#### Another Example

```text
000 | 11111

↓

3 | 5
```

Possible Pairs

```text
0 ↔ 1

0 ↔ 1

0 ↔ 1
```

Extra

```text
1 1
```

remain unused.

Answer

```text
min(3,5)

=

3
```

---

# ❓ Why Only Adjacent Groups?

Example

```text
00 | 11 | 00
```

Can we use

```text
First 00

and

Last 00 ?
```

❌ No.

Substring must be **continuous**.

We cannot skip

```text
11
```

Hence only adjacent groups contribute.

---

#  Variable Meaning

```cpp
prev = Previous Group Length

curr = Current Group Length

i = Current Index
```

⚠️ Don't confuse `prev` and `curr` with indices.

They store **lengths**, not positions.

---

# 📌 Algorithm

### Step 1

Initialize

```cpp
prev = 0;    // previous group length

curr = 1;    // current group length (index 0 se start)

ans = 0;
```


### Step 2

Traverse from index `1`.

If same character

```cpp
curr++;
```

Current group becomes larger.


### Step 3

If character changes

```cpp
ans += min(prev,curr);

prev = curr;

curr = 1;
```

Old group ends.

New group starts.


### Step 4

After loop

```cpp
ans += min(prev,curr);
```

Last group bhi count karo.

---

#  Dry Run

## Input

```text
Index : 0 1 2 3 4 5 6 7
String: 0 0 1 1 0 0 1 1
```

Groups

```text
00 | 11 | 00 | 11
```

Lengths

```text
2 | 2 | 2 | 2
```


### Initially

```text
prev = 0      // previous group ki length

curr = 1      // current group me sirf index 0 wala '0' hai

ans = 0
```


## i = 1 (Second 0)

```text
Index : 1
Char  : 0
```

Compare

```text
s[1] == s[0]

0 == 0 ✅
```

Same group

```text
curr = 2

prev = 0

ans = 0
```


## i = 2 (First 1)

```text
Index : 2
Char  : 1
```

Compare

```text
s[2] != s[1]

1 != 0 ✅
```

Group Changed

```text
ans += min(0,2)

= 0
```

Update

```text
prev = 2

curr = 1

ans = 0
```

## i = 3 (Second 1)

```text
Index : 3
Char  : 1
```

Compare

```text
1 == 1 ✅
```

Same group

```text
curr = 2

prev = 2

ans = 0
```


## i = 4 (First 0)

```text
Index : 4
Char  : 0
```

Compare

```text
0 != 1 ✅
```

Group Changed

```text
ans += min(2,2)

= 2
```

Update

```text
prev = 2

curr = 1

ans = 2
```

## i = 5 (Second 0)

```text
Index : 5
Char  : 0
```

Compare

```text
0 == 0 ✅
```

Same group

```text
curr = 2

prev = 2

ans = 2
```


## i = 6 (First 1)

```text
Index : 6
Char  : 1
```

Compare

```text
1 != 0 ✅
```

Group Changed

```text
ans += min(2,2)

= 2
```

Update

```text
prev = 2

curr = 1

ans = 4
```


## i = 7 (Second 1)

```text
Index : 7
Char  : 1
```

Compare

```text
1 == 1 ✅
```

Same group

```text
curr = 2

prev = 2

ans = 4
```


## Loop Finished

Last group abhi count nahi hua tha.

```text
ans += min(prev,curr)

= min(2,2)

= 2
```

Final

```text
ans = 6
```

---

# 📊 Complexity

### Time Complexity

```text
O(N)
```

Single traversal.


### Space Complexity

```text
O(1)
```

Only three variables are used.
