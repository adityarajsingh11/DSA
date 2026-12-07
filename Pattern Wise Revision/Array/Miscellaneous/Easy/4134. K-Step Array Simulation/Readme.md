# 📝 LeetCode 4134 – K-Step Array Simulation

### LeetCode Link

[4134. K-Step Array Simulation](https://leetcode.com/problems/k-step-array-simulation/)

### GFG Link

*Note: Is question ka exact equivalent GFG practice problem verify nahi ho paya hai.*

---

# Problem Statement

You are given an integer array `nums` and an integer `k`.

You need to perform the given array simulation exactly `k` times.

For every index `i`, apply the following two conditions:

1. If `i > 0` and `nums[i] > nums[i-1]`, increment the current element by 1.
2. If `i < n-1` and `nums[i] <= nums[i+1]`, decrement the current element by 1.

Return the final updated array after performing exactly `k` steps.

**Important Points:**

- `k` represents how many times the complete operation must be performed.
- Both conditions are independent.
- Both conditions can be true for the same element.
- All elements must be updated simultaneously.
- Every new step uses the array updated in the previous step.

---

# Core Concept ⭐

**Array Simulation + Temporary Array**

We need to perform the given operations repeatedly for `k` steps.

For this, we use an extra array named `updated`.

### Why do we need a temporary array?

Suppose:

```cpp
nums = [1, 2, 3, 4]
```

When we update an element, the next element should still compare against the original value from the current step.

If we directly modify `nums`, then the next element might compare against an already updated value.

Therefore, we use:

```cpp
vector<int> updated = nums;
```

We calculate all changes in `updated` and copy it back to `nums` only after processing every element.

This ensures **simultaneous updates**.

---

# Approach – Array Simulation

### Step-by-Step Approach

1. Calculate the size of the array using `n = nums.size()`.
2. Create a temporary array `updated`.
3. Run an outer loop exactly `k` times.
4. At the beginning of every step, copy `nums` into `updated`.
5. Traverse every index from `0` to `n-1`.
6. Check the left-neighbor condition:
   - If `i > 0` and `nums[i] > nums[i-1]`, increment `updated[i]`.
7. Check the right-neighbor condition:
   - If `i < n-1` and `nums[i] <= nums[i+1]`, decrement `updated[i]`.
8. After processing all elements, copy `updated` into `nums`.
9. Repeat until all `k` steps are completed.
10. Return the final array.

---

# Complete C++ Code (Your Solution)

```cpp
class Solution {
public:
    vector<int> simulateArray(vector<int>& nums, int k) {

        int n = nums.size();
        vector<int> updated = nums;

        for(int i = 0; i < k; i++) {

            updated = nums;

            for(int i = 0; i < n; i++) {

                if(i > 0 && nums[i] > nums[i-1]) {
                    updated[i]++;
                }

                if(i < n-1 && nums[i] <= nums[i+1]) {
                    updated[i]--;
                }
            }

            nums = updated;
        }

        return nums;
    }
};
```

---

# Code Explanation Step by Step

### Step 1: Calculate Array Size

```cpp
int n = nums.size();
```

Stores the total number of elements in the array.

For example:

```cpp
nums = [1, 2, 3, 4];

n = 4;
```

### Step 2: Create Temporary Array

```cpp
vector<int> updated = nums;
```

Creates a copy of the original array.

We use this array to store the updated values of the current simulation step.

### Step 3: Perform Simulation K Times

```cpp
for(int i = 0; i < k; i++)
```

This loop performs the complete operation exactly `k` times.

For example:

```cpp
k = 3;
```

The simulation will run three times.

- First iteration → Step 1
- Second iteration → Step 2
- Third iteration → Step 3

### Step 4: Copy Current Array

```cpp
updated = nums;
```

At the beginning of every step, copy the current array into `updated`.

This ensures that elements which do not change retain their previous values.

### Step 5: Traverse Every Element

```cpp
for(int i = 0; i < n; i++)
```

Checks every index of the array.

We start from index `0` because the first element can also be updated using its right neighbor.

### Step 6: Check Left Neighbor

```cpp
if(i > 0 && nums[i] > nums[i-1]) {
    updated[i]++;
}
```

Two conditions are checked:

- `i > 0` → A left neighbor must exist.
- `nums[i] > nums[i-1]` → Current element must be greater than its left neighbor.

If both conditions are true, increment the current element by 1.

**Example:**

```cpp
nums = [2, 5, 3];
```

At index `1`:

```cpp
nums[1] > nums[0]

5 > 2  // True
```

Therefore:

```cpp
updated[1]++;
```

### Step 7: Check Right Neighbor

```cpp
if(i < n-1 && nums[i] <= nums[i+1]) {
    updated[i]--;
}
```

Two conditions are checked:

- `i < n-1` → A right neighbor must exist.
- `nums[i] <= nums[i+1]` → Current element must be less than or equal to its right neighbor.

If both conditions are true, decrement the current element by 1.

**Example:**

```cpp
nums = [2, 5, 3];
```

At index `1`:

```cpp
nums[1] <= nums[2]

5 <= 3  // False
```

Therefore, no decrement happens.

### Step 8: Move to Next Simulation Step

```cpp
nums = updated;
```

After processing all elements, copy the updated array back into `nums`.

Now the next simulation step will use these updated values.

### Step 9: Return Final Array

```cpp
return nums;
```

Returns the array after completing all `k` simulation steps.

---

# Detailed Dry Run – Example

**Input:**

```cpp
nums = [1, 2, 3, 4]
k = 2
```

## Initial Array

```text
[1, 2, 3, 4]
```

## Step 1

We start with:

```text
nums = [1, 2, 3, 4]
updated = [1, 2, 3, 4]
```

Now check every index.

### Index 0

```cpp
i > 0
```

False, so left condition is skipped.

Right condition:

```cpp
1 <= 2
```

True, so decrement:

```text
updated[0] = 1 - 1 = 0
```

### Index 1

Left condition:

```cpp
2 > 1
```

True, so increment:

```text
updated[1] = 2 + 1 = 3
```

Right condition:

```cpp
2 <= 3
```

True, so decrement:

```text
updated[1] = 3 - 1 = 2
```

Both conditions are true, so the net change is zero.

### Index 2

Left condition:

```cpp
3 > 2
```

True, so increment:

```text
updated[2] = 3 + 1 = 4
```

Right condition:

```cpp
3 <= 4
```

True, so decrement:

```text
updated[2] = 4 - 1 = 3
```

Both conditions are true, so the net change is zero.

### Index 3

Left condition:

```cpp
4 > 3
```

True, so increment:

```text
updated[3] = 4 + 1 = 5
```

Right condition is skipped because there is no right neighbor.

### Array After Step 1

```cpp
[0, 2, 3, 5]
```

Now execute:

```cpp
nums = updated;
```

---

## Step 2

Now the current array is:

```cpp
nums = [0, 2, 3, 5]
```

We again copy it:

```cpp
updated = [0, 2, 3, 5]
```

Check every index.

| Index | Left Condition | Right Condition | Final Updated Value |
|---:|---|---|---:|
| 0 | No left neighbor | 0 <= 2 → -1 | -1 |
| 1 | 2 > 0 → +1 | 2 <= 3 → -1 | 2 |
| 2 | 3 > 2 → +1 | 3 <= 5 → -1 | 3 |
| 3 | 5 > 3 → +1 | No right neighbor | 6 |

After Step 2:

```cpp
[-1, 2, 3, 6]
```

**Final Output:**

```cpp
[-1, 2, 3, 6]
```

---

# Complete Dry Run Table

Input:

```cpp
nums = [1, 2, 3, 4]
k = 2
```

| Step | Array |
|---|---|
| Initial | [1, 2, 3, 4] |
| After Step 1 | [0, 2, 3, 5] |
| After Step 2 | [-1, 2, 3, 6] |

Final Answer:

```cpp
[-1, 2, 3, 6]
```

---

# Important Concepts ⭐

## 1. Why use two separate if statements?

We use:

```cpp
if(condition1) {
    updated[i]++;
}

if(condition2) {
    updated[i]--;
}
```

We do not use `else if`.

Because both conditions are independent and can be true for the same element.

For example:

```cpp
nums = [1, 2, 3];
```

At index `1`:

```cpp
2 > 1  // True
2 <= 3 // True
```

Therefore, both increment and decrement happen.

The net change is zero.

## 2. Why use `updated = nums`?

```cpp
updated = nums;
```

It resets the temporary array at the beginning of every simulation step.

This ensures unchanged elements retain their previous values.

## 3. Why use `nums = updated`?

```cpp
nums = updated;
```

It transfers the completed updates into the main array.

The next simulation step uses this new array.

## 4. What is the meaning of K?

`k` represents the number of times the complete simulation is performed.

For example:

```cpp
k = 3;
```

Means:

- Perform the complete operation once.
- Use the updated array for the second operation.
- Use the newly updated array for the third operation.

---

# Time and Space Complexity

Let:

- `n` = Number of elements in the array.
- `k` = Number of simulation steps.

### Time Complexity: O(n × k)

- Outer loop executes `k` times.
- Inner loop traverses all `n` elements.
- Each element requires constant-time operations.

Therefore:

```text
O(k × n)
```

### Space Complexity: O(n)

- We use an additional array `updated` of size `n`.
- Other variables require constant space.

Therefore:

```text
O(n)
```

---

# Pattern Recognition

**Pattern: Array Simulation**

Important concepts:

- Array Traversal
- Nested Loops
- Temporary Array
- Simultaneous Updates
- Repeated Operations

### When to use this pattern?

Use Array Simulation when:

- An operation must be repeated a fixed number of times.
- Each step depends on the previous step's result.
- Multiple array elements need to be updated according to given conditions.
- Updates must happen simultaneously.

