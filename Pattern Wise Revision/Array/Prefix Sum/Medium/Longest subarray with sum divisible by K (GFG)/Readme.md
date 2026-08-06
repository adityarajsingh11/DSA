# 📘 GFG: Longest Subarray with Sum Divisible by K

## 🔗 Question Link

**Link:** [GeeksforGeeks - Longest Subarray with Sum Divisible by K](https://www.geeksforgeeks.org/problems/longest-subarray-with-sum-divisible-by-k1259/1?utm_source=chatgpt.com)

---

# 📝 Problem Summary

Given an array `nums[]` and an integer `k`, find the **length of the longest subarray** whose sum is divisible by `k`.

Condition

```text
Subarray Sum % k == 0
```

Return the **maximum length**.

---

#  Example

```text
nums = [2, 7, 6, 1, 4, 5]

k = 3
```

Longest Subarray

```text
7 + 6 + 1 + 4 = 18
```

Since

```text
18 % 3 = 0
```

Length

```text
4
```

Output

```text
4
```

---

## Pattern Used

```text
Prefix Sum
      +
Modulo Arithmetic
      +
HashMap
```

This is almost the **same pattern** as **LeetCode 523**, but instead of checking existence, we maximize the subarray length.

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

If

```text
(S2 - S1) % k == 0
```

Then

```text
S2 % k == S1 % k
```

👉 If **two prefix sums have the same remainder**, then the subarray between them is divisible by `k`.

---

# 📌 Algorithm

### Step 1

Maintain prefix sum.

```cpp
sum += nums[i];
```



### Step 2

Find remainder.

```cpp
rem = ((sum % k) + k) % k;
```


### Step 3

If remainder already exists,

calculate length.

```cpp
length = i - mp[rem];
```

Update answer.


### Step 4

Otherwise

store first occurrence.

```cpp
mp[rem] = i;
```

---

#  Dry Run

Input

```text
nums = [2,7,6,1,4,5]

k = 3
```

Initially

```text
sum = 0

map

0 → -1

ans = 0
```



## i = 0

```text
sum = 2

rem = 2
```

Store

```text
2 → 0
```



## i = 1

```text
sum = 9

rem = 0
```

Already exists

```text
length = 1 - (-1)

= 2
```

```text
ans = 2
```



## i = 2

```text
sum = 15

rem = 0
```

Length

```text
2 - (-1)

= 3
```

```text
ans = 3
```


## i = 3

```text
sum = 16

rem = 1
```

Store

```text
1 → 3
```


## i = 4

```text
sum = 20

rem = 2
```

Already exists

Previous Index

```text
0
```

Length

```text
4 - 0 = 4
```

```text
ans = 4
```


## i = 5

```text
sum = 25

rem = 1
```

Previous Index

```text
3
```

Length

```text
5 - 3 = 2
```

No update.


Final Answer

```text
4
```

---

# 🎯 Why `mp[0] = -1`?

Suppose

```text
nums = [3,6]

k = 3
```

Prefix Sum

```text
3
```

Remainder

```text
0
```

Length

```text
0 - (-1)

= 1
```

Next

```text
sum = 9

rem = 0
```

Length

```text
1 - (-1)

= 2
```

Without

```cpp
mp[0] = -1;
```

subarrays starting from index `0` would not be counted correctly.

---

# 🎯 Why Store First Occurrence?

Example

```text
Remainder 2

appears at

0

4

7
```

Longest subarray comes from

```text
7 - 0 = 7
```

If you overwrite

```cpp
mp[2] = 4;
```

then

```text
7 - 4 = 3
```

You lose the longest answer.

So always store the **first occurrence** only.

---

# 🎯 Why Handle Negative Remainders?

If array contains negative numbers,

```cpp
sum % k
```

can become negative in C++.

Normalize it.

```cpp
rem = ((sum % k) + k) % k;
```

Example

```text
sum = -2

k = 3

-2 % 3 = -2
```

Normalize

```text
(-2 + 3) % 3

= 1
```

Now remainder is always in

```text
0 to k-1
```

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

At most one entry per distinct remainder.
