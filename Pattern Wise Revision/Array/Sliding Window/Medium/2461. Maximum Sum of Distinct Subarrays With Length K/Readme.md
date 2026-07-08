# LeetCode 2461 - Maximum Sum of Distinct Subarrays With Length K

**Question Link:**
[https://leetcode.com/problems/maximum-sum-of-distinct-subarrays-with-length-k/](https://leetcode.com/problems/maximum-sum-of-distinct-subarrays-with-length-k/)

---

# Problem Summary

You are given:

* An integer array `nums`
* An integer `k`

Find the **maximum sum** of any subarray that:

* Has **exactly length `k`**
* Contains **only distinct (unique) elements**

Return the maximum sum.

If no valid subarray exists, return **0**.

---

# Example

### Input

```text id="ls1syq"
nums = [1,5,4,2,9,9,9]

k = 3
```

Possible windows

```text id="vh3mxp"
[1,5,4]  Sum = 10  ✅

[5,4,2]  Sum = 11  ✅

[4,2,9]  Sum = 15  ✅

[2,9,9]  Duplicate ❌

[9,9,9]  Duplicate ❌
```

Output

```text id="6d5j85"
15
```

---

# Real Meaning of the Question

The question is asking:

```text id="7dms8x"
Find the maximum sum among all
subarrays of size K
having all unique elements.
```


---

# Key Idea

Maintain a window of **exactly size K**.

For every window:

* Check whether all elements are distinct.
* If yes, update the maximum sum.

---

# Why HashMap?

It is use for to check the Uniqueness.

HashMap stores

```text id="sudgs2"
Element

↓

Frequency
```

Example

Window

```text id="sh5x1k"
4 2 9
```

Map

```text id="evvvvh"
4 → 1

2 → 1

9 → 1
```

All elements are unique.

---

Another Example

Window

```text id="vjskdm"
2 9 9
```

Map

```text id="8d2qyi"
2 → 1

9 → 2
```

Duplicate exists.

---

# Distinct Check

This is the most important observation.

Suppose

Window

```text id="f78m0r"
1 5 4
```

Window Size

```text id="urgg4d"
3
```

Map

```text id="rqulvr"
1 → 1

5 → 1

4 → 1
```

Map Size

```text id="nh3lsk"
3
```

Since

```text id="x5tz80"
Window Size == Map Size
```

Means

```text id="k89j7t"
All elements are unique.
```

---

Example

Window

```text id="z9slku"
2 9 9
```

Window Size

```text id="pcnqz7"
3
```

Map

```text id="p4hm94"
2 → 1

9 → 2
```

Map Size

```text id="5r4vtc"
2
```

Since

```text id="dkbwfx"
Window Size > Map Size
```

Means

```text id="7wgoh4"
Duplicate Exists.
```

---

# Algorithm

```text id="mzm6s5"
1. Create HashMap.

2. Maintain current window sum.

3. Expand window using right pointer.

4. Add current element into HashMap.

5. If window size > K:
      Remove left element.
      Update sum.
      Update HashMap.
      Move left pointer.

6. If window size == K
      AND
      map size == K

      Update answer.

7. Return answer.
```

---

# Dry Run

Input

```text id="jlwm201"
nums = [1,5,4,2,9,9,9]

k = 3
```


### Initial

```text id="jlwm202"
left = 0

sum = 0

ans = 0

map = {}
```

## Step 1

Window

```text id="jlwm203"
[1]
```

Sum

```text id="jlwm204"
1
```

Map

```text id="jlwm205"
{1}
```

Window size

```text id="’wini206"
1
```

Not equal to K.


## Step 2

Window

```text id="’wini207"
[1,5]
```

Sum

```text id="’wini208"
6
```

Map

```text id="’wini209"
{1,5}
```

Window size

```text id="’wini210"
2
```

Still not K.


## Step 3

Window

```text id="’wini211"
[1,5,4]
```

Sum

```text id="’wini212"
10
```

Map

```text id="’wini213"
{1,5,4}
```

Window size

```text id="’wini214"
3
```

Map size

```text id="’wini215"
3
```

Valid

Answer

```text id="’wini216"
10
```


## Step 4

Add

```text id="’wini217"
2
```

Window becomes

```text id="’wini218"
[1,5,4,2]
```

Too large.

Remove

```text id="’wini219"
1
```

Window

```text id="’wini220"
[5,4,2]
```

Sum

```text id="’wini221"
11
```

Map size

```text id="’wini222"
3
```

Valid

Answer

```text id="’wini223"
11
```


## Step 5

Window

```text id="’wini224"
[4,2,9]
```

Sum

```text id="’wini225"
15
```

Map

```text id="’wini226"
{4,2,9}
```

Valid

Answer

```text id="’wini227"
15
```


## Step 6

Window

```text id="’wini228"
[2,9,9]
```

Map

```text id="’wini229"
{2,9}
```

Map size

```text id="’wini230"
2
```

Window size

```text id="’wini231"
3
```

Duplicate exists.

Answer

```text id="’wini232"
15
```


## Step 7

Window

```text id="’wini233"
[9,9,9]
```

Map

```text id="’wini234"
{9}
```

Duplicate.

Answer remains

```text id="’wini235"
15
```


## Dry Run Table

| Window  | Sum | Map     | Map Size | Valid | Answer |
| ------- | --: | ------- | -------: | :---: | -----: |
| [1]     |   1 | {1}     |        1 |   ❌   |      0 |
| [1,5]   |   6 | {1,5}   |        2 |   ❌   |      0 |
| [1,5,4] |  10 | {1,5,4} |        3 |   ✅   |     10 |
| [5,4,2] |  11 | {5,4,2} |        3 |   ✅   |     11 |
| [4,2,9] |  15 | {4,2,9} |        3 |   ✅   |     15 |
| [2,9,9] |  20 | {2,9}   |        2 |   ❌   |     15 |
| [9,9,9] |  27 | {9}     |        1 |   ❌   |     15 |

---

## Time Complexity

Each element enters and leaves the window only once.

```text id="’wini237"
O(N)
```


## Space Complexity

HashMap stores at most

```text id="’wini238"
K distinct elements
```

Overall

```text id="’wini239"
O(K)
```