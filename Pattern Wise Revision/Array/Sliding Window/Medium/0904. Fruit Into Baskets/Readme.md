# LeetCode 904 - Fruit Into Baskets

**Question Link:**
[https://leetcode.com/problems/fruit-into-baskets/](https://leetcode.com/problems/fruit-into-baskets/)

---

# Problem Summary

You are given an array `fruits`.

Each element represents the **type of fruit** on that tree.

You have **2 baskets**.

* Each basket can store **only one type of fruit**.
* You can start from **any tree**.
* You must move **only to the right**.
* You must pick **exactly one fruit from every tree**.
* As soon as you encounter a **3rd fruit type**, you must stop.

Return the **maximum number of fruits** you can collect.

---

# Real Meaning of the Question

The story is about baskets, but the actual problem is:

> **Find the longest contiguous subarray containing at most 2 distinct numbers.**

Example

```text id="8hvpf8"
fruits = [1,2,3,2,2]
```

Longest valid subarray

```text id="jlwm90"
2 3 2 2
```

Length

```text id="jlwm91"
4
```

---


# Key Idea

Maintain a sliding window.

Window should always contain

```text id="jlwm93"
At Most 2 Distinct Fruits
```

If it contains

```text id="jlwm94"
3 Distinct Fruits
```

Shrink the window from the left until only **2 fruit types** remain.

---

# Algorithm

```text id="jlwm95"
1. Create a HashMap.

2. left = 0

3. Move right pointer.

4. Add current fruit into HashMap.

5. If HashMap size becomes greater than 2:
      Remove fruits from left.
      Decrease frequency.
      Remove fruit from map if frequency becomes 0.
      Move left forward.

6. Update maximum window size.

7. Return answer.
```

---

# Dry Run

## Input

```text id="jlwm96"
fruits = [1,2,3,2,2]
```



## Initial

```text id="jlwm97"
left = 0

right = 0

ans = 0

map = {}
```


## Step 1

Move

```text id="jlwm98"
right = 0
```

Fruit

```text id="jlwm99"
1
```

Map

```text id="jlwm100"
{1 : 1}
```

Distinct Fruits

```text id="jlwm101"
1
```

Window

```text id="jlwm102"
[1]
```

Length

```text id="jlwm103"
1
```

Answer

```text id="jlwm104"
1
```



## Step 2

Move

```text id="jlwm105"
right = 1
```

Fruit

```text id="jlwm106"
2
```

Map

```text id="jlwm107"
{1:1, 2:1}
```

Distinct

```text id="jlwm108"
2
```

Window

```text id="jlwm109"
[1,2]
```

Length

```text id="jlwm110"
2
```

Answer

```text id="jlwm111"
2
```

## Step 3

Move

```text id="jlwm112"
right = 2
```

Fruit

```text id="jlwm113"
3
```

Map

```text id="jlwm114"
{1:1,2:1,3:1}
```

Distinct

```text id="jlwm115"
3 ❌
```

Invalid.

Now shrink.


Remove

```text id="’wini116"
fruits[left]

↓

1
```

Map

```text id="’wini117"
{2:1,3:1}
```

Move

```text id="’wini118"
left = 1
```

Window

```text id="’wini119"
[2,3]
```

Length

```text id="’wini120"
2
```

Answer

```text id="’wini121"
2
```

## Step 4

Move

```text id="’wini122"
right = 3
```

Fruit

```text id="’wini123"
2
```

Map

```text id="’wini124"
{2:2,3:1}
```

Window

```text id="’wini125"
[2,3,2]
```

Length

```text id="’wini126"
3
```

Answer

```text id="’wini127"
3
```

## Step 5

Move

```text id="’wini128"
right = 4
```

Fruit

```text id="’wini129"
2
```

Map

```text id="’wini130"
{2:3,3:1}
```

Window

```text id="’wini131"
[2,3,2,2]
```

Length

```text id="’wini132"
4
```

Answer

```text id="’wini133"
4
```



## Final Answer

```text id="’wini134"
4
```

## Dry Run Table

| Left | Right | Window    | Map     | Distinct | Answer |
| ---: | ----: | --------- | ------- | -------: | -----: |
|    0 |     0 | [1]       | {1}     |        1 |      1 |
|    0 |     1 | [1,2]     | {1,2}   |        2 |      2 |
|    0 |     2 | [1,2,3]   | {1,2,3} |      3 ❌ |      2 |
|    1 |     2 | [2,3]     | {2,3}   |        2 |      2 |
|    1 |     3 | [2,3,2]   | {2,3}   |        2 |      3 |
|    1 |     4 | [2,3,2,2] | {2,3}   |        2 |      4 |

---


## Time Complexity

Each element

* Enters the window once.
* Leaves the window at most once.

Therefore,

```text id="’wini143"
O(N)
```


## Space Complexity

HashMap stores at most

```text id="’wini144"
2 fruit types
```

(temporarily it may hold 3 before shrinking.)

Overall

```text id="’wini145"
O(1)
```

(General case: **O(K)** where `K` is the allowed number of distinct elements.)
