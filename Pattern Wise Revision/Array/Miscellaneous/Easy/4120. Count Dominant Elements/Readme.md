# 📝 LeetCode 4120 – Count Dominant Elements

### LeetCode Link
[4120. Count Dominant Elements](https://leetcode.com/problems/count-dominant-elements/)

### GFG Link
There is no exact GFG equivalent of this problem.


---

# Problem Statement

You are given an integer array `nums`.

An element is called **Dominant** if it is greater than or equal to the average of its immediate neighbors.

The immediate neighbors of `nums[i]` are:
- `nums[i-1]` (left neighbor)
- `nums[i+1]` (right neighbor)

Special conditions:
- First element has only one neighbor.
- Last element has only one neighbor.
- A single element with no neighbors is always considered dominant.

Return the total number of dominant elements in the array. [LeetCode](https://leetcode.com/problems/count-dominant-elements/?utm_source=chatgpt.com)

---

# Understanding the Question with Examples

### Example 1

**Input:**
```cpp
nums = [1, 10, 2];
```

We need to check every element.

**First Element: 1**

It has only one neighbor: `10`.

```text
1 >= 10

False ❌
```

Not Dominant.

**Middle Element: 10**

Its neighbors are `1` and `2`.

Average:

```text
(1 + 2) / 2 = 1.5

10 >= 1.5

True ✅
```

Dominant.

**Last Element: 2**

It has only one neighbor: `10`.

```text
2 >= 10

False ❌
```

Not Dominant.

Therefore:

```cpp
Output = 1;
```

### Example 2

**Input:**
```cpp
nums = [6, 4, 2];
```

| Element | Condition | Result |
|---|---|---|
| 6 | 6 >= 4 | Dominant ✅ |
| 4 | 4 >= (6+2)/2 = 4 | Dominant ✅ |
| 2 | 2 >= 4 | Not Dominant ❌ |

Therefore:

```cpp
Output = 2;
```

### Example 3

**Input:**
```cpp
nums = [7];
```

Only one element exists.

According to the question, an element without neighbors is always dominant.

Therefore:

```cpp
Output = 1;
```

---

# Core Concept ⭐

**Array Traversal + Boundary Conditions + Mathematical Comparison**

We need to check every element independently.

There are three possible cases:

1. First element.
2. Middle elements.
3. Last element.

### 1. First Element

The first element has only one neighbor.

Condition:

```cpp
nums[0] >= nums[1]
```

Example:

```text
[8, 5, 3]

8 >= 5

True
```

So, the first element is dominant.

### 2. Middle Elements

Middle elements have two neighbors.

Original condition:

```cpp
nums[i] >= (nums[i-1] + nums[i+1]) / 2
```

**Problem with division:**

In C++, integer division removes the decimal part.

For example:

```cpp
5 / 2 = 2
```

To avoid this, we multiply both sides by 2.

Mathematical transformation:

\[
nums[i] \geq \frac{nums[i-1]+nums[i+1]}{2}
\]

Multiplying both sides by 2:

\[
2 \times nums[i] \geq nums[i-1]+nums[i+1]
\]

C++:

```cpp
(long long)nums[i] * 2 >= nums[i-1] + nums[i+1]
```

Both conditions are mathematically equivalent.

### 3. Last Element

The last element has only one neighbor.

Condition:

```cpp
nums[n-1] >= nums[n-2]
```

### 4. Single Element

If the array contains only one element, it is automatically dominant.

```cpp
if (n == 1) {
    return 1;
}
```

---

# C++ Solution

Your approach using simple array traversal:

```cpp
class Solution {
public:
    int countDominantElements(vector<int>& nums) {
        int n = nums.size();

        if (n == 1) {
            return 1;
        }

        int count = 0;

        // Check first element
        if (nums[0] >= nums[1]) {
            count++;
        }

        // Check middle elements
        for (int i = 1; i < n - 1; i++) {

            if ((long long)nums[i] * 2 >= nums[i - 1] + nums[i + 1]) {
                count++;
            }
        }

        // Check last element
        if (nums[n - 1] >= nums[n - 2]) {
            count++;
        }

        return count;
    }
};
```

---

# Code Explanation

### 1. Calculate Array Size

```cpp
int n = nums.size();
```

Stores the total number of elements.

### 2. Handle Single Element

```cpp
if (n == 1) {
    return 1;
}
```

If only one element exists, it is always dominant.

We return `1` directly.

**Why is this necessary?**

Without this condition, accessing `nums[1]` or `nums[n-2]` would cause an out-of-bounds error.

### 3. Initialize Count

```cpp
int count = 0;
```

Stores the total number of dominant elements.

Whenever an element satisfies the condition, we increment `count`.

### 4. Check First Element

```cpp
if (nums[0] >= nums[1]) {
    count++;
}
```

The first element has only one neighbor, so we compare it directly with the second element.

### 5. Check Middle Elements

```cpp
for (int i = 1; i < n - 1; i++)
```

We start from index `1` because index `0` is already checked.

We stop at `n-2` because the last element is checked separately.

Condition:

```cpp
if ((long long)nums[i] * 2 >= nums[i - 1] + nums[i + 1]) {
    count++;
}
```

Here:

- `nums[i]` → Current element.
- `nums[i-1]` → Left neighbor.
- `nums[i+1]` → Right neighbor.
- Multiplication by `2` avoids division.

**Why use `long long`?**

It ensures multiplication is performed using the `long long` type and helps avoid integer overflow for larger values.

### 6. Check Last Element

```cpp
if (nums[n - 1] >= nums[n - 2]) {
    count++;
}
```

The last element has only one neighbor, so we compare it directly with the previous element.

### 7. Return Answer

```cpp
return count;
```

Returns the total number of dominant elements.

---

# Detailed Dry Run

**Input:**

```cpp
nums = [6, 4, 2];
```

Initially:

```text
n = 3
count = 0
```

### Step 1: Single Element Check

```cpp
if (n == 1)
```

Here:

```text
3 == 1 → False
```

Continue execution.

### Step 2: Check First Element

```cpp
if (nums[0] >= nums[1])
```

Substitute values:

```text
6 >= 4

True
```

Therefore:

```text
count = 1
```

### Step 3: Check Middle Elements

Loop:

```cpp
for (int i = 1; i < n - 1; i++)
```

Here:

```text
i = 1
1 < 2 → True
```

Only one iteration will execute.

**Iteration 1: i = 1**

Values:

```text
nums[i]   = 4
nums[i-1] = 6
nums[i+1] = 2
```

Condition:

```cpp
2 * nums[i] >= nums[i-1] + nums[i+1]
```

Substitute:

```text
2 * 4 >= 6 + 2

8 >= 8

True
```

Therefore:

```text
count = 2
```

### Step 4: Check Last Element

```cpp
if (nums[n-1] >= nums[n-2])
```

Substitute:

```text
2 >= 4

False
```

Count remains `2`.

### Final Dry Run Table

| Step | Element | Condition | Result | Count |
|---|---:|---|---|---:|
| First | 6 | 6 >= 4 | Dominant ✅ | 1 |
| Middle | 4 | 8 >= 8 | Dominant ✅ | 2 |
| Last | 2 | 2 >= 4 | Not Dominant ❌ | 2 |

**Final Output:**

```cpp
2
```

---

# Why Do We Need Three Conditions?

Because the number of neighbors changes according to the element's position.

| Element | Neighbors | Condition |
|---|---|---|
| First | Right only | `nums[0] >= nums[1]` |
| Middle | Left + Right | `2 * nums[i] >= nums[i-1] + nums[i+1]` |
| Last | Left only | `nums[n-1] >= nums[n-2]` |
| Single element | No neighbors | Always dominant |

**Important:** For an array of size `2`, the middle loop doesn't execute. Both elements are checked independently as boundary elements.

---

# Time and Space Complexity

### Time Complexity: O(n)

| Operation | Complexity |
|---|---|
| Single element check | O(1) |
| First element check | O(1) |
| Middle elements traversal | O(n) |
| Last element check | O(1) |

Overall:

**O(n)**

### Space Complexity: O(1)

We use only two extra variables:

- `n`
- `count`

No additional array or data structure is required.
