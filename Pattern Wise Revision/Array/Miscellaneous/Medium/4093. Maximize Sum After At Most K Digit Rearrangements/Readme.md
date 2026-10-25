# 📝 LeetCode 4093 — Maximize Sum After At Most K Digit Rearrangements

### LeetCode Link

[4093. Maximize Sum After At Most K Digit Rearrangements](https://leetcode.com/problems/maximize-sum-after-at-most-k-digit-rearrangements/)

### GFG Link

No exact GFG equivalent identified.

---

# Problem Statement

You are given an integer array `nums` of length `n` and an integer `k`.

In one operation, you can choose any element and rearrange its decimal digits in any order to form a new integer.

Return the **maximum possible sum of the array after performing at most `k` operations**.

### Example

```text
Input: nums = [102, 90, 14], k = 2

Output: 341
```

Explanation:

```text
102 → 210
90  → 90
14  → 41
```

New array:

```text
[210, 90, 41]
```

Sum:

```text
210 + 90 + 41 = 341
```

---

# Core Concept ⭐

**Greedy + Sorting + Digit Manipulation**

The main idea is to maximize the sum by choosing the `k` rearrangements that provide the greatest increases.

For each number:

1. Sort its digits in descending order to obtain the maximum possible number.
2. Calculate the gain: `newNum - nums[i]`.
3. Sort all gains in descending order.
4. Add the largest `k` gains to the original sum.

### Example

```text
Original number = 123
Rearranged      = 321

Gain = 321 - 123 = 198
```

The gain tells us how much the total sum increases if we rearrange that number.

---

# C++ Solution

```cpp
class Solution {
public:
    long long maximizeSum(vector<int>& nums, int k) {
        long long sum = 0;
        vector<int> gain;

        for (int i = 0; i < nums.size(); i++) {
            sum += nums[i];

            string s = to_string(nums[i]);

            sort(s.begin(), s.end(), greater<char>());

            int newNum = stoi(s);

            gain.push_back(newNum - nums[i]);
        }

        sort(gain.begin(), gain.end(), greater<int>());

        for (int i = 0; i < k; i++) {
            sum += gain[i];
        }

        return sum;
    }
};
```

---

# Code Explanation

### Calculate the Original Sum

```cpp
long long sum = 0;
vector<int> gain;
```

* `sum` stores the original array sum.
* `gain` stores the increase possible from rearranging each number.

We use `long long` for the sum because the total can exceed the range of `int`.

### Rearrange the Digits

```cpp
string s = to_string(nums[i]);

sort(s.begin(), s.end(), greater<char>());
```

First, convert the number into a string. Then sort its digits in descending order.

Example:

```text
"123" → "321"
"102" → "210"
"14"  → "41"
```

### Calculate the Gain

```cpp
int newNum = stoi(s);

gain.push_back(newNum - nums[i]);
```

`stoi(s)` converts the rearranged string back into an integer.

Then we calculate how much the number increases.

Example:

```text
Original = 102
New      = 210

Gain = 210 - 102 = 108
```

### Sort the Gains

```cpp
sort(gain.begin(), gain.end(), greater<int>());
```

This places the largest gain first so that we can select the most beneficial operations.

### Add the Largest `k` Gains

```cpp
for (int i = 0; i < k; i++) {
    sum += gain[i];
}
```

We add the largest `k` gains to the original sum.

---

# Dry Run

Input:

```text
nums = [102, 90, 14]
k = 2
```

## First Loop — Calculate Sum and Gains

Initially:

```text
sum = 0
gain = []
```

### Iteration 1

```text
i = 0
nums[0] = 102
```

Original sum:

```text
sum = 0 + 102 = 102
```

Rearrange digits:

```text
"102" → "210"
```

Calculate gain:

```text
gain = 210 - 102 = 108
```

Now:

```text
sum = 102
gain = [108]
```

### Iteration 2

```text
i = 1
nums[1] = 90
```

Original sum:

```text
sum = 102 + 90 = 192
```

Rearrange digits:

```text
"90" → "90"
```

Calculate gain:

```text
gain = 90 - 90 = 0
```

Now:

```text
sum = 192
gain = [108, 0]
```

### Iteration 3

```text
i = 2
nums[2] = 14
```

Original sum:

```text
sum = 192 + 14 = 206
```

Rearrange digits:

```text
"14" → "41"
```

Calculate gain:

```text
gain = 41 - 14 = 27
```

Now:

```text
sum = 206
gain = [108, 0, 27]
```

## Second Step — Sort the Gains

Code:

```cpp
sort(gain.begin(), gain.end(), greater<int>());
```

Before sorting:

```text
[108, 0, 27]
```

After sorting:

```text
[108, 27, 0]
```

## Third Step — Add the Largest `k` Gains

Given:

```text
k = 2
sum = 206
gain = [108, 27, 0]
```

### Iteration 1

```text
i = 0

sum = sum + gain[0]
    = 206 + 108
    = 314
```

### Iteration 2

```text
i = 1

sum = sum + gain[1]
    = 314 + 27
    = 341
```

The loop ends because `i = 2` is not less than `k = 2`.

### Final Output

```text
341
```

---

# Why Does the Greedy Approach Work?

Each operation affects only one array element.

For every element, we calculate its maximum possible improvement. Since we can choose any `k` elements, selecting the `k` largest gains maximizes the total increase.

If a number's gain is zero, rearranging it does not improve the sum. Because the problem allows **at most** `k` operations, we do not need to perform operations that provide no benefit.

---

# Time Complexity

Let:

* `n` = number of elements.
* `d` = maximum number of digits in any element.

**Time Complexity:** `O(n log n + nd log d)`

* Rearranging each number's digits: `O(d log d)` per number.
* Sorting all gains: `O(n log n)`.
* Adding the largest `k` gains: `O(k)`.

**Auxiliary Space Complexity:** `O(n + d)` for the gain vector and temporary digit string.

---

# Pattern Recognition 🎯

**Main Pattern: Greedy + Sorting**

Recognize this pattern when:

* You can perform a limited number of operations.
* Each operation gives a different increase.
* You want to maximize the final sum.

### Quick Revision Notes

```text
1. Calculate the original sum.
2. Sort each number's digits in descending order.
3. Calculate gain = newNum - originalNum.
4. Sort all gains in descending order.
5. Add the largest k gains to the original sum.
```
