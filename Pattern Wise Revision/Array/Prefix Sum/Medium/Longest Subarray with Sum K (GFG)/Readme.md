# GFG - Longest Subarray with Sum K

**Question Link:**
[https://www.geeksforgeeks.org/problems/longest-sub-array-with-sum-k0809/1](https://www.geeksforgeeks.org/problems/longest-sub-array-with-sum-k0809/1)

---

# Problem Summary

Given:

* An integer array `arr[]`
* An integer `k`

Find the **length of the longest subarray** whose sum is exactly **K**.

If no such subarray exists, return **0**.

---

# Example

### Input

```text id="wkw1q4"
arr = [10,5,2,7,1,-10]

k = 15
```

Subarrays having sum = 15

```text id="1p3np0"
[10,5]

Length = 2
```

```text id="kg4o34"
[5,2,7,1]

Length = 4
```

```text id="4q63vt"
[10,5,2,7,1,-10]

Length = 6
```

Answer

```text id="6i9c7d"
6
```

---

# Why Not Sliding Window?

Because the array contains

```text id="lb0o7n"
Negative Numbers
```

Example

```text id="z36q7j"
10 5 2 7 1 -10
```

Sliding Window only works when all numbers are **positive**.

Negative numbers can decrease the sum unexpectedly.

So,

```text id="2l5ls0"
Sliding Window ❌

Prefix Sum + HashMap ✅
```

---

# Key Idea

Calculate Prefix Sum.

Formula

```text id="q7djlwm"
Subarray Sum = Current Prefix Sum - Previous Prefix Sum
```

Therefore

```text id="jlwm301"
Previous Prefix = Current Prefix - K
```

This is the main trick.

---

# Visualization

Suppose

```text id="jlwm302"
arr

10 5 2 7 1 -10
```

Prefix Sum

| Index | Element | Prefix Sum |
| ----: | ------: | ---------: |
|     0 |      10 |         10 |
|     1 |       5 |         15 |
|     2 |       2 |         17 |
|     3 |       7 |         24 |
|     4 |       1 |         25 |
|     5 |     -10 |         15 |

Suppose

Current Prefix

```text id="’wini303"
25
```

Need

```text id="’wini304"
K = 15
```

Compute

```text id="’wini305"
25 - 15 = 10
```

If prefix sum

```text id="’wini306"
10
```

already exists,

then

```text id="’wini307"
Subarray Sum = 15
```

---

# Formula to Remember

```text id="’wini308"
Need

Previous Prefix = Current Prefix - K
```

---

# Algorithm

```text id="’wini309"
1. Create HashMap.

2. Maintain Prefix Sum.

3. Traverse the array.

4. Add current element into Prefix Sum.

5. If Prefix Sum == K
      Answer = i+1

6. Check if (PrefixSum-K) exists.

7. If yes
      Update maximum length.

8. Store Prefix Sum only for the first occurrence.
```


---

# Dry Run

Input

```text id="’wini310"
arr = [10,5,2,7,1,-10]

k = 15
```


## Initial

```text id="’wini311"
sum = 0

ans = 0

map = {}
```


## i = 0

Element

```text id="’wini312"
10
```

Prefix Sum

```text id="’wini313"
10
```

Need

```text id="’wini314"
10-15 = -5
```

Not found.

Store

```text id="’wini315"
10 → 0
```

## i = 1

Element

```text id="’wini316"
5
```

Prefix Sum

```text id="’wini317"
15
```

Since

```text id="’wini318"
sum == k
```

Answer

```text id="’wini319"
2
```

Store

```text id="’wini320"
15 → 1
```



## i = 2

Prefix Sum

```text id="’wini321"
17
```

Need

```text id="’wini322"
2
```

Not found.

Store

```text id="’wini323"
17 → 2
```



## i = 3

Prefix Sum

```text id="’wini324"
24
```

Need

```text id="’wini325"
9
```

Not found.

Store

```text id="’wini326"
24 → 3
```


## i = 4

Prefix Sum

```text id="’wini327"
25
```

Need

```text id="’wini328"
10
```

Found

```text id="’wini329"
10 → 0
```

Length

```text id="’wini330"
4 - 0 = 4
```

Answer

```text id="’wini331"
4
```

Store

```text id="’wini332"
25 → 4
```


## i = 5

Element

```text id="’wini333"
-10
```

Prefix Sum

```text id="’wini334"
15
```

Again

```text id="’wini335"
sum == k
```

Length

```text id="’wini336"
(i+1) = 6
```

Answer

```text id="’wini337"
6
```

Do NOT overwrite

```text id="’wini338"
15 → 1
```

because we keep the **first occurrence**.

## Dry Run Table

|  i | Element | Prefix Sum | Need (`sum-k`) |   Found   | Max Length |
| -: | ------: | ---------: | -------------: | :-------: | ---------: |
|  0 |      10 |         10 |             -5 |     ❌     |          0 |
|  1 |       5 |         15 |              0 |     ❌     |          2 |
|  2 |       2 |         17 |              2 |     ❌     |          2 |
|  3 |       7 |         24 |              9 |     ❌     |          2 |
|  4 |       1 |         25 |             10 | ✅ (idx 0) |          4 |
|  5 |     -10 |         15 |              0 |     ❌     |          6 |

---

# Why Store First Occurrence?

Suppose

```text id="’wini339"
Prefix Sum = 15
```

appears at

```text id="’wini340"
Index 2

Index 7
```

For longest subarray,

we need the

```text id="’wini341"
Earliest Index
```

Therefore

```cpp
if(mp.find(sum)==mp.end())
{
    mp[sum]=i;
}
```

We never overwrite it.

---

## Time Complexity

Each element is visited once.

HashMap operations are O(1).

```text id="’wini342"
O(N)
```
## Space Complexity

HashMap stores prefix sums.

```text id="’wini343"
O(N)
```
