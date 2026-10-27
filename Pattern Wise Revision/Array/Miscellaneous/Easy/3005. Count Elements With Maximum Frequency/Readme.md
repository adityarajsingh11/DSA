# 📝 LeetCode 3005 — Count Elements With Maximum Frequency

### LeetCode Link

[3005. Count Elements With Maximum Frequency](https://leetcode.com/problems/count-elements-with-maximum-frequency/)

### GFG Link

No exact equivalent identified.

---

# Problem Statement

You are given an integer array `nums`.

Return the **total number of occurrences of all elements that have the maximum frequency** in the array.

### Example

**Input:**

```cpp
nums = {1, 2, 2, 3, 1, 4};
```

**Output:**

```text
4
```

**Explanation:**

The frequency of each element is:

| Element | Frequency |
| ------- | --------: |
| 1       |         2 |
| 2       |         2 |
| 3       |         1 |
| 4       |         1 |

The maximum frequency is `2`.

Both `1` and `2` occur twice, so the answer is:

`2 + 2 = 4`

---

# Core Concept ⭐

**Pattern: Hashing + Frequency Counting + Sorting**

We use three main steps:

1. Count the frequency of every element using `unordered_map`.
2. Store all frequencies in a vector.
3. Sort the vector in decreasing order and add all frequencies equal to the maximum frequency.

---

# C++ Solution

This solution follows your approach using a frequency map and sorting in decreasing order.

```cpp
class Solution {
public:
    int maxFrequencyElements(vector<int>& nums) {
        int n = nums.size();

        unordered_map<int, int> freq;

        // Count frequencies
        for (int i = 0; i < n; i++) {
            freq[nums[i]]++;
        }

        vector<int> arr;

        // Store frequencies
        for (auto it : freq) {
            arr.push_back(it.second);
        }

        // Sort in decreasing order
        sort(arr.begin(), arr.end(), greater<int>());

        int ans = 0;

        ans += arr[0];

        // Add all frequencies equal to the maximum
        for (int i = 1; i < arr.size(); i++) {
            if (arr[i] == arr[0]) {
                ans += arr[i];
            }
            else {
                break;
            }
        }

        return ans;
    }
};
```

---

# Code Explanation

## Count the frequency of each element

```cpp
unordered_map<int, int> freq;

for (int i = 0; i < n; i++) {
    freq[nums[i]]++;
}
```

The map stores each element and its frequency.

For example:

```text
nums = [1, 2, 2, 3, 1, 4]

freq[1] = 2
freq[2] = 2
freq[3] = 1
freq[4] = 1
```

`freq[nums[i]]++` increases the frequency of the current element by one.

## Store frequencies in a vector

```cpp
vector<int> arr;

for (auto it : freq) {
    arr.push_back(it.second);
}
```

Here, `it.second` represents the frequency of an element.

The vector contains:

```text
arr = [2, 2, 1, 1]
```

**Important:** The order of frequencies in the vector is not guaranteed because `unordered_map` does not preserve insertion order.

## Sort in decreasing order

```cpp
sort(arr.begin(), arr.end(), greater<int>());
```

This sorts the frequencies from largest to smallest.

```text
Before: [2, 1, 2, 1]
After:  [2, 2, 1, 1]
```

Now the maximum frequency is at index `0`.

```cpp
arr[0] = 2
```

## Initialize the answer

```cpp
int ans = 0;
ans += arr[0];
```

We add the maximum frequency once.

```text
ans = 2
```

## Add the remaining maximum frequencies

```cpp
for (int i = 1; i < arr.size(); i++) {
    if (arr[i] == arr[0]) {
        ans += arr[i];
    }
    else {
        break;
    }
}
```

Because the vector is sorted in decreasing order, all maximum frequencies appear at the beginning.

* If `arr[i] == arr[0]`, add that frequency.
* Otherwise, stop because the remaining frequencies will be smaller.

---

# Detailed Dry Run

**Input:**

```cpp
nums = [1, 2, 2, 3, 1, 4]
```

### Step 1: Frequency map

```text
Element    Frequency
   1           2
   2           2
   3           1
   4           1
```

### Step 2: Create the frequency vector

```text
arr = [2, 2, 1, 1]
```

The order before sorting can vary.

### Step 3: Sort in decreasing order

```text
arr = [2, 2, 1, 1]
```

### Step 4: Calculate the answer

Initially:

```cpp
ans = arr[0];
```

Therefore:

```text
ans = 2
```

Now execute the loop:

| `i` | `arr[i]` | `arr[0]` | Condition | Action | `ans` |
| --: | -------: | -------: | --------- | ------ | ----: |
|   1 |        2 |        2 | Equal     | Add 2  |     4 |
|   2 |        1 |        2 | Not equal | Break  |     4 |

Final result:

```text
Output = 4
```

---

# Why Does `arr[i] == arr[0]` Work?

Because the vector is sorted in decreasing order.

For example:

```text
arr = [5, 5, 5, 3, 2, 1]
```

The maximum frequency is `5`.

All maximum frequencies appear at the beginning:

```text
5 + 5 + 5 = 15
```

As soon as we encounter `3`, we stop because no later element can be equal to `5`.

---

# Time and Space Complexity

Let:

* `n` = number of elements in `nums`.
* `d` = number of distinct elements.

**Time Complexity: `O(n + d log d)`**

* Frequency counting: `O(n)` average.
* Sorting the frequency vector: `O(d log d)`.
* Traversing the maximum frequencies: `O(d)`.

**Space Complexity: `O(d)`**

The frequency map and vector store information for distinct elements.
