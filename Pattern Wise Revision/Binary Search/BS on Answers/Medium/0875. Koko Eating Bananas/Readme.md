# 📝 LeetCode 875 — Koko Eating Bananas

#### Leetcode Link
[LeetCode 875 - Koko Eating Bananas](https://leetcode.com/problems/koko-eating-bananas/) 

#### GFG Link
[GFG — Koko Eating Bananas](https://www.geeksforgeeks.org/problems/koko-eating-bananas/1)



# Problem Statement

Koko has `n` piles of bananas. The array `piles[]` represents the number of bananas in each pile.

She has `h` hours to eat all the bananas.

* Koko chooses an eating speed `k` (bananas per hour).
* In each hour, she eats from only one pile.
* If a pile has fewer bananas than her speed, she eats the entire pile.
* She must finish all piles within `h` hours.

**Find the minimum eating speed required to finish all the bananas within `h` hours.**

### Example

```cpp
piles = [3, 6, 7, 11];
h = 8;
```

**Output:**

```text
4
```

**Explanation:**

If Koko eats `4` bananas per hour:

| Pile      | Bananas | Hours required |
| --------- | ------: | -------------: |
| Pile 1    |       3 |              1 |
| Pile 2    |       6 |              2 | 
| Pile 3    |       7 |              2 |
| Pile 4    |      11 |              3 |
| **Total** |         |    **8 hours** |

Therefore, the minimum eating speed is `4`.

---

# Approach: Binary Search on Answer

We need to find the **minimum speed** that allows Koko to finish all the piles within `h` hours.

Instead of checking every possible speed, we use binary search.

### Search Space

```cpp
int start = 0, end = 0, mid;
```

* `start`: Minimum speed we will consider.
* `end`: Maximum pile size, because at this speed Koko can finish any pile in one hour.
* `mid`: Current speed being tested.

Your code calculates the initial search range as follows:

```cpp
long long sum = 0;

for (int i = 0; i < n; i++) {
    sum += piles[i];
    end = max(end, piles[i]);
}

start = sum / h;

if (!start)
    start = 1;
```

* `sum` stores the total number of bananas.
* `end` stores the largest pile size.
* `start = sum / h` gives a lower bound for the speed.
* If `start` becomes `0`, we set it to `1`, because eating speed must be positive.

**Note:** This lower bound works when `h >= n`, as in the standard LeetCode constraints. For a more general implementation, `start = 1` is simpler and safer.

### Calculate the Hours Required

For each pile, we calculate how many hours Koko needs at speed `mid`.

```cpp
total_time += piles[i] / mid;

if (piles[i] % mid)
    total_time++;
```

This calculates the ceiling of `piles[i] / mid`.

**Formula:**

```text
Hours required = ceil(pile / speed)
```

For example, if a pile has `11` bananas and speed is `4`:

```text
11 / 4 = 2
Remainder = 3

Hours = 2 + 1 = 3
```

The extra hour is needed to eat the remaining bananas.

### Update Binary Search

```cpp
if (total_time > h) {
    start = mid + 1;
}
else {
    ans = mid;
    end = mid - 1;
}
```

**Case 1: `total_time > h`**

Koko cannot finish within the available hours.

Increase the speed:

```cpp
start = mid + 1;
```

**Case 2: `total_time <= h`**

The current speed is sufficient.

Save the answer and try a smaller speed:

```cpp
ans = mid;
end = mid - 1;
```

We search left because we want the **minimum valid speed**.

---

# Code

This follows your approach, with the lower bound simplified to `1` and `ans` initialized safely.

```cpp
class Solution {
public:
    int minEatingSpeed(vector<int>& piles, int h) {
        int n = piles.size();
        int start = 1, end = 0;

        for (int i = 0; i < n; i++) {
            end = max(end, piles[i]);
        }

        int ans = end;

        while (start <= end) {
            int mid = start + (end - start) / 2;
            long long total_time = 0;

            for (int i = 0; i < n; i++) {
                total_time += piles[i] / mid;

                if (piles[i] % mid)
                    total_time++;
            }

            if (total_time > h) {
                start = mid + 1;
            }
            else {
                ans = mid;
                end = mid - 1;
            }
        }

        return ans;
    }
};
```

---

# Dry Run

Let's dry-run your approach using the example:

```cpp
piles = [3, 6, 7, 11];
h = 8;
```

### Initial Values

```text
end = max(3, 6, 7, 11) = 11

sum = 3 + 6 + 7 + 11 = 27

start = sum / h = 27 / 8 = 3

ans = initially uninitialized in your code
```

For this dry run, we will use `ans = -1` initially to make the updates clear.

Initial search range:

```text
start = 3
end = 11
```

### Iteration 1

Calculate `mid`:

```text
mid = start + (end - start) / 2
mid = 3 + (11 - 3) / 2
mid = 7
```

Koko eats at a speed of `7` bananas per hour.

Calculate the hours for each pile:

| Pile | Calculation          | Hours |
| ---- | -------------------- | ----: |
| 3    | `3 / 7` → remainder  |     1 |
| 6    | `6 / 7` → remainder  |     1 |
| 7    | `7 / 7`              |     1 |
| 11   | `11 / 7` → remainder |     2 |

```text
total_time = 1 + 1 + 1 + 2 = 5
```

Compare:

```text
total_time = 5
h = 8

5 <= 8 → Possible
```

Save the answer and search for a smaller speed.

```cpp
ans = 7;
end = mid - 1;  // 6
```

New range:

```text
start = 3
end = 6
```

### Iteration 2

```text
mid = 3 + (6 - 3) / 2
mid = 4
```

Calculate the hours:

| Pile | Calculation          | Hours |
| ---- | -------------------- | ----: |
| 3    | `3 / 4` → remainder  |     1 |
| 6    | `6 / 4` → remainder  |     2 |
| 7    | `7 / 4` → remainder  |     2 |
| 11   | `11 / 4` → remainder |     3 |

```text
total_time = 1 + 2 + 2 + 3 = 8
```

Compare:

```text
total_time = 8
h = 8

8 <= 8 → Possible
```

Save the answer and search left.

```cpp
ans = 4;
end = mid - 1;  // 3
```

New range:

```text
start = 3
end = 3
```

### Iteration 3

```text
mid = 3 + (3 - 3) / 2
mid = 3
```

Calculate the hours:

| Pile | Calculation          | Hours |
| ---- | -------------------- | ----: |
| 3    | `3 / 3`              |     1 |
| 6    | `6 / 3`              |     2 |
| 7    | `7 / 3` → remainder  |     3 |
| 11   | `11 / 3` → remainder |     4 |

```text
total_time = 1 + 2 + 3 + 4 = 10
```

Compare:

```text
total_time = 10
h = 8

10 > 8 → Not possible
```

The speed is too slow, so increase it.

```cpp
start = mid + 1;  // 4
```

Now:

```text
start = 4
end = 3
```

Since `start > end`, binary search stops.

**Final Answer: `4`**

---

## Binary Search Dry Run Summary

| Iteration | `start` | `end` | `mid` | `total_time` | Decision                    |
| --------- | ------: | ----: | ----: | -----------: | --------------------------- |
| 1         |       3 |    11 |     7 |            5 | Possible → Search left      |
| 2         |       3 |     6 |     4 |            8 | Possible → Search left      |
| 3         |       3 |     3 |     3 |           10 | Not possible → Search right |

**Answer = `4`**

---

## Why Does Binary Search Work?

The feasibility condition is monotonic:

* If speed `4` works, speeds `5`, `6`, `7`, etc. will also work.
* If speed `3` does not work, any smaller speed will also fail.

```text
Speed:      1   2   3   4   5   6   7 ...
Possible:   ❌  ❌  ❌  ✅  ✅  ✅  ✅ ...
                         ↑
                  Minimum valid speed
```

Binary search finds the **first speed that works**.

---

## Time and Space Complexity

Let:

* `n` = number of piles.
* `M` = maximum pile size.

**Time Complexity: `O(n log M)`**

* Binary search performs `O(log M)` iterations.
* Each iteration checks all `n` piles.

**Auxiliary Space Complexity: `O(1)`**

Only a fixed number of variables are used.
