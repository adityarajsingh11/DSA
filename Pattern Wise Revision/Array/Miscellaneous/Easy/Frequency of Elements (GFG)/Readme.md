

# 📝 GFG — Frequency of Elements

### GFG Link

[Frequency of Elements](https://www.geeksforgeeks.org/problems/frequency-of-elements--111353/1)

### LeetCode Link

There is no exact equivalent identified. A related problem is [1207. Unique Number of Occurrences](https://leetcode.com/problems/unique-number-of-occurrences/).

---

# Problem Statement

Given an array `arr[]` of positive integers that may contain duplicate elements, return the frequency of each distinct element.

The output should contain pairs in the format:

`[element, frequency]`

The elements should appear in the order of their first occurrence in the original array.

## Example

**Input:**

```cpp
arr = {1, 2, 2, 3, 3, 5};
```

**Output:**

```text
[[1, 1], [2, 2], [3, 2], [5, 1]]
```

**Explanation:**

* `1` occurs once.
* `2` occurs twice.
* `3` occurs twice.
* `5` occurs once.

Therefore, the answer is `[[1,1], [2,2], [3,2], [5,1]]`.

---

# Core Concept ⭐

**Pattern: Hashing + Frequency Counting**

We use an `unordered_map` to store the frequency of each element.

### What is `unordered_map`?

It stores data in key-value pairs.

```cpp
unordered_map<int, int> freq;
```

Here:

* `key` = array element.
* `value` = frequency of that element.

For example:

```text
arr = [1, 2, 2, 3, 3, 5]

freq[1] = 1
freq[2] = 2
freq[3] = 2
freq[5] = 1
```

---

# C++ Solution

This solution uses your approach: count the frequencies first, then traverse the original array to preserve the order of first appearance.

```cpp
class Solution {
public:
    vector<vector<int>> countFreq(vector<int>& arr) {
        unordered_map<int, int> freq;

        // Count frequencies
        for (int i = 0; i < arr.size(); i++) {
            freq[arr[i]]++;
        }

        vector<vector<int>> ans;

        // Store each distinct element once
        for (int i = 0; i < arr.size(); i++) {
            if (freq[arr[i]] > 0) {
                ans.push_back({arr[i], freq[arr[i]]});
                freq[arr[i]] = 0;
            }
        }

        return ans;
    }
};
```

---

# Code Explanation

## Count the frequency

```cpp
unordered_map<int, int> freq;

for (int i = 0; i < arr.size(); i++) {
    freq[arr[i]]++;
}
```

We traverse the array and increase the frequency of each element.

For example:

```text
arr = [1, 2, 2, 3, 3, 5]
```

| `i` | `arr[i]` | Frequency update |
| --: | -------: | ---------------- |
|   0 |        1 | `freq[1] = 1`    |
|   1 |        2 | `freq[2] = 1`    |
|   2 |        2 | `freq[2] = 2`    |
|   3 |        3 | `freq[3] = 1`    |
|   4 |        3 | `freq[3] = 2`    |
|   5 |        5 | `freq[5] = 1`    |

Final frequency map:

```text
1 → 1
2 → 2
3 → 2
5 → 1
```

### Why do we use `freq[arr[i]]++`?

Suppose the current element is `2`.

```cpp
freq[2]++;
```

Each time `2` appears, its frequency increases by one.

Initially, its frequency is `0`. After the first occurrence, it becomes `1`; after the second occurrence, it becomes `2`.

## Create the answer vector

```cpp
vector<vector<int>> ans;
```

This stores the final element-frequency pairs.

For example:

```text
ans = [[1,1], [2,2], [3,2], [5,1]]
```

## Traverse the original array

```cpp
for (int i = 0; i < arr.size(); i++) {
    if (freq[arr[i]] > 0) {
        ans.push_back({arr[i], freq[arr[i]]});
        freq[arr[i]] = 0;
    }
}
```

This loop ensures that every distinct element is added only once.

### Understand the condition

```cpp
if (freq[arr[i]] > 0)
```

If the frequency is greater than zero, we have not added this element to the answer yet.

We add its element-frequency pair:

```cpp
ans.push_back({arr[i], freq[arr[i]]});
```

For example, when `arr[i] = 2`:

```text
freq[2] = 2

Add [2, 2] to ans.
```

### Why set the frequency to zero?

```cpp
freq[arr[i]] = 0;
```

After adding an element, we set its frequency to zero so that we can identify it as already processed.

When `2` appears again, its frequency is zero, so it will not be added a second time.

**Important:** We do this only after counting all frequencies. Setting the frequency to zero during the first counting loop would produce incorrect results.

---

# Detailed Dry Run

Input:

```cpp
arr = {1, 2, 2, 3, 3, 5};
```

### Step 1: Build the frequency map

```text
freq = {
    1: 1,
    2: 2,
    3: 2,
    5: 1
}
```

### Step 2: Traverse the array and build `ans`

Initially:

```text
ans = []
```

| `i` | `arr[i]` | Frequency before processing | Action                          | `ans`                       |
| --: | -------: | --------------------------: | ------------------------------- | --------------------------- |
|   0 |        1 |                           1 | Add `[1,1]`; set frequency to 0 | `[[1,1]]`                   |
|   1 |        2 |                           2 | Add `[2,2]`; set frequency to 0 | `[[1,1],[2,2]]`             |
|   2 |        2 |                           0 | Skip                            | Unchanged                   |
|   3 |        3 |                           2 | Add `[3,2]`; set frequency to 0 | `[[1,1],[2,2],[3,2]]`       |
|   4 |        3 |                           0 | Skip                            | Unchanged                   |
|   5 |        5 |                           1 | Add `[5,1]`; set frequency to 0 | `[[1,1],[2,2],[3,2],[5,1]]` |

Final output:

```text
[[1,1], [2,2], [3,2], [5,1]]
```

---

# Time and Space Complexity

Let `n` be the length of the array and `d` be the number of distinct elements.

**Time Complexity: `O(n)` average**

* First loop: `O(n)` average to count frequencies.
* Second loop: `O(n)` average to build the answer.

**Auxiliary Space Complexity: `O(d)`**

The frequency map stores one entry per distinct element. The output vector is excluded from auxiliary space.

