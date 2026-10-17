# 📝 LeetCode 88 — Merge Sorted Array

[88. Merge Sorted Array](https://leetcode.com/problems/merge-sorted-array/)

**Pattern:** Two Pointers + Merging + In-place Array
**Approach:** Start from the End
**Difficulty:** Easy

---

# 🟢 Problem Statement

You are given two sorted integer arrays, `nums1` and `nums2`.

* `nums1` has a size of `m + n`, where the first `m` elements are valid.
* The remaining `n` positions are empty slots represented by `0`.
* `nums2` contains `n` elements.

Merge `nums2` into `nums1` so that `nums1` becomes sorted in non-decreasing order.

**Important:** Modify `nums1` directly without returning a new array.

### Example

```text
Input:
nums1 = [1, 2, 3, 0, 0, 0]
m = 3

nums2 = [2, 5, 6]
n = 3

Output:
[1, 2, 2, 3, 5, 6]
```

---

# 🧠 Approach: Two Pointers from the End

Instead of starting from the beginning, we start from the **last valid elements** of both arrays.

Why?

`nums1` already has extra space at the end. If we start from the beginning, we might overwrite elements that we haven't processed yet.

Starting from the end avoids this problem.

### Pointer Initialization

```cpp
int idx = m + n - 1;
int i = m - 1;
int j = n - 1;
```

| Pointer | Purpose                                                  |
| ------- | -------------------------------------------------------- |
| `i`     | Last valid element of `nums1`                            |
| `j`     | Last element of `nums2`                                  |
| `idx`   | Position where the next largest element should be placed |

### Main Logic

Compare the elements from the end:

```cpp
if (nums1[i] > nums2[j]) {
    nums1[idx] = nums1[i];
    i--;
}
else {
    nums1[idx] = nums2[j];
    j--;
}

idx--;
```

* If `nums1[i]` is larger, place it at `nums1[idx]`.
* Otherwise, place `nums2[j]` at `nums1[idx]`.
* Move the pointer corresponding to the element you used.
* Decrease `idx` after every placement.

### What happens when a pointer reaches `-1`?

**Case 1: `j < 0`**

All elements of `nums2` have been placed. The remaining elements of `nums1` are already in their correct positions, so no extra work is needed.

**Case 2: `i < 0`**

All valid elements of `nums1` have been used, but `nums2` may still contain elements.

Copy the remaining elements of `nums2` into `nums1`.

---

# 💻 Complete C++ Code

Your solution is correct. Here it is with organized comments.

```cpp
class Solution {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {

        int idx = m + n - 1;  // Last index of nums1
        int i = m - 1;        // Last valid element of nums1
        int j = n - 1;        // Last element of nums2

        // Merge from the end
        while (i >= 0 && j >= 0) {

            if (nums1[i] > nums2[j]) {
                nums1[idx] = nums1[i];
                i--;
            }
            else {
                nums1[idx] = nums2[j];
                j--;
            }

            idx--;
        }

        // Copy remaining elements of nums2
        while (j >= 0) {
            nums1[idx] = nums2[j];
            idx--;
            j--;
        }
    }
};
```

---

## ✍️ Dry Run

Consider:

```text
nums1 = [1, 2, 3, 0, 0, 0]
m = 3

nums2 = [2, 5, 6]
n = 3
```

Initially:

```text
i = 2
j = 2
idx = 5
```

### Step-by-step execution

| Step | `nums1[i]` | `nums2[j]` | Comparison | Action                            | `idx` after |
| ---- | ---------: | ---------: | ---------- | --------------------------------- | ----------: |
| 1    |          3 |          6 | `3 < 6`    | Place `6` at index 5              |           4 |
| 2    |          3 |          5 | `3 < 5`    | Place `5` at index 4              |           3 |
| 3    |          3 |          2 | `3 > 2`    | Place `3` at index 3              |           2 |
| 4    |          2 |          2 | Equal      | Place `2` from `nums2` at index 2 |           1 |
| 5    |          2 |          — | `j < 0`    | Main loop ends                    |           1 |

After merging:

```text
nums1 = [1, 2, 2, 3, 5, 6]
```

**Final Output:**

```text
[1, 2, 2, 3, 5, 6]
```

---

# 🔍 Why Do We Traverse from the End?

Suppose we start from the beginning:

```text
nums1 = [1, 2, 3, 0, 0, 0]
nums2 = [2, 5, 6]
```

If we place `2` at the beginning of `nums1`, we might overwrite the original `1` or `2` before processing it.

Starting from the end ensures that we place the **largest remaining element into the last available position**, protecting the unprocessed elements.

### Key observation

Because both arrays are sorted, the largest remaining element must be at the end of one of the two valid portions.

We compare those two elements and place the larger one at `idx`.

---

## 📈 Time and Space Complexity

Let `m` and `n` be the numbers of valid elements in `nums1` and `nums2`.

**Time Complexity: `O(m + n)`**

Each element is processed at most once.

**Auxiliary Space Complexity: `O(1)`**

We modify `nums1` directly and use only three pointers. No extra array is created.

---

### 🎯 Interview Trick

Whenever you need to merge two sorted arrays **in-place**, and the first array has extra space at the end, consider using two pointers from the end.

**Why?** It avoids overwriting unprocessed elements and achieves linear time with constant auxiliary space.


---
---
---

# 📝 GFG — Merge Without Extra Space

[Merge Without Extra Space — GeeksforGeeks](https://www.geeksforgeeks.org/problems/merge-two-sorted-arrays-1587115620/1)

### 🟢 Problem Statement

Given two sorted arrays `a[]` and `b[]`, merge them in sorted order **without using extra space**.

* The first `n` smallest elements should be stored in `a[]`.
* The remaining `m` elements should be stored in `b[]`.
* Both arrays must remain sorted.

```
Input: a[] = [2, 4, 7, 10], b[] = [2, 3]
Output: a[] = [2, 2, 3, 4], b[] = [7, 10]
Explanation: After merging the two non-decreasing arrays, we get, [2, 2, 3, 4, 7, 10]
```

### 🧠 Your Approach: Concatenate + Sort

1. Copy both arrays into an extra vector `ans`.
2. Sort `ans` using `sort()`.
3. Copy the first `n` elements back into `a`.
4. Copy the remaining `m` elements into `b`.

### 💻 Code

```cpp
class Solution {
public:
    void mergeArrays(vector<int>& a, vector<int>& b) {
        vector<int> ans;

        for (int x : a)
            ans.push_back(x);

        for (int x : b)
            ans.push_back(x);

        sort(ans.begin(), ans.end());

        int n = a.size();
        int m = b.size();

        for (int i = 0; i < n; i++)
            a[i] = ans[i];

        for (int j = 0; j < m; j++)
            b[j] = ans[n + j];
    }
};
```

### ✍️ Example

```text
a = [2, 4, 7, 10]
b = [2, 3]

Combined and sorted:
[2, 2, 3, 4, 7, 10]

Output:
a = [2, 2, 3, 4]
b = [7, 10]
```

### 📈 Complexity

* **Time:** `O((n + m) log(n + m))`
* **Auxiliary Space:** `O(n + m)` for the extra vector.

**Important:** Your code produces the correct result, but it does **not** satisfy the problem's *without extra space* requirement. It is useful as a basic approach.

### ⚡ Quick Revision

The expected optimization is to merge the arrays without creating another vector, using the **Gap Method**.

* **Your approach:** Concatenate + Sort.
* **Optimized approach:** Gap Method.
* **Expected auxiliary space:** `O(1)` for the Gap Method.
