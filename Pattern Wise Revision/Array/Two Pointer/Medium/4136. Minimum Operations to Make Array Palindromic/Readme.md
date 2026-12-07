# 📝 LeetCode 4136 – Minimum Operations to Make Array Palindromic

### LeetCode Link
[4136. Minimum Operations to Make Array Palindromic](https://leetcode.com/problems/minimum-operations-to-make-array-palindromic/) [LeetCode](https://leetcode.com/problems/minimum-operations-to-make-array-palindromic/?utm_source=chatgpt.com)

### GFG Link
There is no exact GFG equivalent of this problem. But you can practise the main concept, **Disjoint Set Union (DSU)**, here:


---

# Problem Statement

You are given an integer array `nums`.

In one operation:
- Choose two integers `x` and `y`.
- Replace every occurrence of `x` in the array with `y`.

Return the minimum number of operations required to make the array a palindrome.

**A palindrome array reads the same from left to right and right to left.**

### Example 1

**Input:**
```cpp
nums = [1, 2, 3, 3, 1, 4]
```

**Output:**
```cpp
2
```

**Explanation:**

Operation 1: Replace `1` with `4`.

```text
[1, 2, 3, 3, 1, 4]
          ↓
[4, 2, 3, 3, 4, 4]
```

Operation 2: Replace `2` with `4`.

```text
[4, 2, 3, 3, 4, 4]
          ↓
[4, 4, 3, 3, 4, 4]
```

Now the array is a palindrome.

Answer = `2`

---

# Core Concept ⭐

**Two Pointers + DSU (Disjoint Set Union)**

We need to understand two concepts.

### Two Pointers

A palindrome requires mirror elements to be equal.

```text
nums = [1, 2, 3, 3, 1, 4]

        i              j
        ↓              ↓
       [1, 2, 3, 3, 1, 4]
```

We compare:

```text
nums[0] == nums[5]  → 1 != 4
nums[1] == nums[4]  → 2 != 1
nums[2] == nums[3]  → 3 == 3
```

If both values are already equal, no operation is needed.

If they are different, they must eventually become equal.

### DSU (Disjoint Set Union)

DSU helps us maintain groups of values.

It mainly has two operations:

| Function | Work |
|---|---|
| `find(x)` | Finds the main parent/leader of x |
| Union | Merges two different groups |

**Why do we need DSU?**

Consider:

```cpp
nums = [1, 2, 1, 2]
```

Mirror comparisons:

```text
1 != 2  → Merge group of 1 and 2
2 != 1  → Already in the same group
```

Only one operation is needed.

```text
[1, 2, 1, 2]
      ↓
[2, 2, 2, 2]
```

If we simply count unequal pairs, we would get `2`, which is wrong.

DSU prevents counting the same merge again.

---

# C++ Solution

```cpp
class Solution {
public:

    unordered_map<int, int> parent;

    // Finds the main parent (leader) of a value
    int find(int x) {

        // If x is not present, make it its own parent
        if (parent.find(x) == parent.end()) {
            parent[x] = x;
        }

        // Path Compression
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }

        return parent[x];
    }

    int minOperations(vector<int>& nums) {

        parent.clear();

        int i = 0;
        int j = nums.size() - 1;

        int ans = 0;

        // Compare mirror elements using two pointers
        while (i < j) {

            // Find the leaders of both values
            int x = find(nums[i]);
            int y = find(nums[j]);

            // If both belong to different groups
            if (x != y) {

                // Merge both groups
                parent[x] = y;  // yaha se parent update ho rha h 

                // Count one operation
                ans++;
            }

            i++;
            j--;
        }

        return ans;
    }
};
```

---

# Code Explanation

### `unordered_map<int, int> parent`

```cpp
unordered_map<int, int> parent;
```

Stores the parent of each value.

Initially, every value is its own parent.

For example:

```text
Value:   1   2   3   4
Parent:  1   2   3   4
```

### `find(int x)`

```cpp
int find(int x) {

    if (parent.find(x) == parent.end()) {
        parent[x] = x;
    }

    if (parent[x] != x) {
        parent[x] = find(parent[x]);
    }

    return parent[x];
}
```

**Purpose:** Finds the main parent of a value.

Suppose:

```text
parent[1] = 2
parent[2] = 3
parent[3] = 3
```

Diagram:

```text
1 → 2 → 3
        ↑
        Leader
```

Calling:

```cpp
find(1);
```

Returns:

```text
3
```

Because `3` is the main parent of `1`.

The line:

```cpp
parent[x] = find(parent[x]);
```

is called **Path Compression**. It directly connects the value to its main parent to make future searches faster.

### `minOperations()`

```cpp
int i = 0;
int j = nums.size() - 1;
int ans = 0;
```

- `i` → Starts from the first index.
- `j` → Starts from the last index.
- `ans` → Counts the required operations.

```cpp
while (i < j)
```

Runs until both pointers meet or cross.

```cpp
int x = find(nums[i]);
int y = find(nums[j]);
```

Finds the main parents of both mirror values.

```cpp
if (x != y) {
    parent[x] = y;
    ans++;
}
```

If both values belong to different groups:
- Merge their groups.
- Increase the answer by one.

Finally:

```cpp
i++;
j--;
```

Move both pointers towards the middle.

---

# Detailed Dry Run

**Input:**

```cpp
nums = [1, 2, 3, 3, 1, 4]
```

Initially:

```text
i = 0
j = 5
ans = 0
```

### Step 1

```text
[1, 2, 3, 3, 1, 4]
 ↑              ↑
 i              j
```

Values:

```cpp
x = find(1);  // 1
y = find(4);  // 4
```

Check:

```cpp
if (x != y)
```

`1 != 4` → True.

Merge:

```cpp
parent[1] = 4;
ans++;
```

Parent map:

```text
1 → 4
4 → 4
```

Answer = `1`

### Step 2

Move pointers:

```text
[1, 2, 3, 3, 1, 4]
    ↑        ↑
    i        j
```

Values:

```cpp
x = find(2);  // 2
y = find(1);  // 4
```

Why does `find(1)` return `4`?

Because:

```text
1 → 4
```

Now:

```cpp
if (2 != 4)
```

True.

Merge:

```cpp
parent[2] = 4;
ans++;
```

Parent map:

```text
1 → 4
2 → 4
4 → 4
```

Answer = `2`

### Step 3

Move pointers:

```text
[1, 2, 3, 3, 1, 4]
       ↑  ↑
       i  j
```

Values:

```cpp
x = find(3);  // 3
y = find(3);  // 3
```

Check:

```cpp
if (x != y)
```

`3 != 3` → False.

No operation needed.

Answer = `2`

Now `i == j`, so the loop stops.

**Final Answer = 2**

---

# Important Dry Run – `nums = [1, 2, 1, 2]`

**Input:**
```cpp
nums = [1, 2, 1, 2]
```

Initially:

```cpp
i = 0;
j = 3;
ans = 0;
parent = {};
```

### Step 1: First Comparison

```text
nums = [1, 2, 1, 2]
        ↑        ↑
        i        j
```

Code:
```cpp
int x = find(nums[i]);  // find(1) = 1
int y = find(nums[j]);  // find(2) = 2
```

Initially, both values are not present in `parent`, so:

```text
parent[1] = 1
parent[2] = 2
```

Now:

```cpp
if (x != y)
```

`1 != 2` → True.

Merge:
```cpp
parent[1] = 2;
ans++;
```

Parent map:

| Value | Parent |
|---|---|
| 1 | 2 |
| 2 | 2 |

Answer = `1`

### Step 2: Second Comparison

Move pointers:

```cpp
i++;  // 1
j--;  // 2
```

```text
nums = [1, 2, 1, 2]
           ↑  ↑
           i  j
```

Code:
```cpp
int x = find(nums[i]);  // find(2) = 2
int y = find(nums[j]);  // find(1) = 2
```

**Why does `find(1)` return 2?**

Because in the previous step:

```cpp
parent[1] = 2;
```

So both values have the same parent.

Now:

```cpp
if (x != y)
```

`2 != 2` → False.

No merging and no increment.

Answer remains `1`.

### Step 3: Loop Ends

Now:

```cpp
i = 2;
j = 1;
```

Condition:

```cpp
i < j
```

`2 < 1` → False.

Loop stops.

## Final Result

```cpp
return ans;  // 1
```

**Output:**
```cpp
1
```

### Visual Understanding ⭐

Initially:

```text
1       2
```

After first comparison:

```text
1 ─── 2
```

Now both belong to the same group.

That's why the second comparison does not require another operation.

Actual operation:

```cpp
[1, 2, 1, 2]
       ↓ Replace all 1 with 2
[2, 2, 2, 2]
```

**Remember:** DSU prevents us from counting the same group merge multiple times.

---


# Important: Why DSU Gives Minimum Operations?

Suppose a group contains:

```text
1, 2, 4
```

To make all three values equal:

```text
1 → 4   (1 operation)
2 → 4   (1 operation)
```

Total = `2` operations.

In general:

**A group containing k distinct values requires exactly k - 1 operations.**

Every successful DSU merge combines two groups and reduces the number of groups by one. Therefore, counting successful merges gives the minimum operations.

---

# Time and Space Complexity

Let `n` be the size of the array.

**Time Complexity:**

- Two Pointers: `O(n)`
- DSU operations: Nearly `O(1)` each.
- Overall: `O(n × α(n))`, approximately `O(n)`.

Here, `α(n)` is the inverse Ackermann function.

**Space Complexity:** `O(n)` for the parent map.

---

# Pattern Recognition

| Concept | Purpose |
|---|---|
| Two Pointers | Compare mirror elements |
| DSU | Maintain groups of values |
| Find | Find the leader of a group |
| Union | Merge two groups |
| Path Compression | Make future find operations faster |
