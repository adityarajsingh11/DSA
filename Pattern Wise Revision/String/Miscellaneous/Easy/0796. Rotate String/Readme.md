# 📘 LeetCode 796: Rotate String

## 🔗 Question Link

**Link:** [LeetCode 796 - Rotate String](https://leetcode.com/problems/rotate-string/?utm_source=chatgpt.com)

---

# 📝 Problem Summary 

You are given two strings:

* `s`
* `goal`

Return **true** if `goal` can be obtained by rotating `s`.

Otherwise return **false**.

---

# Example 1

```text
Input

s = "abcde"

goal = "cdeab"
```

Rotation

```text
abcde

↓

bcdea

↓

cdeab
```

Output

```text
true
```

---

# Example 2

```text
Input

s = "abcde"

goal = "abced"
```

Possible Rotations

```text
abcde

↓

bcdea

↓

cdeab

↓

deabc

↓

eabcd
```

`abced` is never formed.

Output

```text
false
```

---

# 💡 Intuition

Rotate the string **one time** in every iteration.

After each rotation,

compare it with `goal`.

If both strings become equal,

return **true**.

Otherwise,

after trying all possible rotations,

return **false**.

---

# 📌 Algorithm

### Step 1

If lengths are different,

```cpp
return false;
```

because strings of different lengths can never become equal.


### Step 2

Repeat `n` times.

```cpp
for(int i=0;i<s.size();i++)
```

### Step 3

Check

```cpp
if(s == goal)
```

If equal,

```cpp
return true;
```

### Step 4

Rotate the string by one position.

```cpp
s = s.substr(1) + s[0];
```

### Step 5

If no rotation matches,

```cpp
return false;
```

---

# Dry Run

### Input

```text
s = "abcde"

goal = "cdeab"
```

Initially

```text
s = abcde
```

### Iteration 1

Compare

```text
abcde == cdeab

False
```

Rotate

```text
abcde

↓

bcdea
```


### Iteration 2

Compare

```text
bcdea == cdeab

False
```

Rotate

```text
bcdea

↓

cdeab
```

### Iteration 3

Compare

```text
cdeab == cdeab

True
```

Return

```text
true
```

---

# 🎯 How Rotation Works?

Code

```cpp
s = s.substr(1) + s[0];
```

Example

```text
s = abcde
```

### Step 1

```cpp
s.substr(1)
```

returns

```text
bcde
```


### Step 2

```cpp
s[0]
```

returns

```text
a
```

### Step 3

Combine both

```text
bcde + a

↓

bcdea
```

So,

```cpp
s = s.substr(1) + s[0];
```

means

```text
Move the first character to the end.

↓

Left Rotate by 1
```

---

## ⏱️ Time Complexity

There are **N** rotations.

Each rotation uses

```cpp
substr()
```

which takes **O(N)** time.

Overall

```text
O(N²)
```


## 📦 Space Complexity

```text
O(N)
```

because `substr()` creates a new string.


---
---
# Optimized Approach Using Leetcode 28 
## This is solved using KMP so solution in KMP Algorithm
