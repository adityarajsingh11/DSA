# 📝 LeetCode 414 – Third Maximum Number

**Problem Link:**
[LeetCode 414 – Third Maximum Number](https://leetcode.com/problems/third-maximum-number/?utm_source=chatgpt.com)

---

# 📌 Problem Summary

You are given an integer array `nums`.

Return the **third distinct maximum** number.

If the third distinct maximum **does not exist**, return the **maximum** number.

---

# Example 1

Input

```text
nums = [3,2,1]
```

Distinct Numbers

```text
3 2 1
```

Third Maximum

```text
1
```

Output

```text
1
```

---

# Example 2

Input

```text
nums = [1,2]
```

Distinct Numbers

```text
2 1
```

Only 2 distinct numbers.

Return maximum.

Output

```text
2
```

---

# Example 3

Input

```text
nums = [2,2,3,1]
```

Distinct Numbers

```text
3 2 1
```

Third Maximum

```text
1
```

Output

```text
1
```

---

# 💡 Main Observation

Question asks for the **third distinct maximum**, **not** the third element.

Example

```text
5 5 4 4 3
```

Distinct numbers are

```text
5 4 3
```

Third Maximum

```text
3
```

Not

```text
4
```

So duplicates must be skipped.

---

# Brute Force Idea

Sort the array in descending order.

Traverse the array.

Count only **distinct** numbers.

When count becomes **3**, return that element.

If traversal finishes before reaching 3 distinct numbers,

return the first element (maximum).

---

# Why Descending Sort?

Suppose

```text
nums = [2,2,3,1]
```

Descending

```text
3 2 2 1
```

Now

```text
1st Maximum → 3

2nd Maximum → 2

3rd Maximum → 1
```

Easy to count.

---

# Algorithm

```text
Sort array in descending order

↓

count = 1

↓

Traverse array

↓

If current element != previous element

↓

New distinct number

↓

count++

↓

If count==3

Return current element

↓

Loop ends

↓

Return nums[0]
```

---

# Dry Run

Input

```text
nums = [2,2,3,1]
```

Sort

```text
3 2 2 1
```

Initial

```text
count = 1
```

| i | nums[i] | Previous | Distinct? | Count |
| - | ------- | -------- | --------- | ----: |
| 1 | 2       | 3        | Yes       |     2 |
| 2 | 2       | 2        | No        |     2 |
| 3 | 1       | 2        | Yes       |     3 |

Count becomes

```text
3
```

Return

```text
1
```

---

# Dry Run 2

Input

```text
nums = [1,2]
```

Sort

```text
2 1
```

Initial

```text
count = 1
```

| i | nums[i] | Distinct | Count |
| - | ------- | -------- | ----: |
| 1 | 1       | Yes      |     2 |

Loop ends.

Count never became 3.

Return

```cpp
nums[0]
```

Answer

```text
2
```

---

# Why `return nums[0]`?

Suppose

```text
nums = [1,2]
```

Sort

```text
2 1
```

Distinct count

```text
2
```

Only two distinct numbers exist.

Question says

```text
Return Maximum
```

Maximum is

```text
2
```

which is

```cpp
nums[0]
```

---

# Complexity

Sorting

```text
O(N log N)
```

Traversal

```text
O(N)
```

Overall

```text
O(N log N)
```

Space

```text
O(1)
```

(ignoring the sorting algorithm's internal space)


---

# Better (Optimal) Approach

## 🎯 Intuition

We don't need to sort the array.

We only need the **top 3 distinct maximum numbers**.

Maintain three variables:

```text id="c5n5ye"
first

second

third
```

Update them while traversing the array.

---

## Algorithm

```text id="jjv9e7"
Initialize

first = second = third = LLONG_MIN

↓

Traverse each number

↓

If duplicate

Skip

↓

If num > first

Shift

third = second

second = first

first = num

↓

Else if num > second

Shift

third = second

second = num

↓

Else if num > third

third = num

↓

After traversal

If third doesn't exist

Return first

Else

Return third
```

---

## Why `LLONG_MIN`?

```text id="hsk6me"
Array may contain INT_MIN.

LLONG_MIN acts as a safe sentinel value.
```


## Complexity

```text id="m2a19w"
Time  : O(N)

Space : O(1)
```
