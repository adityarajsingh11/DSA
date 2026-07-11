# 📘 LeetCode 541: Reverse String II

## 🔗 Question Link

**Link:** [LeetCode 541 - Reverse String II](https://leetcode.com/problems/reverse-string-ii/?utm_source=chatgpt.com)

---

# 📝 Problem Summary

You are given:

* A string `s`
* An integer `k`

You have to process the string **in blocks of `2*k` characters**.

For every block:

* ✅ Reverse the **first `k` characters**.
* ✅ Leave the **next `k` characters** unchanged.

Repeat until the string ends.

---

# 📌 Rules

### Case 1: Remaining characters ≥ 2*k

Reverse only the first `k`.

Example

```text
s = "abcdefgh"

k = 2

ab cd | ef gh

↓

ba cd | fe gh

Answer = "bacdfegh"
```

### Case 2: Remaining characters < k

Reverse **all remaining** characters.

Example

```text
s = "abcdefg"

k = 4
First Four = "abcd"
Remaining = "efg"

Reverse first 4 only

↓

dcbaefg
```

### Case 3: Remaining characters are between k and 2*k

Reverse only the first `k`.

Example

```text
s = "abcdefg"

k = 2

ab cd | ef g

↓

ba cd | fe g

Answer = "bacdfeg"
```
---

# 💡 Main Idea

Move in blocks of

```text
2*k
```

At every block

```text
Reverse first k

↓

Skip next k

↓

Repeat
```

---

# Why `i += 2*k` ?

Question says

```text
Reverse first k

    ↓

Skip next k
```

Total processed

```text
k + k

=

2*k
```

Hence

```cpp
for(int i=0;i<n;i+=2*k)
```

---

# Why

```cpp
left=i;
```

Because reversing always starts from the beginning of the current block.

Example

```text
abcdefg

0123456

i=4

↓

e
```

---

# Why

```cpp
right=min(i+k-1,n-1);
```

Suppose

```text
s="abcdefg"

k=3
```

Last iteration

```text
i=6
```

Formula

```text
right

=

6+3-1

=

8
```

But last index is

```text
6
```

So

```cpp
right=min(8,6)

=

6
```

No out-of-bound error.

---

# Dry Run 1

## Input

```text
s = "abcdefg"

k = 2
```

Initial

```text
abcdefg

0123456
```


## Iteration 1

```text
i = 0
```

```text
left = 0

right = 1
```

Reverse

```text
a b
↓ ↓
b a
```

String

```text
bacdefg
```


## Iteration 2

Jump

```text
i = 4
```

Current

```text
bacdefg
```

```text
left = 4

right = 5
```

Reverse

```text
e f
↓ ↓
f e
```

String

```text
bacdfeg
```


## Iteration 3

```text
i=8
```

Loop ends.

Final Answer

```text
bacdfeg
```

---

# Dry Run 2 (Less than k Characters Left)

Input

```text
s="abcdefgh"

k=3
```

Initial

```text
abcdefgh

01234567
```

## Iteration 1

```text
i=0
```

Reverse

```text
abc

↓

cba
```

String

```text
cbadefgh
```

## Iteration 2

Jump

```text
i=6
```

Remaining

```text
gh
```

```text
left=6

right=min(8,7)

=7
```

Reverse

```text
g h

↓

h g
```

Final

```text
cbadefhg
```

---

# 🌳 Dry Run 3 (Exactly 2*k Characters)

Input

```text
s="abcdefgh"

k=2
```

Initial

```text
abcdefgh
```

Block

```text
ab cd

ef gh
```

Reverse first 2

```text
ba cd

fe gh
```

Answer

```text
bacdfegh
```

---

# 📊 Visualization

```text
abcdefg

↓

ab | cd

Reverse

↓

ba | cd

↓

Jump 4

↓

ef | g

Reverse

↓

fe | g

↓

Answer

bacdfeg
```

---

## ⏱️ Time Complexity

Every character is visited at most once.

```text
O(N)
```

# 📦 Space Complexity

```text
O(1)
```

