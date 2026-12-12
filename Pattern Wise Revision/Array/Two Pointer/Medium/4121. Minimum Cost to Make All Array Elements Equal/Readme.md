# 📝 LeetCode 4121 – Minimum Cost to Make All Array Elements Equal

### LeetCode Link

[4121. Minimum Cost to Make All Array Elements Equal](https://leetcode.com/problems/minimum-cost-to-make-all-array-elements-equal/)

### GFG Link

No exact equivalent identified.

---

# Problem Statement

You are given an integer array `nums` of length `n`.

You can perform two types of operations any number of times.

**1. Prefix Operation**

- Choose an index `i` such that `0 < i < n-1`.
- Change all elements from index `0` to `i-1` into `nums[i]`.
- Cost = `i * nums[i]`.

**2. Suffix Operation**

- Choose an index `i` such that `0 < i < n-1`.
- Change all elements from index `i+1` to `n-1` into `nums[i]`.
- Cost = `(n-i-1) * nums[i]`.

Return the minimum total cost required to make all elements equal.

**Important:** The chosen index itself does not change during its operation.

---

# Core Concept ⭐

**Pattern: Greedy + Two Pointers + Continuous Groups**

The main idea is to divide the array into groups of consecutive equal elements.

For example:

```cpp
nums = [3, 4, 4, 5, 4, 4, 3];
```

We can divide it into groups:

```text
[3] [4, 4] [5] [4, 4] [3]
```

Now consider the group `[4, 4]`:

```text
[3] [4, 4] [5, 4, 4, 3]
     -------
     Selected Group
```

We can make the entire array equal to `4` using two operations:

1. **Prefix Operation:** Change all elements on the left into `4`.
2. **Suffix Operation:** Change all elements on the right into `4`.

### 1. Prefix Operation Cost

The selected group starts at index `i = 1`.

There is one element on the left.

```text
Before: [3, 4, 4, 5, 4, 4, 3]
After:  [4, 4, 4, 5, 4, 4, 3]
```

Cost:

```text
i * nums[i]

= 1 * 4

= 4
```

### 2. Suffix Operation Cost

The selected group ends at index `j = 2`.

There are four elements on the right.

```text
Before: [4, 4, 4, 5, 4, 4, 3]
After:  [4, 4, 4, 4, 4, 4, 4]
```

Cost:

```text
(n - j - 1) * nums[j]

= (7 - 2 - 1) * 4

= 4 * 4

= 16
```

### Total Cost

```text
Prefix Cost + Suffix Cost

= 4 + 16

= 20
```

Therefore, we calculate the combined cost of changing everything outside a selected group.

### Important Formula ⭐

Let:

- `i` = Starting index of the group.
- `j` = Ending index of the group.
- `nums[i]` = Value of the group.
- `n` = Size of the array.

Then:

```cpp
cost = (i + n - j - 1) * nums[i];
```

Here:

| Expression | Meaning |
|---|---|
| `i` | Number of elements on the left |
| `n - j - 1` | Number of elements on the right |
| `nums[i]` | Value we want to make the entire array |

---

# C++ Solution

This solution uses your approach with two `while` loops.

```cpp
class Solution {
public:
    long long minCost(vector<int>& nums) {

        int n = nums.size();

        long long ans = LLONG_MAX;

        int i = 0;

        while (i < n) {

            int j = i;

            // Find the ending index of the current group
            while (j + 1 < n && nums[j] == nums[j + 1]) {
                j++;
            }

            // Check whether the group contains an internal index
            if (i < n - 1 && j > 0) {

                long long cost = 1LL * (i + n - j - 1) * nums[i];

                ans = min(ans, cost);
            }

            // Move to the next group
            i = j + 1;
        }

        return ans;
    }
};
```

---

# Code Explanation

## 1. Calculate Array Size

```cpp
int n = nums.size();
```

Stores the total number of elements in the array.

## 2. Initialize Answer

```cpp
long long ans = LLONG_MAX;
```

We need the minimum cost.

Initially, we store the maximum possible value. Later, we update it whenever we find a smaller cost.

We use `long long` because multiplication can exceed the `int` range.

## 3. Initialize Starting Pointer

```cpp
int i = 0;
```

`i` represents the starting index of the current group.

For example:

```text
nums = [3, 4, 4, 5, 4, 4, 3]

       [3] [4, 4] [5] [4, 4] [3]
```

Initially, the first group starts at index `0`.

## 4. Find the Ending Index of the Group

```cpp
int j = i;

while (j + 1 < n && nums[j] == nums[j + 1]) {
    j++;
}
```

Here:

- `i` represents the starting index.
- `j` represents the ending index.

We keep increasing `j` while consecutive elements are equal.

**Example:**

```text
nums = [3, 4, 4, 5, 4, 4, 3]
```

Suppose:

```cpp
i = 1;
j = 1;
```

Now:

| `j` | `nums[j]` | `nums[j+1]` | Condition |
|---:|---:|---:|---|
| 1 | 4 | 4 | Equal → increase `j` |
| 2 | 4 | 5 | Not equal → stop |

Now:

```cpp
i = 1;
j = 2;
```

Our current group is:

```text
[4, 4]
```

## 5. Check Whether the Group Is Valid

```cpp
if (i < n - 1 && j > 0)
```

Remember, we can only choose an internal index.

The condition ensures that the group contains at least one valid internal index.

For example:

```text
[3] [4, 4] [5] [4, 4] [3]
```

- `[3]` at the beginning → Invalid.
- `[4, 4]` → Valid.
- `[5]` → Valid.
- `[4, 4]` → Valid.
- `[3]` at the end → Invalid.

We skip the first and last groups because they contain no valid internal index.

## 6. Calculate the Cost

```cpp
long long cost = 1LL * (i + n - j - 1) * nums[i];
```

This is the most important line.

Remember:

```text
Total Cost = Prefix Cost + Suffix Cost
```

Prefix cost:

```cpp
i * nums[i]
```

Suffix cost:

```cpp
(n - j - 1) * nums[i]
```

Combining both:

```cpp
cost = (i + n - j - 1) * nums[i];
```

We use `1LL` to perform multiplication using `long long`.

**Note:** We don't actually perform prefix and suffix operations in the code. We directly calculate their combined cost because modifying the array is unnecessary.

## 7. Update Minimum Cost

```cpp
ans = min(ans, cost);
```

Every valid group gives us one possible cost.

We store the minimum cost.

## 8. Move to the Next Group

```cpp
i = j + 1;
```

The current group has ended.

So, the next group starts from the next index.

---

# Detailed Dry Run

**Input:**

```cpp
nums = [3, 4, 4, 5, 4, 4, 3];
```

Initially:

```cpp
n = 7;
ans = LLONG_MAX;
i = 0;
```

### Step 1: First Group `[3]`

```text
[3] [4, 4] [5] [4, 4] [3]
```

Current values:

```cpp
i = 0;
j = 0;
```

The group ends because the next element is different.

Check:

```cpp
if (i < n - 1 && j > 0)
```

```text
0 < 6 && 0 > 0

True && False

False
```

So, we skip this group.

Move to the next group:

```cpp
i = j + 1;

i = 1;
```

### Step 2: Second Group `[4, 4]`

```text
[3] [4, 4] [5] [4, 4] [3]
     -------
```

Initially:

```cpp
i = 1;
j = 1;
```

Check:

```cpp
nums[1] == nums[2]
```

`4 == 4`, so increase `j`.

Now:

```cpp
j = 2;
```

Next:

```cpp
nums[2] == nums[3]
```

`4 != 5`, so stop.

Current group:

```cpp
i = 1;
j = 2;
```

Calculate cost:

```cpp
cost = 1LL * (i + n - j - 1) * nums[i];
```

Substitute:

```text
cost = (1 + 7 - 2 - 1) * 4

     = 5 * 4

     = 20
```

Update:

```cpp
ans = min(LLONG_MAX, 20);

ans = 20;
```

Move to next group:

```cpp
i = j + 1;

i = 3;
```

### Step 3: Third Group `[5]`

```text
[3] [4, 4] [5] [4, 4] [3]
              ---
```

Current values:

```cpp
i = 3;
j = 3;
```

The next element is different, so the group ends.

Calculate cost:

```text
cost = (3 + 7 - 3 - 1) * 5

     = 6 * 5

     = 30
```

Update:

```cpp
ans = min(20, 30);

ans = 20;
```

Move to next group:

```cpp
i = 4;
```

### Step 4: Fourth Group `[4, 4]`

```text
[3] [4, 4] [5] [4, 4] [3]
                    -------
```

Current values:

```cpp
i = 4;
j = 4;
```

Since:

```cpp
nums[4] == nums[5]
```

Increase `j`.

Now:

```cpp
j = 5;
```

The next element is different, so stop.

Calculate cost:

```text
cost = (4 + 7 - 5 - 1) * 4

     = 5 * 4

     = 20
```

Update:

```cpp
ans = min(20, 20);

ans = 20;
```

Move to next group:

```cpp
i = 6;
```

### Step 5: Last Group `[3]`

```text
[3] [4, 4] [5] [4, 4] [3]
                          ---
```

Current values:

```cpp
i = 6;
j = 6;
```

The last group is processed, but the condition:

```cpp
if (i < n - 1 && j > 0)
```

becomes:

```text
6 < 6 && 6 > 0

False && True

False
```

So, we skip this group.

The loop ends.

### Final Dry Run Table

| Group | `i` | `j` | Value | Cost | Minimum Cost |
|---|---:|---:|---:|---:|---:|
| `[3]` | 0 | 0 | 3 | Invalid | — |
| `[4,4]` | 1 | 2 | 4 | 20 | 20 |
| `[5]` | 3 | 3 | 5 | 30 | 20 |
| `[4,4]` | 4 | 5 | 4 | 20 | 20 |
| `[3]` | 6 | 6 | 3 | Invalid | 20 |

**Final Output:**

```cpp
20
```

---

# Time and Space Complexity

Let `n` be the size of the array.

### Time Complexity: O(n)

- Outer `while` loop traverses all groups.
- Inner `while` loop finds the ending index of each group.
- Every element is visited only once across these loops.

Therefore:

**O(n)**

### Space Complexity: O(1)

We use only a few variables:

- `n`
- `ans`
- `i`
- `j`
- `cost`

No extra array or data structure is required.

Therefore:

**O(1)**

---

# Quick Revision Notes

### Main Idea

1. Divide the array into continuous groups of equal elements.
2. Find the starting index `i` and ending index `j` of each group.
3. Skip groups that don't contain an internal index.
4. Calculate the combined Prefix + Suffix cost.
5. Update the minimum answer.

---

# Pattern

**Two Pointers + Greedy + Grouping (Consecutive Elements)**