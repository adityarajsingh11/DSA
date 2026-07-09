# 📘 LeetCode 523: Continuous Subarray Sum

## 🔗 Question Link

**Problem:** LeetCode 523 - Continuous Subarray Sum

**Link:** [LeetCode 523 - Continuous Subarray Sum](https://leetcode.com/problems/continuous-subarray-sum/?utm_source=chatgpt.com)

---

# 📝 Problem Summary

Given an integer array `nums` and an integer `k`, determine whether there exists a **continuous subarray** of **length at least 2** whose sum is a multiple of `k`.

Mathematically,

```text
Subarray Sum % k == 0
```

Return

```text
true  → if such subarray exists

false → otherwise
```

---

#  Example

```text
nums = [23,2,4,6,7]

k = 6
```

Subarray

```text
2 + 4 = 6
```

Since

```text
6 % 6 = 0
```

Answer

```text
true
```

---

# 💡 Key Observation

Suppose

```text
PrefixSum[i] = S1

PrefixSum[j] = S2
```

Subarray Sum

```text
S2 - S1
```

We need

```text
(S2 - S1) % k == 0
```

Using modulo property

```text
S2 % k == S1 % k
```

👉 **If two prefix sums have the same remainder, then the subarray between them is divisible by `k`.**

---

# 📌 Algorithm

### Step 1

Maintain running prefix sum.

```cpp
sum += nums[i];
```



### Step 2

Compute remainder.

```cpp
rem = sum % k;
```


### Step 3

If this remainder has appeared before,

check subarray length.

```cpp
i - previousIndex >= 2
```

If yes

Return

```text
true
```


### Step 4

Otherwise store first occurrence.

```cpp
mp[rem] = i;
```

---

#  Dry Run

Input

```text
nums = [23,2,4,6,7]

k = 6
```

Initially

```text
sum = 0

map

0 → -1
```



## i = 0

```text
sum = 23

rem = 23 % 6 = 5
```

Store

```text
5 → 0
```

Map

```text
0 → -1

5 → 0
```


## i = 1

```text
sum = 25

rem = 1
```

Store

```text
1 → 1
```

Map

```text
0 → -1

5 → 0

1 → 1
```



## i = 2

```text
sum = 29

rem = 5
```

Already exists.

Previous Index

```text
0
```

Current Index

```text
2
```

Distance

```text
2 - 0 = 2
```

Length ≥ 2 ✅

Return

```text
true
```

Subarray

```text
2 4
```

Sum

```text
6
```

---

# 🎯 Why `mp[0] = -1`?

Suppose

```text
nums = [2,4]

k = 6
```

Prefix Sum

```text
6
```

Remainder

```text
0
```

Map already contains

```text
0 → -1
```

Distance

```text
1 - (-1) = 2
```

Valid subarray

```text
[2,4]
```

Without

```cpp
mp[0] = -1;
```

you would miss subarrays starting from index `0`.

---

# 🎯 Why Store Only the First Occurrence?

Example

```text
Remainder = 5

Index

0

2

5
```

We keep

```text
5 → 0
```

Why?

Because using the earliest index gives the **longest possible subarray**, making it easier to satisfy the **length ≥ 2** condition.

So never overwrite

```cpp
mp[rem] = i;
```

if the remainder already exists.

---

## ⏱️ Time Complexity

Each element is processed once.

```text
O(N)
```


## 📦 Space Complexity

HashMap stores remainders.

```text
O(min(N, K))
```

In the worst case, there can be at most `min(N, k)` distinct remainders.
