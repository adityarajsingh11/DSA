# 📝 LeetCode 1984 – Minimum Difference Between Highest and Lowest of K Scores

**Problem Link:**
[LeetCode 1984 – Minimum Difference Between Highest and Lowest of K Scores](https://leetcode.com/problems/minimum-difference-between-highest-and-lowest-of-k-scores/?utm_source=chatgpt.com)

---

# 📌 Problem Summary

You are given an integer array `nums` representing students' scores and an integer `k`.

Choose **exactly `k` students** such that the difference between the **highest** and **lowest** score is **minimum**.

Return the minimum possible difference.

---

# Example 1

### Input

```text
nums = [9,4,1,7]
k = 2
```

### Output

```text
2
```

### Explanation

Sort the array

```text
1 4 7 9
```

Possible groups of size **2**

| Group | Difference |
| ----- | ---------: |
| 1 4   |          3 |
| 4 7   |          3 |
| 7 9   |          2 |

Minimum Difference

```text
2
```


---

# 💡 Key Observation

After sorting,

the smallest difference will always come from **k consecutive elements**.

Example

```text
1 2 4 6 8
```

For

```text
k = 3
```

Possible groups

```text
1 2 4

2 4 6

4 6 8
```

These are simply **windows of size k**.

---

# 🤔 Why Sorting?

Without sorting

```text
9 4 1 7
```

Highest and lowest are scattered.

After sorting

```text
1 4 7 9
```

Now,

* First element = Lowest
* Last element = Highest

Difference becomes

```cpp
Highest - Lowest

        ↓

nums[i+k-1] - nums[i]
```

Very easy to calculate.

---

# 🧠 Intuition

Instead of checking every combination,

sort the array first.

Now every valid group of `k` students is represented by **k consecutive elements**.

Simply slide a window of size `k` and calculate

```text
Last Element - First Element
```

Keep the minimum difference.

---

# Algorithm

```text
Sort the array

↓

Initialize answer = INT_MAX

↓

Take a window of size k

↓

Difference =

Last Element - First Element

↓

Update minimum answer

↓

Slide window by one position

↓

Repeat until end

↓

Return answer
```

---

# Dry Run

### Input

```text
nums = [9,4,1,7]
k = 2
```

### Step 1

Sort

```text
1 4 7 9
```

### Step 2

Check every window

| Window | Difference | Minimum |
| ------ | ---------: | ------: |
| 1 4    |          3 |       3 |
| 4 7    |          3 |       3 |
| 7 9    |          2 |       2 |

Return

```text
2
```

---

# Visualization

```text
Sorted Array

1 4 7 9
```

Window 1

```text
[1 4]

Difference = 4-1 = 3
```

↓

Slide

```text
1 [4 7]

Difference = 7-4 = 3
```

↓

Slide

```text
1 4 [7 9]

Difference = 9-7 = 2
```

Minimum

```text
2
```

---

# Complexity

Sorting

```text
O(N log N)
```

Sliding Window

```text
O(N)
```

Overall

```text
Time  : O(N log N)

Space : O(1)
```
