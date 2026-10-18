# 📝 Aggressive Cows — GFG

[Aggressive Cows](https://www.geeksforgeeks.org/problems/aggressive-cows/1)

**Pattern:** Binary Search on Answer + Greedy
**Difficulty:** Medium

---

# Problem Statement

You are given an array `stall[]` containing the positions of stalls and an integer `k`, representing the number of cows.

You must place all `k` cows in different stalls such that the **minimum distance between any two cows is maximized**.

### Example

```cpp
stall = [1, 2, 4, 8, 9];
k = 3;
```

**Output:**

```text
3
```

**Explanation:**

We can place the three cows at positions `1`, `4`, and `8`.

```text
Position:  1   2   4   8   9
           🐄     🐄  🐄
```

Distances between the cows:

* Cow 1 and Cow 2: `4 - 1 = 3`
* Cow 2 and Cow 3: `8 - 4 = 4`
* Cow 1 and Cow 3: `8 - 1 = 7`

The minimum distance is:

`min(3, 4, 7) = 3`

Therefore, the answer is `3`.

Our goal is to maximize this minimum distance.

---

# Core Concept

We need to **maximize the minimum distance** between cows.

Instead of trying every possible arrangement, we use **Binary Search on Answer** to find the largest possible minimum distance.

For each candidate distance `mid`, we check whether it is possible to place all `k` cows while maintaining at least `mid` distance between them.

* If possible, try a larger distance.
* If impossible, try a smaller distance.

---

# Approach: Binary Search + Greedy

### Step 1: Sort the stalls

```cpp
sort(stall.begin(), stall.end());
```

Sorting is necessary because we want to place cows from left to right.

Example:

```text
stall = [1, 2, 4, 8, 9]
```

### Step 2: Define the search space

```cpp
int s = 0;
int e = maxi - mini;
```

Here:

* `s = 0`: Minimum distance to consider.
* `e = maxi - mini`: Maximum possible distance between two stalls.

For our example:

```text
mini = 1
maxi = 9

s = 0
e = 9 - 1 = 8
```

Therefore, we search for the answer in the range `[0, 8]`.

### Step 3: Check Whether a Distance Is Possible

```cpp
bool ispossible(vector<int>& stall, int k, int mid) {
    int cowcount = 1;
    int lastpos = stall[0];

    for (int i = 1; i < stall.size(); i++) {
        if (stall[i] - lastpos >= mid) {
            cowcount++;

            if (cowcount == k)
                return true;

            lastpos = stall[i];
        }
    }

    return false;
}
```

Let's understand each variable.

* **`cowcount = 1`**
  First cow is placed in the first stall.

* **`lastpos = stall[0]`**
  Stores the position of the last placed cow.

* **`stall[i] - lastpos >= mid`**
  Checks whether the current stall is at least `mid` distance away from the last cow. If yes, place another cow.

* **`cowcount == k`**
  If all cows are placed successfully, return `true`.

* **`lastpos = stall[i]`**
  Updates the position of the last placed cow.

* **`return false`**
  If all stalls are checked but fewer than `k` cows are placed, the distance `mid` is not possible.

**Example:** `stall = [1, 2, 4, 8, 9], k = 3, mid = 3`

```text
Cow 1 → Position 1
Position 2 → Skip (distance = 1)
Cow 2 → Position 4 (distance = 3)
Cow 3 → Position 8 (distance = 4)
```

All three cows are placed, so `ispossible()` returns `true`.

### Step 4: Binary Search — `if-else` Condition

```cpp
if (ispossible(stall, k, mid)) {
    ans = mid;
    s = mid + 1;
}
else {
    e = mid - 1;
}
```

**1. If `mid` is possible:**

* `ans = mid` → Store the current valid answer.
* `s = mid + 1` → **Increase the distance** because we want to maximize the minimum distance.

**2. If `mid` is not possible:**

* `e = mid - 1` → **Decrease the distance** because the current distance is too large to place all cows.

**🧠 Remember:**

* **Aggressive Cows:** Maximize the minimum distance → Possible → Search Right (`s = mid + 1`).
* **Painter's Partition:** Minimize the maximum workload → Possible → Search Left (`e = mid - 1`).


### Why Greedy?

We place each cow in the earliest available stall that satisfies the required distance.

This leaves as much space as possible for placing the remaining cows.

---

# Code


```cpp
class Solution {
public:
    bool ispossible(vector<int>& stall, int k, int mid) {
        int cowcount = 1;
        int lastpos = stall[0];

        for (int i = 1; i < stall.size(); i++) {

            if (stall[i] - lastpos >= mid) {
                cowcount++;

                if (cowcount == k) {
                    return true;
                }

                lastpos = stall[i];
            }
        }

        return false;
    }

    int aggressiveCows(vector<int>& stall, int k) {

        sort(stall.begin(), stall.end());

        int mini = stall[0];
        int maxi = stall[stall.size() - 1];

        int s = 1;
        int e = maxi - mini;
        int ans = 0;

        while (s <= e) {
            int mid = s + (e - s) / 2;

            if (ispossible(stall, k, mid)) {
                ans = mid;
                s = mid + 1;
            }
            else {
                e = mid - 1;
            }
        }

        return ans;
    }
};
```
---

# Dry Run

Input:

```text
stall = [1, 2, 4, 8, 9]
k = 3
```

Initial values:

```text
s = 1
e = 8
ans = 0
```

### Iteration 1

```text
mid = 1 + (8 - 1) / 2
mid = 4
```

Can we place three cows with a minimum distance of `4`?

| Stall position | Distance from last cow | Action      |
| -------------: | ---------------------: | ----------- |
|              1 |                      — | Place Cow 1 |
|              2 |                      1 | Skip        |
|              4 |                      3 | Skip        |
|              8 |                      7 | Place Cow 2 |
|              9 |                      1 | Skip        |

Only two cows can be placed.

Therefore, `ispossible()` returns `false`.

```cpp
e = mid - 1;
```

Now:

```text
s = 1
e = 3
```

### Iteration 2

```text
mid = 1 + (3 - 1) / 2
mid = 2
```

Check whether three cows can be placed with minimum distance `2`.

| Stall position | Distance from last cow | Action      |
| -------------: | ---------------------: | ----------- |
|              1 |                      — | Place Cow 1 |
|              2 |                      1 | Skip        |
|              4 |                      3 | Place Cow 2 |
|              8 |                      4 | Place Cow 3 |

All three cows can be placed.

Therefore, `ispossible()` returns `true`.

```cpp
ans = mid = 2;
s = mid + 1 = 2+1 = 3;
```

Now:

```text
s = 3
e = 3
ans = 2
```

### Iteration 3

```text
mid = 3 + (3 - 3) / 2
mid = 3
```

Check whether three cows can be placed with minimum distance `3`.

| Stall position | Distance from last cow | Action      |
| -------------: | ---------------------: | ----------- |
|              1 |                      — | Place Cow 1 |
|              2 |                      1 | Skip        |
|              4 |                      3 | Place Cow 2 |
|              8 |                      4 | Place Cow 3 |

All three cows can be placed.

Therefore, `ispossible()` returns `true`.

```cpp
ans = 3;
s = mid + 1;
```

Now:

```text
s = 4
e = 3
```

Since `s > e`, the loop terminates.

**Final Answer: `3`**

---

## Binary Search Dry Run Summary

| `mid` | Possible? | `ans` | Next action       |
| ----: | --------- | ----: | ----------------- |
|     4 | No        |     0 | Decrease distance |
|     2 | Yes       |     2 | Increase distance |
|     3 | Yes       |     3 | Increase distance |

The maximum possible minimum distance is **3**.

---

## Why Does Binary Search Work?

The feasibility condition is monotonic.

If a minimum distance of `3` is possible, then distances of `2` and `1` are also possible.

However, if a minimum distance of `4` is impossible, any larger distance will also be impossible.

```text
Distance:  1   2   3   4   5   6   7   8
Possible:  Y   Y   Y   N   N   N   N   N
                   ↑
             Maximum answer
```

We use binary search to find the **last feasible distance**.

---

## Time and Space Complexity

Let:

* `n` = number of stalls.
* `D = max(stall) - min(stall)`.

**Time Complexity: `O(n log n + n log D)`**

* Sorting: `O(n log n)`.
* Binary search: `O(log D)` iterations.
* Each feasibility check: `O(n)`.

**Auxiliary Space Complexity: `O(1)`** for the checking logic and binary search, excluding the internal space used by sorting.

