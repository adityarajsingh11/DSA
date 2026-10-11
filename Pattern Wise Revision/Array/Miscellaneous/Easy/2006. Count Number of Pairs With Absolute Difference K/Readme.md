# 📝 LeetCode 2006 — Count Number of Pairs With Absolute Difference K

### LeetCode Link

[2006. Count Number of Pairs With Absolute Difference K](https://leetcode.com/problems/count-number-of-pairs-with-absolute-difference-k/)

### GFG Link

[Pairs with Difference K](https://www.geeksforgeeks.org/problems/pairs-with-difference-k1713/1)

---

# Problem Statement

Given an integer array `nums` and an integer `k`, count the number of pairs `(i, j)` such that:

* `0 <= i < j < nums.length`
* `|nums[i] - nums[j]| == k`

**Important:** Different indices count as different pairs, even when the values are the same.

### Example

```text
Input:
nums = [1, 2, 2, 1]
k = 1

Output:
4
```

Explanation:

The valid index pairs are:

```text
Index (0,1) → (1,2) ✓
Index (0,2) → (1,2) ✓
Index (1,3) → (2,1) ✓
Index (2,3) → (2,1) ✓
```

Total valid pairs = **4**.

---

# Approach 1 — Brute Force

Check every possible pair using two nested loops.

### Code

```cpp
class Solution {
public:
    int countKDifference(vector<int>& nums, int k) {

        int n = nums.size();
        int count = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {

                if (abs(nums[i] - nums[j]) == k) {
                    count++;
                }
            }
        }

        return count;
    }
};
```

### Explanation

* Outer loop selects the first element.
* Inner loop selects the elements after it.
* If their absolute difference equals `k`, increment `count`.

We use `j = i + 1` because:

1. An element cannot pair with itself.
2. The same pair should not be checked twice.

### Complexity

* **Time:** `O(n²)`
* **Space:** `O(1)`

---

# Optimal Approach — Hash Map ⭐

We can solve this problem in **O(n) average time** using an `unordered_map`.

### Core Concept

Suppose the current element is `x`.

We need a previous element `y` such that:

$$
|x-y|=k
$$

This means:

$$
y=x-k \quad \text{or} \quad y=x+k
$$

Therefore, for each element, we check how many times `x-k` and `x+k` have already appeared.

### C++ Code

```cpp
class Solution {
public:
    int countKDifference(vector<int>& nums, int k) {

        unordered_map<int, int> mp;
        int count = 0;

        for (int i = 0; i < nums.size(); i++) {

            int x = nums[i];

            count += mp[x - k];
            count += mp[x + k];

            mp[x]++;
        }

        return count;
    }
};
```

---

# Understand the Hash Map

```cpp
unordered_map<int, int> mp;
```

The map stores:

```text
Key   → Array element
Value → Frequency of that element
```

For example:

```text
mp[1] = 2
```

means that the number `1` has appeared twice.

### The Most Important Part

```cpp
count += mp[x - k];
count += mp[x + k];

mp[x]++;
```

Suppose:

```text
x = 3
k = 2
```

The required previous values are:

```text
x - k = 3 - 2 = 1
x + k = 3 + 2 = 5
```

If `1` has appeared three times and `5` has appeared twice, the current `3` creates:

```text
3 + 2 = 5 valid pairs
```

We add those frequencies to `count`.

Finally:

```cpp
mp[x]++;
```

stores the current element for future pairs.

**Important:** Update the map after counting. Otherwise, the current element might be counted as its own pair when `k = 0`.

---

#  Dry Run

Consider:

```text
nums = [1, 2, 2, 1]
k = 1
```

Initially:

```text
count = 0
mp = {}
```

### Iteration 1

```text
x = 1
```

Check:

```text
mp[1 - 1] = mp[0] = 0
mp[1 + 1] = mp[2] = 0
```

Update:

```text
count = 0
mp[1] = 1
```

### Iteration 2

```text
x = 2
```

Check:

```text
mp[2 - 1] = mp[1] = 1
mp[2 + 1] = mp[3] = 0
```

Update:

```text
count = 0 + 1 + 0 = 1
mp[2] = 1
```

### Iteration 3

```text
x = 2
```

Check:

```text
mp[2 - 1] = mp[1] = 1
mp[2 + 1] = mp[3] = 0
```

Update:

```text
count = 1 + 1 + 0 = 2
mp[2] = 2
```

### Iteration 4

```text
x = 1
```

Check:

```text
mp[1 - 1] = mp[0] = 0
mp[1 + 1] = mp[2] = 2
```

Update:

```text
count = 2 + 0 + 2 = 4
mp[1] = 2
```

### Final Answer

```text
Output = 4
```

### Complete Dry Run Table

| `i` | `x` | `mp[x-k]` | `mp[x+k]` | `count` after processing | Map update  |
| --: | --: | --------: | --------: | -----------------------: | ----------- |
|   0 |   1 |         0 |         0 |                        0 | `mp[1] = 1` |
|   1 |   2 |         1 |         0 |                        1 | `mp[2] = 1` |
|   2 |   2 |         1 |         0 |                        2 | `mp[2] = 2` |
|   3 |   1 |         0 |         2 |                        4 | `mp[1] = 2` |

---

# Why Does This Count Duplicate Values Correctly?

Consider:

```text
nums = [1, 1, 2, 2]
k = 1
```

When we process the first `2`:

```text
mp[1] = 2
```

Therefore, it creates two pairs with the two previous occurrences of `1`.

When we process the second `2`, `mp[1]` is still `2`, so it creates two more pairs.

Total:

```text
2 + 2 = 4
```

This works because **each new element is paired with every valid element that appeared before it**.

---

# Brute Force vs. Optimal Solution

| Feature                       | Brute Force       | Hash Map             |
| ----------------------------- | ----------------- | -------------------- |
| Technique                     | Nested loops      | Frequency counting   |
| Time Complexity               | `O(n²)`           | `O(n)` average       |
| Space Complexity              | `O(1)`            | `O(n)`               |
| Sorting required              | No                | No                   |
| Handles duplicate index pairs | Yes               | Yes                  |
| Recommended                   | For understanding | For optimal solution |

---

# Complexity Analysis

### Time Complexity: `O(n)` average

We traverse the array once, and hash-map operations take `O(1)` average time.

### Space Complexity: `O(n)`

In the worst case, the map stores all `n` distinct elements.

---

# Pattern Recognition

When a problem asks you to count pairs satisfying a difference condition, consider:

**Hash Map + Frequency Counting**

