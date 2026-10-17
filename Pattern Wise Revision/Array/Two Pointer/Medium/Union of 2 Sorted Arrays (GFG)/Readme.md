# 📝 GFG — Union of 2 Sorted Arrays

[Union of 2 Sorted Arrays — GeeksforGeeks](https://www.geeksforgeeks.org/problems/union-of-two-sorted-arrays-1587115621/1)

**Pattern:** Two Pointers + Sorted Arrays + Duplicate Handling
**Approach:** Two Pointer
**Time Complexity:** `O(n + m)`

---

# 🟢 Problem Statement

Given two sorted arrays `arr1` and `arr2`, find their **union**.

The union contains all distinct elements present in either array, in sorted order.

### Example

```text
Input:
arr1 = [1, 2, 3, 4, 5]
arr2 = [1, 2, 3, 6, 7]

Output:
[1, 2, 3, 4, 5, 6, 7]
```

**Explanation:** Common elements like `1`, `2`, and `3` appear only once in the result.

---

# 🧠 Approach: Two Pointers

Since both arrays are already sorted, we can use two pointers to build the union without sorting again.

* `i` points to the current element of `arr1`.
* `j` points to the current element of `arr2`.
* `res` stores the union in sorted order.

### Main Logic

**Case 1: `arr1[i] < arr2[j]`**

The smaller element comes first.

```cpp
if (res.empty() || res.back() != arr1[i])
    res.push_back(arr1[i]);

i++;
```

Add the element only if it differs from the last element in `res`, then move `i`.

**Case 2: `arr2[j] < arr1[i]`**

Similarly, add `arr2[j]` if it is not a duplicate, then move `j`.

**Case 3: Both elements are equal**

```cpp
if (res.empty() || res.back() != arr1[i])
    res.push_back(arr1[i]);

i++;
j++;
```

Add the common element once and move both pointers.

**Case 4: One array finishes**

Copy the remaining elements from the other array, skipping duplicates.

---

# C++ Code


```cpp
class Solution {
public:
    vector<int> findUnion(vector<int>& arr1, vector<int>& arr2) {

        vector<int> res;

        int i = 0, j = 0;
        int n = arr1.size(), m = arr2.size();

        // Traverse both arrays
        while (i < n && j < m) {

            if (arr1[i] < arr2[j]) {

                if (res.empty() || res.back() != arr1[i])
                    res.push_back(arr1[i]);

                i++;
            }
            else if (arr2[j] < arr1[i]) {

                if (res.empty() || res.back() != arr2[j])
                    res.push_back(arr2[j]);

                j++;
            }
            else {

                // Equal elements: add only once
                if (res.empty() || res.back() != arr1[i])
                    res.push_back(arr1[i]);

                i++;
                j++;
            }
        }

        // Process remaining elements of arr1
        while (i < n) {

            if (res.empty() || res.back() != arr1[i])
                res.push_back(arr1[i]);

            i++;
        }

        // Process remaining elements of arr2
        while (j < m) {

            if (res.empty() || res.back() != arr2[j])
                res.push_back(arr2[j]);

            j++;
        }

        return res;
    }
};
```

---

## ✍️ Dry Run

Consider:

```text
arr1 = [1, 2, 3, 4]
arr2 = [2, 3, 5, 6]
```

Initially:

```text
i = 0, j = 0
res = []
```

### Main Loop

| Step | `arr1[i]` | `arr2[j]` | Condition | Action                     | `res`          |
| ---- | --------: | --------: | --------- | -------------------------- | -------------- |
| 1    |         1 |         2 | `1 < 2`   | Add 1, increment `i`       | `[1]`          |
| 2    |         2 |         2 | Equal     | Add 2 once, increment both | `[1, 2]`       |
| 3    |         3 |         3 | Equal     | Add 3 once, increment both | `[1, 2, 3]`    |
| 4    |         4 |         5 | `4 < 5`   | Add 4, increment `i`       | `[1, 2, 3, 4]` |

Now `i = 4`, so `arr1` is exhausted.

### Process Remaining Elements

The remaining elements in `arr2` are `5` and `6`.

```text
res = [1, 2, 3, 4, 5, 6]
```

**Final Output:**

```text
[1, 2, 3, 4, 5, 6]
```

---

# 🔍 Important Concepts

### Why use `res.back()`?

```cpp
res.back() != arr1[i]
```

`res.back()` returns the last element of the result vector.

Because both input arrays are sorted and we build the result in sorted order, any duplicate of the most recently added value can be detected by comparing it with `res.back()`.

For example:

```text
arr1 = [1, 1, 2]
arr2 = [1, 2, 2]
```

Without duplicate checks, the result could contain repeated elements.

With the check:

```cpp
if (res.empty() || res.back() != value)
```

the result becomes:

```text
[1, 2]
```

### Why check `res.empty()`?

Initially, `res` contains no elements.

Calling `res.back()` on an empty vector is invalid, so we first check whether the vector is empty.

The `||` operator uses short-circuit evaluation: if `res.empty()` is true, the second condition is not evaluated.

---

## 📈 Time and Space Complexity

Let:

* `n` = size of `arr1`
* `m` = size of `arr2`

**Time Complexity: `O(n + m)`**

* Each pointer moves only forward.
* Each array element is processed at most once.
* No additional sorting is required.

**Auxiliary Space Complexity: `O(1)`**, excluding the output vector.

**Output Space Complexity: `O(n + m)`** in the worst case, when all elements are distinct.

---

**Similar questions to practise:**

* [LeetCode 88 — Merge Sorted Array](https://leetcode.com/problems/merge-sorted-array/)
* [LeetCode 349 — Intersection of Two Arrays](https://leetcode.com/problems/intersection-of-two-arrays/)
* [LeetCode 350 — Intersection of Two Arrays II](https://leetcode.com/problems/intersection-of-two-arrays-ii/)
