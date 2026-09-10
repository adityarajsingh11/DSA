# 📝 LeetCode 454 - 4Sum II

### LeetCode Link

[4Sum II](https://leetcode.com/problems/4sum-ii/)

### GFG Link

**No exact GFG equivalent found.**

---

# Problem Statement

Given four integer arrays `nums1`, `nums2`, `nums3`, and `nums4`, each of length `n`, find the **number of tuples**:

```text
(i, j, k, l)

0 <= i, j, k, l < n
```

such that:

```text
nums1[i] + nums2[j] + nums3[k] + nums4[l] = 0
```

Every different combination of indices is counted separately.

### Example

```text
nums1 = [1, 2]
nums2 = [-2, -1]
nums3 = [-1, 2]
nums4 = [0, 2]
```

One valid combination is:

```text
1 + (-1) + (-2) + 2 = 0
```

The task is to count **all such combinations**.

---

# ⭐ Core Concept

The main trick is to divide the equation into two parts.

Original:

```text
A + B + C + D = 0
```

Move `C + D` to the other side:

```text
A + B = -(C + D)
```

So we create two pair-sum arrays:

```text
A + B
   ↓
sum1

C + D
   ↓
sum2
```

Then find pairs where:

```text
sum1 + sum2 = 0
```

---

# Two-Pointer Pattern

Since you wanted to solve it using **Two Pointers**, our flow is:

```text
A + B
  ↓
Generate all pair sums
  ↓
Sort

C + D
  ↓
Generate all pair sums
  ↓
Sort

        ↓

Two Pointers
        ↓
sum1[left] + sum2[right]
        ↓
       0 ?
```

### Pointer movement

If:

```text
sum1[left] + sum2[right] < 0
```

sum is too small → increase `sum1`:

```text
left++
```

If:

```text
sum1[left] + sum2[right] > 0
```

sum is too large → decrease `sum2`:

```text
right--
```

If:

```text
sum1[left] + sum2[right] == 0
```

valid combination found → count it.

---

# Code

```cpp
class Solution {
public:
    int fourSumCount(vector<int>& nums1,vector<int>& nums2,vector<int>& nums3,vector<int>& nums4) {

        int n = nums1.size();

        vector<int> sum1;
        vector<int> sum2;

        // A + B
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                sum1.push_back(nums1[i] + nums2[j]);
            }
        }

        // C + D
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                sum2.push_back(nums3[i] + nums4[j]);
            }
        }

        // Sort both pair-sum arrays
        sort(sum1.begin(), sum1.end());
        sort(sum2.begin(), sum2.end());

        int left = 0;
        int right = sum2.size() - 1;

        long long count = 0;

        while(left < sum1.size() && right >= 0) {

            long long sum =
                (long long)sum1[left] + sum2[right];

            if(sum < 0) {
                left++;
            }

            else if(sum > 0) {
                right--;
            }

            else {

                // Count same values in sum1
                long long leftCount = 1;

                while(left + 1 < sum1.size() &&
                      sum1[left] == sum1[left + 1]) {

                    leftCount++;
                    left++;
                }

                // Count same values in sum2
                long long rightCount = 1;

                while(right - 1 >= 0 &&
                      sum2[right] == sum2[right - 1]) {

                    rightCount++;
                    right--;
                }

                count += leftCount * rightCount;

                left++;
                right--;
            }
        }

        return count;
    }
};
```

---

# Code Explanation

## 1. Create `sum1` and `sum2`

```cpp
vector<int> sum1;
vector<int> sum2;
```

`sum1` will contain:

```text
nums1[i] + nums2[j]
```

`sum2` will contain:

```text
nums3[i] + nums4[j]
```

---

## 2. Generate `nums1 + nums2`

```cpp
for(int i = 0; i < n; i++) {
    for(int j = 0; j < n; j++) {
        sum1.push_back(nums1[i] + nums2[j]);
    }
}
```

For:

```text
nums1 = [1, 2]
nums2 = [-2, -1]
```

we get:

```text
1 + (-2) = -1
1 + (-1) = 0

2 + (-2) = 0
2 + (-1) = 1
```

Therefore:

```text
sum1 = [-1, 0, 0, 1]
```

---

## 3. Generate `nums3 + nums4`

```cpp
for(int i = 0; i < n; i++) {
    for(int j = 0; j < n; j++) {
        sum2.push_back(nums3[i] + nums4[j]);
    }
}
```

For:

```text
nums3 = [-1, 2]
nums4 = [0, 2]
```

we get:

```text
-1 + 0 = -1
-1 + 2 = 1

2 + 0 = 2
2 + 2 = 4
```

Therefore:

```text
sum2 = [-1, 1, 2, 4]
```

---

# 4. Sort Both Arrays

```cpp
sort(sum1.begin(), sum1.end());
sort(sum2.begin(), sum2.end());
```

In our example they are already sorted:

```text
sum1 = [-1, 0, 0, 1]

sum2 = [-1, 1, 2, 4]
```

Sorting allows us to use two pointers.

---

# 5. Initialize Pointers

```cpp
int left = 0;
int right = sum2.size() - 1;
```

Diagram:

```text
sum1                         sum2
 ↓                            ↓
[-1, 0, 0, 1]             [-1, 1, 2, 4]
 ↑                               ↑
left                           right
```

We start:

```text
left → smallest sum1
right → largest sum2
```

---

# 6. Calculate Sum

```cpp
long long sum =
    (long long)sum1[left] + sum2[right];
```

We need:

```text
sum1[left] + sum2[right] = 0
```

---

# 7. If Sum < 0

```cpp
if(sum < 0)
    left++;
```

Example:

```text
sum1[left] = -1
sum2[right] = 2
```

Then:

```text
-1 + 2 = 1
```

This is actually `> 0`, so we'd move `right`.

If instead:

```text
-1 + (-1) = -2
```

then sum is too small.

Because `sum1` is sorted, moving `left` forward gives a larger value.

```text
left++
```

---

# 8. If Sum > 0

```cpp
else if(sum > 0)
    right--;
```

Sum is too large.

We need a smaller value, so move `right` backward.

---

# 9. If Sum == 0 ⭐

```cpp
else {
```

We found:

```text
sum1[left] + sum2[right] = 0
```

Therefore:

```text
nums1[i] + nums2[j] + nums3[k] + nums4[l] = 0
```

Now we need to count **all duplicate pair sums**.

---

# ⭐ Duplicate Counting

Suppose:

```text
sum1 = [0,-1 ,-1, 1]
```

There are:

```text
2 negative 1
```

And suppose:

```text
sum2 = [1, 1, 2, 4]
```

There are:

```text
2 positive ones
```

If:

```text
(-1) + (1) = 0
```

then every `-1` can combine with every `1`.

Therefore:

```text
2 × 2 = 4
```

valid combinations.

That's why we calculate:

```cpp
count += leftCount * rightCount;
```

---

# Dry Run


Given:

```text
nums1 = [1, 2]
nums2 = [-2, -1]
nums3 = [-1, 2]
nums4 = [0, 2]
```

### Step 1: Create Pair Sums

`nums1 + nums2`:

```text
1 + (-2) = -1
1 + (-1) =  0
2 + (-2) =  0
2 + (-1) =  1

sum1 = [-1, 0, 0, 1]
```

`nums3 + nums4`:

```text
-1 + 0 = -1
-1 + 2 =  1
 2 + 0 =  2
 2 + 2 =  4

sum2 = [-1, 1, 2, 4]
```

Now we need:

```text
sum1[left] + sum2[right] = 0
```

### Step 2: Two Pointer

Initially:

```text
sum1 = [-1, 0, 0, 1]
         ↑
       left

sum2 = [-1, 1, 2, 4]
                  ↑
                right
```

| `sum1[left]` | `sum2[right]` |   Sum | Action              |
| -----------: | ------------: | ----: | ------------------- |
|           -1 |             4 |     3 | Sum > 0 → `right--` |
|           -1 |             2 |     1 | Sum > 0 → `right--` |
|           -1 |             1 | **0** | Valid → `count = 1` |
|            0 |            -1 |    -1 | Sum < 0 → `left++`  |
|            0 |            -1 |    -1 | Sum < 0 → `left++`  |
|            1 |            -1 | **0** | Valid → `count = 2` |

### Step 3: Valid Tuples

First match:

```text
sum1 = -1
→ nums1[0] + nums2[0] = 1 + (-2)

sum2 = 1
→ nums3[0] + nums4[1] = (-1) + 2

1 + (-2) + (-1) + 2 = 0
→ (0,0,0,1)
```

Second match:

```text
sum1 = 1
→ nums1[1] + nums2[1] = 2 + (-1)

sum2 = -1
→ nums3[0] + nums4[0] = (-1) + 0

2 + (-1) + (-1) + 0 = 0
→ (1,1,0,0)
```

Therefore:

```text
count = 2
```

**Output: `2`**


---

# 🔥 Most Important Understanding

We are **not directly applying two pointers to the four original arrays**.

Instead:

```text
nums1 + nums2
       ↓
    sum1

nums3 + nums4
       ↓
    sum2

sum1 + sum2 = 0
       ↓
   Two Pointers
```

This is the key idea of the solution.

---

# Why This Is Different From LeetCode 18 - 4Sum

### LeetCode 18

One array:

```text
nums = [...]
```

We select:

```text
i, j, left, right
```

Pattern:

```text
2 loops + 2 pointers
```

Complexity:

```text
O(n³)
```

---

### LeetCode 454

Four arrays:

```text
A
B
C
D
```

We divide:

```text
A + B
C + D
```

Then match:

```text
(A+B) + (C+D) = 0
```

Pattern:

```text
Pair Sum + Sorting + Two Pointers
```

---

# Why `long long` for `count`?

The number of valid tuples can become very large.

So:

```cpp
long long count = 0;
```

is safer than:

```cpp
int count = 0;
```

Similarly:

```cpp
long long sum
```

is used for safe addition.

---

# Complexity

There are `n²` pair sums in each array.

### Creating pair sums

```text
O(n²)
```

### Sorting

Two arrays of size `n²`:

```text
O(n² log(n²))
= O(n² log n)
```

### Two pointers

```text
O(n²)
```

### Overall

```text
Time Complexity: O(n² log n)
Space Complexity: O(n²)
```

---

# ⭐ Better Approach for Interviews

Although the **Two Pointer solution works**, the standard optimal solution uses a **HashMap**.

```text
A + B
 ↓
frequency map

C + D
 ↓
find -(C+D)
```

Complexity:

```text
Time  : O(n²)
Space : O(n²)
```

So remember:

```text
454 4Sum II

Two Pointer:
Pair sums → Sort → Two Pointers
O(n² log n)

Best:
Pair sums → HashMap
O(n²)
```
