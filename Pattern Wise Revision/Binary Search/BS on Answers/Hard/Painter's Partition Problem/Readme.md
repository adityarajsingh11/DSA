# 📝 Painter's Partition Problem — GFG

[The Painter's Partition Problem](https://www.geeksforgeeks.org/problems/the-painters-partition-problem1535/1)

**Pattern:** Binary Search on Answer + Greedy
**Difficulty:** Hard

## Problem Statement

You are given an array `arr[]`, where each element represents the length of a board, and an integer `k`, representing the number of available painters.

Each painter takes **1 unit of time to paint 1 unit of board length**.

Find the **minimum time required to paint all boards**, subject to these conditions:

* Each painter can paint only **contiguous boards**.
* A board cannot be divided between multiple painters.
* All painters work simultaneously, so the total time is determined by the painter who finishes last.

### Example

```text
Input:
arr = [5, 10, 30, 20, 15]
k = 3

Output:
35
```

**Explanation:**

One optimal allocation is:

| Painter   | Boards     | Total time |
| --------- | ---------- | ---------: |
| Painter 1 | `[5, 10]`  |         15 |
| Painter 2 | `[30]`     |         30 |
| Painter 3 | `[20, 15]` |         35 |

Since all painters work simultaneously, the total time is:

`max(15, 30, 35) = 35`

Therefore, the answer is **35**.

---

## Core Concept

The key is to **minimize the maximum time assigned to any painter**.

We cannot assign boards randomly because each painter must receive contiguous boards.

For example, this allocation is valid:

```text
arr = [5, 10, 30, 20, 15]
       |       |   |
       P1      P2  P3

P1: [5, 10]  → 15
P2: [30]     → 30
P3: [20, 15] → 35
```

But assigning `[5, 30]` to one painter while skipping the board `10` is invalid.

---

## Approach : Binary Search on Answer

Instead of trying every possible allocation, we binary-search the **maximum time allowed per painter**.

### Search space

Let:

* `s` = maximum board length
* `e` = sum of all board lengths
* `mid` = maximum time allowed for each painter

For the example:

```text
arr = [5, 10, 30, 20, 15]
```

The minimum possible answer is the longest board:

```text
s = max(arr) = 30
```

The maximum possible answer is the sum of all boards:

```text
e = 5 + 10 + 30 + 20 + 15 = 80
```

Therefore:

```text
Search space = [30, 80]
```

**Why?**

* The answer cannot be less than the longest board because a board cannot be split.
* The answer cannot exceed the sum of all boards because one painter can paint every board.

---

### How does `ispossible()` work?

This helper function checks whether all boards can be painted using at most `k` painters when each painter is allowed at most `mid` units of work.

We maintain two variables:

* `painterCount = 1`: initially, one painter is working.
* `boardsum = 0`: total board length assigned to the current painter.

For every board:

**Case 1: The board fits**

```cpp
if (boardsum + units[i] <= mid)
    boardsum += units[i];
```

Add the board to the current painter.

**Case 2: The board does not fit**

```cpp
else {
    painterCount++;

    if (painterCount > k)
        return false;

    boardsum = units[i];
}
```

Assign the board to a new painter.

If the required number of painters exceeds `k`, the current `mid` is not feasible.

**Important:** If `units[i] > mid`, the board itself exceeds the allowed time, so the allocation is impossible.

---

### How does binary search work?

If `mid` is feasible:

```cpp
ans = mid;
e = mid - 1;
```

The current answer works, but a smaller answer might also work. Search the left half.

If `mid` is not feasible:

```cpp
s = mid + 1;
```

The allowed time is too small, so search the right half.

---

## C++ Solution

This is your approach, with the important edge case handled correctly for the GFG problem.

```cpp
class Solution {
public:
    bool ispossible(vector<int>& units, int n, int k, long long mid) {
        int painterCount = 1;
        long long boardsum = 0;

        for (int i = 0; i < n; i++) {
            if (units[i] > mid)
                return false;

            if (boardsum + units[i] <= mid) {
                boardsum += units[i];
            }
            else {
                painterCount++;

                if (painterCount > k)
                    return false;

                boardsum = units[i];
            }
        }

        return true;
    }

    int minTime(vector<int>& units, int k) {
        int n = units.size();

        long long s = 0, e = 0;

        for (int i = 0; i < n; i++) {
            s = max(s, (long long)units[i]);
            e += units[i];
        }

        long long ans = -1;

        while (s <= e) {
            long long mid = s + (e - s) / 2;

            if (ispossible(units, n, k, mid)) {
                ans = mid;
                e = mid - 1;
            }
            else {
                s = mid + 1;
            }
        }

        return (int)ans;
    }
};
```

**Note:** Your original `if (k > n) return -1;` should be removed for this GFG problem. The problem permits more painters than boards; the extra painters simply do not need to paint a board.

---

## Dry Run

Consider:

```text
arr = [5, 10, 30, 20, 15]
k = 3
```

Initial values:

```text
s = 30
e = 80
ans = -1
```

### Iteration 1

```text
mid = 30 + (80 - 30) / 2
mid = 55
```

Allowed time per painter = `55`.

| Painter | Boards        | Total |
| ------- | ------------- | ----: |
| P1      | `[5, 10, 30]` |    45 |
| P2      | `[20, 15]`    |    35 |

Only two painters are required, which is at most three.

Therefore, `55` is feasible.

```cpp
ans = 55;
e = 54;
```

### Iteration 2

```text
mid = 30 + (54 - 30) / 2
mid = 42
```

Allowed time = `42`.

| Painter | Boards     | Total |
| ------- | ---------- | ----: |
| P1      | `[5, 10]`  |    15 |
| P2      | `[30]`     |    30 |
| P3      | `[20, 15]` |    35 |

Three painters are sufficient.

Therefore, `42` is feasible.

```cpp
ans = 42;
e = 41;
```

### Iteration 3

```text
mid = 30 + (41 - 30) / 2
mid = 35
```

Allowed time = `35`.

| Painter | Boards     | Total |
| ------- | ---------- | ----: |
| P1      | `[5, 10]`  |    15 |
| P2      | `[30]`     |    30 |
| P3      | `[20, 15]` |    35 |

Three painters are sufficient, so `35` is feasible.

```cpp
ans = 35;
e = 34;
```

### Iteration 4

```text
mid = 30 + (34 - 30) / 2
mid = 32
```

Allowed time = `32`.

The greedy allocation becomes:

```text
P1 = [5, 10] → 15
P2 = [30]    → 30
P3 = [20]    → 20
P4 = [15]    → 15
```

Four painters are required, but only three are available.

Therefore, `32` is not feasible.

```cpp
s = 33;
```

The subsequent checks for `33` and `34` are also infeasible because they still require four painters.

Eventually:

```text
s = 35
e = 34
```

Since `s > e`, binary search stops.

**Final answer: `35`**

---

## Why Does Binary Search Work?

The feasibility condition is **monotonic**.

If a maximum allowed time of `35` is sufficient, then `36`, `37`, and larger values will also be sufficient.

But if `32` is insufficient, then smaller values such as `31` and `30` will also be insufficient.

Visualize it like this:

```text
Time:        30  31  32  33  34  35  36  37 ...
Feasible:     N   N   N   N   N   Y   Y   Y ...
                                  ↑
                            Minimum answer
```

Binary search finds the **first feasible value**.

---

## Time and Space Complexity

Let `n` be the number of boards and `S` be the sum of all board lengths.

**Time Complexity: `O(n × log S)`**

* Each call to `ispossible()` takes `O(n)` time.
* Binary search performs `O(log S)` iterations.

**Auxiliary Space Complexity: `O(1)`**

Only a fixed number of variables are used; no additional array or data structure is required.


---

### *Note* : Same logic as Book Allocation Problem