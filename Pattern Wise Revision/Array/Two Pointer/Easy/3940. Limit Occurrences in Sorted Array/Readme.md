# LeetCode 3940 - Limit Occurrences in Sorted Array

**Question Link:**
[https://leetcode.com/problems/limit-occurrences-in-sorted-array/](https://leetcode.com/problems/limit-occurrences-in-sorted-array/)

---

# Problem Summary

You are given:

* A **sorted array** `nums`
* An integer `k`

Return the array such that **each element appears at most `k` times**.

The relative order of elements should remain the same.

---

# Example 1

### Input

```text id="m0hcs4"
nums = [1,1,1,2,2,3]

k = 2
```

Output

```text id="2gpjlwm"
[1,1,2,2,3]
```

Explanation

```text id="jlwm401"
1 appears 3 times.

Keep only 2 occurrences.
```

---

# Example 2

### Input

```text id="jlwm402"
nums = [1,1,2,2,2,3]

k = 1
```

Output

```text id="’wini403"
[1,2,3]
```

---

# Key Observation

Since the array is **already sorted**,

same numbers always appear together.

Example

```text id="’wini405"
1 1 1 2 2 3
```

So we only need to count consecutive occurrences.

---

# Idea

Use two pointers.

```text id="’wini406"
Read Pointer (r)

    ↓

Reads every element.
```

```text id="’wini407"
Write Pointer (l)

↓

Writes only valid elements.
```

---

# Variables

```cpp id="jlwm408"
l = 1
```

Write pointer.


```cpp id="’wini409"
r = 1
```

r and l starts from 1 becoz phele element same ho hoga 
isliye count = 1 

Read pointer.


```cpp id="’wini410"
count = 1
```

Stores occurrence count of current number.

---

# Algorithm

```text id="’wini411"
1. Keep first element.

2. Traverse array using read pointer.

3. If current element == previous element
      count++

4. Else
      count = 1

5. If count <= k
      Copy element using write pointer.

6. Resize array.

7. Return answer.
```

---

# Dry Run

Input

```text id="’wini412"
nums = [1,1,1,2,2,3]

k = 2
```

Initially

```text id="’wini413"
l = 1

count = 1
```

Array

```text id="’wini414"
1 1 1 2 2 3
```

## Step 1

```text id="’wini415"
r = 1
```

Current

```text id="’wini416"
1
```

Previous

```text id="’wini417"
1
```

Count

```text id="’wini418"
2
```

Since

```text id="’wini419"
count <= k
```

Write

```text id="’wini420"
nums[1] = 1
```

Move

```text id="’wini421"
l = 2
```

## Step 2

```text id="’wini422"
r = 2
```

Current

```text id="’wini423"
1
```

Count

```text id="’wini424"
3
```

Since

```text id="’wini425"
count > k
```

Do not write.


## Step 3

```text id="’wini426"
r = 3
```

Current

```text id="’wini427"
2
```

Different element.

Reset

```text id="’wini428"
count = 1
```

Write

```text id="’wini429"
nums[2] = 2
```

Move

```text id="’wini430"
l = 3
```


## Step 4

```text id="’wini431"
r = 4
```

Current

```text id="’wini432"
2
```

Count

```text id="’wini433"
2
```

Write

```text id="’wini434"
nums[3] = 2
```

Move

```text id="’wini435"
l = 4
```

## Step 5

```text id="’wini436"
r = 5
```

Current

```text id="’wini437"
3
```

New element.

Reset

```text id="’wini438"
count = 1
```

Write

```text id="’wini439"
nums[4] = 3
```

Move

```text id="’wini440"
l = 5
```


Resize

```cpp id="d2jixg"
nums.resize(5);
```

Final Array

```text id="’wini441"
[1,1,2,2,3]
```


# Why Two Pointers?

* **Read Pointer (`r`)** checks every element.
* **Write Pointer (`l`)** writes only the elements that satisfy the condition (`count <= k`).

This lets us modify the array **in-place** without using extra space.

---

## Time Complexity

Every element is visited exactly once.

```text id="’wini443"
O(N)
```



## Space Complexity

Only a few variables are used.

```text id="’wini444"
O(1)
```
