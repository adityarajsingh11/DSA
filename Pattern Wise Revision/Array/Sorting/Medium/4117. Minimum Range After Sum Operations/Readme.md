# 📝 LeetCode 4117 – Minimum Range After Sum Operations

### LeetCode Link

[4117. Minimum Range After Sum Operations](https://leetcode.com/problems/minimum-range-after-sum-operations/)

### GFG Link

No exact equivalent identified.

---

# Problem Statement

You are given three integers:

```cpp
int a, b, c;
```

You can perform an operation on any one of these three integers.

**Operations:**

1. Replace `a` with `b + c`.
2. Replace `b` with `a + c`.
3. Replace `c` with `a + b`.

You can also choose not to perform any operation.

Your task is to find the **minimum possible range** after performing at most one operation.

### What is Range?

Range means:

**Maximum element − Minimum element**

For example:

```text
a = 9, b = 2, c = 5

Maximum = 9
Minimum = 2

Range = 9 - 2 = 7
```

We need to find the minimum possible range.

---

# Core Concept ⭐

**Pattern: Greedy + Sorting + Mathematics**

We have two approaches to solve this problem.

- **Approach 1:** Try all four possibilities manually (no operation + three operations).
- **Approach 2:** Sort the numbers and use a mathematical observation to get the answer directly.

Approach 2 is more optimized and is the recommended solution.

---

# Approach 1 – Try All Possibilities (Brute Force)

### C++ Solution

This is your first approach, with all four possibilities considered.

```cpp
class Solution {
public:
    int minRange(int a, int b, int c) {

        int x = a, y = b, z = c;

        // Case 1: No operation
        int range = max({a, b, c}) - min({a, b, c});

        // Taking integer a
        a = y + z;

        int maxA = max({a, y, z});
        int minA = min({a, y, z});

        int rangeA = maxA - minA;

        // Taking integer b
        b = x + z;

        int maxB = max({x, b, z});
        int minB = min({x, b, z});

        int rangeB = maxB - minB;

        // Taking integer c
        c = x + y;

        int maxC = max({x, y, c});
        int minC = min({x, y, c});

        int rangeC = maxC - minC;

        return min({range, rangeA, rangeB, rangeC});
    }
};
```

## Code Explanation

**1. Store original values**

```cpp
int x = a, y = b, z = c;
```

We store the original values because we need them for all three operations.

Otherwise, modifying `a`, `b`, or `c` could affect the next calculations.

**2. Case 1 – No operation**

```cpp
int range = max({a, b, c}) - min({a, b, c});
```

Calculate the range using the original three numbers.

**3. Case 2 – Replace a**

```cpp
a = y + z;
```

We replace `a` with the sum of `b` and `c`.

Then calculate the new range:

```cpp
int maxA = max({a, y, z});
int minA = min({a, y, z});

int rangeA = maxA - minA;
```

**4. Case 3 – Replace b**

```cpp
b = x + z;
```

We replace `b` with the sum of the original `a` and `c`.

Calculate the new range:

```cpp
int maxB = max({x, b, z});
int minB = min({x, b, z});

int rangeB = maxB - minB;
```

**5. Case 4 – Replace c**

```cpp
c = x + y;
```

We replace `c` with the sum of the original `a` and `b`.

Calculate the new range:

```cpp
int maxC = max({x, y, c});
int minC = min({x, y, c});

int rangeC = maxC - minC;
```

**6. Return the minimum range**

```cpp
return min({range, rangeA, rangeB, rangeC});
```

We compare all four possibilities and return the smallest range.

### Time and Space Complexity

- **Time Complexity:** O(1) – Only four possibilities are checked.
- **Space Complexity:** O(1) – Only a few variables are used.

---

# Approach 2 – Sorting + Mathematics (Optimized) ⭐

This is the shorter and recommended approach.

### C++ Solution

```cpp
class Solution {
public:
    int minRange(int a, int b, int c) {

        // Store all three numbers
        vector<int> nums = {a, b, c};

        // Sort in ascending order
        sort(nums.begin(), nums.end());

        // Get smallest, middle and largest
        int smallest = nums[0];
        int middle = nums[1];
        int largest = nums[2];

        // Calculate range without operation
        int rangeWithoutOperation = largest - smallest;

        // Return minimum possible range
        return min(rangeWithoutOperation, middle);
    }
};
```

## Understanding the Optimized Approach

Let's understand this approach step by step.

### Step 1. Sort the Three Numbers

```cpp
vector<int> nums = {a, b, c};

sort(nums.begin(), nums.end());
```

We store all three numbers in a vector and sort them in ascending order.

**Example:**

```text
a = 9, b = 2, c = 5

Before sorting:
[9, 2, 5]

After sorting:
[2, 5, 9]
```

Now we can easily identify:

```text
smallest = 2
middle   = 5
largest  = 9
```

### Step 2. Store the Three Values

```cpp
int smallest = nums[0];
int middle = nums[1];
int largest = nums[2];
```

Because the array is sorted:

| Index | Value | Meaning |
|---|---:|---|
| `nums[0]` | 2 | Smallest |
| `nums[1]` | 5 | Middle |
| `nums[2]` | 9 | Largest |

### Step 3. Calculate Range Without Operation

```cpp
int rangeWithoutOperation = largest - smallest;
```

If we don't perform any operation:

```text
Range = 9 - 2
      = 7
```

### Step 4. Return Minimum Possible Range

```cpp
return min(rangeWithoutOperation, middle);
```

This is the most important line.

We compare:

1. `rangeWithoutOperation` – Range without performing an operation.
2. `middle` – Minimum range possible after the optimal operation.

But why is the middle number used here?

Let's understand.

---

# Why Do We Return `middle`?

After sorting:

```text
smallest = 2
middle   = 5
largest  = 9
```

We have three possible operations.

**Case 1: Replace the smallest number**

```text
smallest = middle + largest

2 = 5 + 9 = 14

New numbers:
14, 5, 9

Range = 14 - 5 = 9
```

**Case 2: Replace the middle number**

```text
middle = smallest + largest

5 = 2 + 9 = 11

New numbers:
2, 11, 9

Range = 11 - 2 = 9
```

**Case 3: Replace the largest number**

```text
largest = smallest + middle

9 = 2 + 5 = 7

New numbers:
2, 5, 7

Range = 7 - 2 = 5
```

Notice that replacing the largest number gives us the smallest range.

And:

```text
New Range = (smallest + middle) - smallest

          = middle
```

Therefore, the range after the optimal operation is always equal to the middle number.

So, we only need:

```cpp
return min(largest - smallest, middle);
```

**Important:** This mathematical observation assumes the problem's values are positive, as specified by the problem constraints.

---

# Detailed Dry Run

**Input:**

```cpp
a = 9;
b = 2;
c = 5;
```

### Step 1: Store the numbers

```cpp
vector<int> nums = {a, b, c};
```

```text
nums = [9, 2, 5]
```

### Step 2: Sort the numbers

```cpp
sort(nums.begin(), nums.end());
```

```text
nums = [2, 5, 9]
```

### Step 3: Identify smallest, middle and largest

```cpp
int smallest = nums[0];
int middle = nums[1];
int largest = nums[2];
```

| Variable | Value |
|---|---:|
| smallest | 2 |
| middle | 5 |
| largest | 9 |

### Step 4: Calculate range without operation

```cpp
int rangeWithoutOperation = largest - smallest;
```

```text
= 9 - 2
= 7
```

### Step 5: Find minimum range

```cpp
return min(rangeWithoutOperation, middle);
```

```text
= min(7, 5)
= 5
```

**Final Output:**

```text
5
```

---

# Approach 1 vs Approach 2

| Comparison | Approach 1 | Approach 2 |
|---|---|---|
| Technique | Try all possibilities | Sorting + Mathematics |
| Operations checked | 4 | 2 calculated possibilities |
| Code length | Longer | Shorter |
| Time Complexity | O(1) | O(1) |
| Space Complexity | O(1) | O(1) |
| Recommended | For understanding | For submission |

Both approaches have O(1) complexity because sorting only three elements takes constant time.

---

# Time and Space Complexity

### Approach 1

- **Time:** O(1) – We calculate four possible ranges.
- **Space:** O(1) – Only a few variables are used.

### Approach 2

- **Time:** O(1) – Sorting exactly three elements takes constant time.
- **Space:** O(1) – The vector contains only three elements.

---


# Pattern

**Greedy + Sorting + Mathematics**
