# 📘 LeetCode 1749: Maximum Absolute Sum of Any Subarray

## 🔗 Question Link

**Link:** [LeetCode 1749 - Maximum Absolute Sum of Any Subarray](https://leetcode.com/problems/maximum-absolute-sum-of-any-subarray/?utm_source=chatgpt.com)

---

# 📝 Problem Summary

Given an integer array `nums`, find the **maximum absolute sum** of any **contiguous subarray**.

Remember,

```text
Absolute Value

|5| = 5

|-5| = 5
```

Return

```text
Maximum |Subarray Sum|
```

---

# Example 1

```text
nums = [1,-3,2,3,-4]
```

Possible subarrays

| Subarray | Sum | Absolute Sum |
| -------- | --: | -----------: |
| [1]      |   1 |            1 |
| [-3]     |  -3 |            3 |
| [2,3]    |   5 |            5 |
| [-4]     |  -4 |            4 |

Answer

```text
5
```

---

#  Example 2

```text
nums = [2,-5,1,-4,3,-2]
```

Maximum Positive Sum

```text
3
```

Maximum Negative Sum

```text
-8
```

Absolute

```text
|3| = 3

|-8| = 8
```

Answer

```text
8
```

---

# 🧠 Key Observation

Absolute value ignores the sign.

So the answer can come from:

* ✅ Largest Positive Sum
* ✅ Largest Negative Sum

Therefore,

```text
Answer

=

max(

Maximum Subarray Sum,

Absolute(Minimum Subarray Sum)

)
```

---

# 💡 Intuition

Normal Kadane finds

```text
Maximum Subarray Sum
```

But this problem also needs

```text
Minimum (Most Negative) Subarray Sum
```

So we run

* Kadane for Maximum Sum
* Reverse Kadane for Minimum Sum

---

# 📌 Algorithm

### Step 1

Use Kadane

Find

```text
Maximum Subarray Sum
```

### Step 2

Use Reverse Kadane

Find

```text
Minimum Subarray Sum
```

### Step 3

Return

```cpp
max(maxSum, abs(minSum));
```

---

# Dry Run

```text
nums = [2, -5, 1, -4, 3, -2]
```

## Initial Values

```cpp
maxSum = nums[0] = 2
currMax = 0

minSum = nums[0] = 2
currMin = 0
```

| Variable | Value |
| -------- | ----: |
| currMax  |     0 |
| maxSum   |     2 |
| currMin  |     0 |
| minSum   |     2 |


## i = 0

```text
nums[0] = 2
```

### Maximum Kadane

```cpp
currMax = max(2, 0+2)
         = 2

maxSum = max(2,2)
       = 2
```

### Minimum Kadane

```cpp
currMin = min(2,0+2)
         = 2

minSum = min(2,2)
       = 2
```

| currMax | maxSum | currMin | minSum |
| ------: | -----: | ------: | -----: |
|       2 |      2 |       2 |      2 |



## i = 1

```text
nums[1] = -5
```

### Maximum Kadane

```cpp
currMax = max(-5,2-5)

         = max(-5,-3)

         = -3
```

```cpp
maxSum = max(2,-3)

       = 2
```


### Minimum Kadane

```cpp
currMin = min(-5,2-5)

         = min(-5,-3)

         = -5
```

```cpp
minSum = min(2,-5)

       = -5
```

| currMax | maxSum | currMin | minSum |
| ------: | -----: | ------: | -----: |
|      -3 |      2 |      -5 |     -5 |


## i = 2

```text
nums[2] = 1
```

### Maximum Kadane

```cpp
currMax = max(1,-3+1)

         = max(1,-2)

         = 1
```

```cpp
maxSum = max(2,1)

       = 2
```


### Minimum Kadane

```cpp
currMin = min(1,-5+1)

         = min(1,-4)

         = -4
```

```cpp
minSum = min(-5,-4)

       = -5
```

| currMax | maxSum | currMin | minSum |
| ------: | -----: | ------: | -----: |
|       1 |      2 |      -4 |     -5 |


## i = 3

```text
nums[3] = -4
```

### Maximum Kadane

```cpp
currMax = max(-4,1-4)

         = max(-4,-3)

         = -3
```

```cpp
maxSum = max(2,-3)

       = 2
```

### Minimum Kadane

```cpp
currMin = min(-4,-4-4)

         = min(-4,-8)

         = -8
```

```cpp
minSum = min(-5,-8)

       = -8
```

| currMax | maxSum | currMin | minSum |
| ------: | -----: | ------: | -----: |
|      -3 |      2 |      -8 |     -8 |


## i = 4

```text
nums[4] = 3
```

### Maximum Kadane

```cpp
currMax = max(3,-3+3)

         = max(3,0)

         = 3
```

```cpp
maxSum = max(2,3)

       = 3
```

### Minimum Kadane

```cpp
currMin = min(3,-8+3)

         = min(3,-5)

         = -5
```

```cpp
minSum = min(-8,-5)

       = -8
```

| currMax | maxSum | currMin | minSum |
| ------: | -----: | ------: | -----: |
|       3 |      3 |      -5 |     -8 |

## i = 5

```text
nums[5] = -2
```

### Maximum Kadane

```cpp
currMax = max(-2,3-2)

         = max(-2,1)

         = 1
```

```cpp
maxSum = max(3,1)

       = 3
```

### Minimum Kadane

```cpp
currMin = min(-2,-5-2)

         = min(-2,-7)

         = -7
```

```cpp
minSum = min(-8,-7)

       = -8
```

| currMax | maxSum | currMin | minSum |
| ------: | -----: | ------: | -----: |
|       1 |      3 |      -7 |     -8 |


## Final Values

```text
Maximum Subarray Sum = 3

Minimum Subarray Sum = -8
```

Now

```cpp
return max(maxSum, abs(minSum));
```

```cpp
max(3, abs(-8))

=

max(3,8)

=

8
```

## Final Answer

```text
8
```

## 📊 Complete Iteration Table

| i     | nums[i] | currMax | maxSum | currMin | minSum |
| ----- | ------: | ------: | -----: | ------: | -----: |
| Start |       — |       0 |      2 |       0 |      2 |
| 0     |       2 |       2 |      2 |       2 |      2 |
| 1     |      -5 |      -3 |      2 |      -5 |     -5 |
| 2     |       1 |       1 |      2 |      -4 |     -5 |
| 3     |      -4 |      -3 |      2 |      -8 |     -8 |
| 4     |       3 |       3 |      3 |      -5 |     -8 |
| 5     |      -2 |       1 |      3 |      -7 |     -8 |

---

# 🎯 Why Two Kadane Algorithms?

Normal Kadane gives

```text
Maximum Positive Sum
```

But answer may come from

```text
Large Negative Sum
```

Example

```text
Subarray Sum = -20

|-20| = 20
```

So we also need

```text
Minimum Subarray Sum
```

---

##  Maximum Kadane

Formula

```cpp
currMax = max(nums[i], currMax + nums[i]);
```

Meaning

```text
Either

Start new subarray

OR

Extend previous subarray
```


##  Minimum Kadane

Formula

```cpp
currMin = min(nums[i], currMin + nums[i]);
```

Meaning

```text
Either

Start new negative subarray

OR

Extend previous negative subarray
```

---

##  Time Complexity

One traversal.

```text
O(N)
```

##  Space Complexity

```text
O(1)
```
