# 📝 LeetCode 56 — Merge Intervals

**Problem Links:**

* [LeetCode 56 — Merge Intervals](https://leetcode.com/problems/merge-intervals/)
* [GFG — Merge Overlapping Intervals](https://www.geeksforgeeks.org/problems/overlapping-intervals--170633/1)

# Problem Statement

You are given an array of intervals where `intervals[i] = [start, end]`.

Merge all overlapping intervals and return an array of the non-overlapping intervals that cover all the intervals in the input.

### Example

```text
Input:  [[1,3], [2,6], [8,10], [15,18]]

Output: [[1,6], [8,10], [15,18]]
```

**Explanation:**

* `[1,3]` and `[2,6]` overlap, so merge them into `[1,6]`.
* `[8,10]` does not overlap with `[1,6]`.
* `[15,18]` does not overlap with `[8,10]`.

---

# Core Concept

The main idea is to **sort the intervals and merge overlapping intervals**.

Consider:

```text
Intervals = [[1,3], [2,6], [5,8], [10,12]]
```

Visual representation:

```text
[1------3]
   [2----------6]
       [5----------8]
                         [10---12]
```

The first three intervals overlap directly or indirectly.

Therefore:

```text
[[1,3], [2,6], [5,8], [10,12]]
                 ↓
[[1,8], [10,12]]
```

### Why do we sort first?

Sorting by starting points places intervals in increasing order.

```text
Before sorting:
[[8,10], [1,3], [2,6]]

After sorting:
[[1,3], [2,6], [8,10]]
```

Now, we can determine whether the current interval overlaps with the previous merged interval.

**Important condition:**

```cpp
intervals[i][0] <= ans.back()[1]
```

If the current interval's starting point is less than or equal to the previous merged interval's ending point, they overlap.

---

# Approach 1: Two Traversals

## Approach

Your first solution uses two nested loops.

* The outer loop selects an interval.
* The inner loop checks subsequent intervals for overlap.
* If intervals overlap, update the current `end`.
* Once the overlapping intervals are merged, add the merged interval to `ans`.
* Skip intervals that have already been covered by a previous merge.

### Code

```cpp
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        int n = intervals.size();

        // Sort the intervals
        sort(intervals.begin(), intervals.end());

        vector<vector<int>> ans;

        for (int i = 0; i < n; i++) {
            int start = intervals[i][0];
            int end = intervals[i][1];

            // Skip intervals already covered by a merged interval
            if (!ans.empty() && end <= ans.back()[1]) {
                continue;
            }

            // Merge overlapping intervals
            for (int j = i + 1; j < n; j++) {
                if (intervals[j][0] <= end) {
                    end = max(end, intervals[j][1]);
                } else {
                    break;
                }
            }

            ans.push_back({start, end});
        }

        return ans;
    }
};
```

## 🔍 Code Explanation

### Step 1: Sort the intervals

```cpp
sort(intervals.begin(), intervals.end());
```

Sorts intervals by their starting points. If starting points are equal, their ending points determine the order.

### Step 2: Select the current interval

```cpp
int start = intervals[i][0];
int end = intervals[i][1];
```

Store the current interval's starting and ending points.

For example:

```text
Current interval = [2,6]

start = 2
end   = 6
```

### Step 3: Skip already covered intervals

```cpp
if (!ans.empty() && end <= ans.back()[1]) {
    continue;
}
```

This checks whether the current interval is already covered by the last merged interval.

**Note:** Because the intervals are sorted by starting point, checking `end <= ans.back()[1]` is sufficient here: the current interval's start cannot be before the previous merged interval's start.

For example:

```text
ans.back()      = [1,8]
Current interval = [2,6]
```

Since `6 <= 8`, the current interval is already covered.

Therefore, skip it.

### Step 4: Merge overlapping intervals

```cpp
for (int j = i + 1; j < n; j++) {
    if (intervals[j][0] <= end) {
        end = max(end, intervals[j][1]);
    } else {
        break;
    }
}
```

If the next interval starts before or exactly when the current merged interval ends, they overlap.

Update `end` using `max()`.

Otherwise, stop because the intervals are sorted.

### Step 5: Store the merged interval

```cpp
ans.push_back({start, end});
```

Add the final merged interval to the answer.

---

## Dry Run — Approach 1

Consider:

```text
intervals = [[1,3], [2,6], [5,8], [10,12]]
```

After sorting:

```text
[[1,3], [2,6], [5,8], [10,12]]
```

Initially:

```text
ans = []
```

### Iteration 1: `i = 0`

Current interval:

```text
[1,3]

start = 1
end   = 3
```

The inner loop starts at `j = 1`.

| `j` | Current interval | Condition         | Updated `end` |
| --: | ---------------- | ----------------- | ------------: |
|   1 | `[2,6]`          | `2 <= 3` → True   |             6 |
|   2 | `[5,8]`          | `5 <= 6` → True   |             8 |
|   3 | `[10,12]`        | `10 <= 8` → False |          Stop |

The merged interval is:

```text
[1,8]
```

Add it to `ans`:

```text
ans = [[1,8]]
```

### Iteration 2: `i = 1`

Current interval:

```text
[2,6]
```

Check:

```cpp
end <= ans.back()[1]
6 <= 8  // True
```

This interval is already covered by `[1,8]`.

Therefore, `continue` skips it.

```text
ans = [[1,8]]
```

### Iteration 3: `i = 2`

Current interval:

```text
[5,8]
```

Check:

```cpp
8 <= 8  // True
```

It is already covered, so skip it.

```text
ans = [[1,8]]
```

### Iteration 4: `i = 3`

Current interval:

```text
[10,12]
```

Check:

```cpp
12 <= 8  // False
```

It is not covered.

The inner loop has no further intervals to process, so add it to the answer.

```text
ans = [[1,8], [10,12]]
```

### Final Output

```text
[[1,8], [10,12]]
```

### Complexity — Approach 1

* **Time:** `O(n²)` worst case, due to the nested loops, plus `O(n log n)` sorting.
* **Auxiliary space:** `O(n)` for the answer array, excluding sorting-related stack space.

---

# Approach 2: Single Traversal

## Approach

Your second solution is more efficient because it uses only one loop after sorting.

Instead of repeatedly scanning future intervals, we compare each interval with the **last interval in `ans`**.

There are two cases.

**Case 1: No overlap**

```cpp
ans.empty() || intervals[i][0] > ans.back()[1]
```

Add the current interval to `ans`.

**Case 2: Overlap**

```cpp
else {
    ans.back()[1] = max(ans.back()[1], intervals[i][1]);
}
```

Update the ending point of the last merged interval.

### Code

```cpp
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        int n = intervals.size();

        // Sort the intervals
        sort(intervals.begin(), intervals.end());

        vector<vector<int>> ans;

        for (int i = 0; i < n; i++) {

            // No overlap
            if (ans.empty() || intervals[i][0] > ans.back()[1]) {
                ans.push_back(intervals[i]);
            }
            else {
                // Merge overlapping intervals
                ans.back()[1] = max(ans.back()[1], intervals[i][1]);
            }
        }

        return ans;
    }
};
```

## 🔍 Code Explanation

### Step 1: Sort the intervals

```cpp
sort(intervals.begin(), intervals.end());
```

Sorting ensures we process intervals in increasing order of their starting points.

### Step 2: Check for no overlap

```cpp
if (ans.empty() || intervals[i][0] > ans.back()[1]) {
    ans.push_back(intervals[i]);
}
```

Two conditions are checked:

* `ans.empty()`: There is no previous interval to compare with.
* `intervals[i][0] > ans.back()[1]`: The current interval starts after the last merged interval ends.

For example:

```text
Last merged interval = [1,6]
Current interval     = [8,10]
```

Since:

```text
8 > 6
```

There is no overlap.

Add `[8,10]` to `ans`.

### Step 3: Merge overlapping intervals

```cpp
else {
    ans.back()[1] = max(ans.back()[1], intervals[i][1]);
}
```

If the current interval overlaps with the last merged interval, update the ending point.

For example:

```text
Last merged interval = [1,6]
Current interval     = [4,8]
```

Since `4 <= 6`, they overlap.

Update:

```cpp
ans.back()[1] = max(6, 8);
```

The merged interval becomes:

```text
[1,8]
```

**Notice:** We update `ans.back()[1]` directly. We don't need a separate `start` and `end` variable or another loop.

---

##  Dry Run — Approach 2

Input:

```text
intervals = [[1,3], [2,6], [5,8], [10,12]]
```

After sorting:

```text
[[1,3], [2,6], [5,8], [10,12]]
```

Initially:

```text
ans = []
```

### Iteration 1: `i = 0`

Current interval:

```text
[1,3]
```

Since `ans` is empty:

```cpp
ans.empty()  // True
```

Add the interval.

```text
ans = [[1,3]]
```

### Iteration 2: `i = 1`

Current interval:

```text
[2,6]
```

Last merged interval:

```text
[1,3]
```

Check:

```text
Current start = 2
Previous end  = 3

2 > 3  // False
```

Therefore, the intervals overlap.

Update:

```cpp
ans.back()[1] = max(3, 6);
```

Result:

```text
ans = [[1,6]]
```

### Iteration 3: `i = 2`

Current interval:

```text
[5,8]
```

Last merged interval:

```text
[1,6]
```

Check:

```text
Current start = 5
Previous end  = 6

5 > 6  // False
```

The intervals overlap.

Update:

```cpp
ans.back()[1] = max(6, 8);
```

Result:

```text
ans = [[1,8]]
```

### Iteration 4: `i = 3`

Current interval:

```text
[10,12]
```

Last merged interval:

```text
[1,8]
```

Check:

```text
Current start = 10
Previous end  = 8

10 > 8  // True
```

There is no overlap.

Add the current interval:

```text
ans = [[1,8], [10,12]]
```

### Final Output

```text
[[1,8], [10,12]]
```

### Dry Run Summary

| `i` | Current interval | Operation | `ans` after iteration |
| --: | ---------------- | --------- | --------------------- |
|   0 | `[1,3]`          | Add       | `[[1,3]]`             |
|   1 | `[2,6]`          | Merge     | `[[1,6]]`             |
|   2 | `[5,8]`          | Merge     | `[[1,8]]`             |
|   3 | `[10,12]`        | Add       | `[[1,8],[10,12]]`     |

### Complexity — Approach 2

* **Time:** `O(n log n)` overall, because sorting takes `O(n log n)` and the traversal takes `O(n)`.
* **Auxiliary space:** `O(n)` for the answer array, excluding sorting-related stack space.

---

# ⚖️ Comparison of Both Approaches

| Feature            | Approach 1: Two Traversals                   | Approach 2: Single Traversal                 |
| ------------------ | -------------------------------------------- | -------------------------------------------- |
| Sorting            | Yes                                          | Yes                                          |
| Traversal          | Nested loops                                 | One loop                                     |
| Merging            | Scans future intervals                       | Compares with `ans.back()`                   |
| Worst-case time    | `O(n²)`                                      | `O(n log n)` including sorting               |
| Extra answer space | `O(n)`                                       | `O(n)`                                       |
| Main idea          | Merge future intervals and skip covered ones | Merge directly into the last answer interval |

**Recommendation for interviews:** Understand both, but prefer **Approach 2**. It is simpler and more efficient.

---

### Important Condition

```cpp
intervals[i][0] > ans.back()[1]
```

This means **no overlap**.

If the current start equals the previous end, the intervals overlap according to this problem's definition.

### Pattern Recognition

* **Main pattern:** Sorting + Greedy
* **Technique:** Single traversal
* **Two Pointers?** Neither solution uses the classic two-pointer technique. Both primarily use sorting and interval merging.
* **Key operation:** `ans.back()[1] = max(ans.back()[1], intervals[i][1]);`

**Interview tip:** Whenever a problem asks you to merge overlapping intervals, think: **Sort → Compare with the last merged interval → Merge or Push.**
