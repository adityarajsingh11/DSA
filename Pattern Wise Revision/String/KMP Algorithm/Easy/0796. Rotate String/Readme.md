# 📘 LeetCode 796: Rotate String (KMP Solution)

## 🔗 Question Link

**Problem:** LeetCode 796 - Rotate String

**Link:** [LeetCode 796 - Rotate String](https://leetcode.com/problems/rotate-string/?utm_source=chatgpt.com)

---

# 📝 Problem Summary

You are given two strings:

* `s`
* `goal`

Return **true** if `goal` can be obtained by rotating `s`.

Otherwise return **false**.

---

#  Example

```text
s = "abcde"

goal = "cdeab"
```

Possible Rotations

```text
abcde

↓

bcdea

↓

cdeab ✅
```

Answer

```text
true
```

---

# 🧠 Pattern Used

```text
KMP (Knuth Morris Pratt)

+

String Matching
```

---

# 💡 Key Observation

Instead of rotating the string every time,

create

```text
text = s + s
```

Example

```text
s = abcde

↓

text = abcdeabcde
```

Now simply check

```text
goal

↓

exists inside

↓

text
```

If yes,

`goal` is a valid rotation.

---

#  Why `s + s`?

Suppose

```text
s = abcde
```

All rotations

```text
abcde

bcdea

cdeab

deabc

eabcd
```

Now make

```text
abcdeabcde
```

Every rotation automatically becomes a substring.

---

#  Algorithm

### Step 1

Length must be equal.

```cpp
if(s.size()!=goal.size())
    return false;
```



### Step 2

Create doubled string.

```cpp
string text = s + s;
```


### Step 3

Build LPS for `goal`.

```cpp
vector<int> lps(goal.size(),0);

lpsfind(lps,goal);
```


### Step 4

Run KMP.

Search

```text
goal

inside

text
```

If found

```cpp
return true;
```

Else

```cpp
return false;
```

---

# 🎯 Why LPS?

Without LPS

```text
Mismatch

↓

Start from beginning

↓

Repeated comparisons
```

Time

```text
O(N²)
```

---

With LPS

```text
Mismatch

↓

Jump using LPS

↓

No repeated comparisons
```

Time

```text
O(N)
```

---
# Dry Run

## Input

```text
s = "abcde"

goal = "cdeab"
```

## Step 1 : Length Check

```cpp
if(s.size() != goal.size())
```

Both lengths = **5**

✅ Continue.


## Step 2 : Create Text

```cpp
text = s + s;
```

```text
text = "abcdeabcde"
```

Now our problem becomes

```text
Find

cdeab

inside

abcdeabcde
```


## Step 3 : Build LPS of Goal

Pattern

```text
goal = c d e a b
```

Indexes

```text
0 1 2 3 4
```

Initially

```text
prefix = 0
suffix = 1

LPS = [0,0,0,0,0]
```


### Iteration 1

```text
prefix = 0
suffix = 1

c vs d
```

Mismatch

```text
prefix == 0
```

So

```text
LPS[1] = 0
suffix++
```

LPS

```text
0 0 0 0 0
```


### Iteration 2

```text
prefix = 0
suffix = 2

c vs e
```

Mismatch

```text
LPS[2]=0
```

LPS

```text
0 0 0 0 0
```



### Iteration 3

```text
prefix=0
suffix=3

c vs a
```

Mismatch

```text
LPS[3]=0
```

LPS

```text
0 0 0 0 0
```



### Iteration 4

```text
prefix=0
suffix=4

c vs b
```

Mismatch

```text
LPS[4]=0
```

Final LPS

```text
0 0 0 0 0
```



## LPS Table

| Index | Character | LPS |
| ----: | --------- | --: |
|     0 | c         |   0 |
|     1 | d         |   0 |
|     2 | e         |   0 |
|     3 | a         |   0 |
|     4 | b         |   0 |



## Step 4 : Start KMP

Initially

```text
text = abcdeabcde

goal = cdeab

first = 0

second = 0
```



### Iteration 1

```text
text[first]

a

goal[second]

c
```

Mismatch

```text
second==0

↓

first++
```

```text
first=1
second=0
```

### Iteration 2

```text
b

vs

c
```

Mismatch

```text
first=2
```


### Iteration 3

```text
c

vs

c
```

Match ✅

```text
first=3

second=1
```


### Iteration 4

```text
d

vs

d
```

Match

```text
first=4

second=2
```



### Iteration 5

```text
e

vs

e
```

Match

```text
first=5

second=3
```

### Iteration 6

```text
a

vs

a
```

Match

```text
first=6

second=4
```


### Iteration 7

```text
b

vs

b
```

Match

```text
first=7

second=5
```

Now

```cpp
second == goal.size()
```

means

```text
5 == 5
```

Pattern found.

Return

```text
true
```

## KMP Pointer Table

| first | second | text[first] | goal[second] | Action        |
| ----: | -----: | ----------- | ------------ | ------------- |
|     0 |      0 | a           | c            | Mismatch      |
|     1 |      0 | b           | c            | Mismatch      |
|     2 |      0 | c           | c            | Match         |
|     3 |      1 | d           | d            | Match         |
|     4 |      2 | e           | e            | Match         |
|     5 |      3 | a           | a            | Match         |
|     6 |      4 | b           | b            | Match         |
|     7 |      5 | -           | -            | Pattern Found |



## Final Answer

```text
Return true
```

---

## Why LPS Didn't Help Here?

Notice

```text
Pattern

c d e a b
```

There is **no repeating prefix and suffix**.

So

```text
LPS

0 0 0 0 0
```

Since every LPS value is `0`, KMP behaves almost like normal matching because there are no repeated patterns to skip.


## 🌟 Let's see an example where LPS is useful

Suppose

```text
goal = ABABC
```

LPS

```text
0 0 1 2 0
```

Now imagine during searching you matched

```text
ABAB
```

and then got a mismatch.

### ❌ Without LPS

```text
ABAB

↓

Mismatch

↓

Start from beginning

↓

Compare A again
```


### ✅ With LPS

LPS tells us

```text
AB

already matches

↓

Jump to index = 2

↓

Don't compare A and B again
```

This skipping is what makes **KMP run in O(N)**.

---

## ⏱️ Time Complexity

| Operation   | Complexity |
| ----------- | ---------- |
| Build LPS   | O(N)       |
| KMP Search  | O(N)       |
| **Overall** | **O(N)**   |


## 📦 Space Complexity

```text
O(N)
```

(LPS array)


