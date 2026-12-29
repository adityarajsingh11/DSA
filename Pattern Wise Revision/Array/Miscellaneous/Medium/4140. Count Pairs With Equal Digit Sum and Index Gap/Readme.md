# 📝 LeetCode 4140 – Count Pairs With Equal Digit Sum and Index Gap

**Pattern:** Hashing + Frequency Counting + Digit Manipulation

### Leetcode Link

- **LeetCode:** [4140. Count Pairs With Equal Digit Sum and Index Gap](https://leetcode.com/problems/count-pairs-with-equal-digit-sum-and-index-gap/?utm_source=chatgpt.com)

### GFG Link
- **GFG:** No exact equivalent problem found.

---

# Problem Statement

You are given:
- An integer array `nums`.
- An integer `d`.

You have to count the number of valid pairs `(i, j)` satisfying **both conditions**:

**Condition 1:**

The digit sum of both elements must be equal.

```cpp
digitSum(nums[i]) == digitSum(nums[j])
```

**Condition 2:**

The difference between their indices must be at least `d`.

```cpp
j - i >= d
```

Return the total number of valid pairs.

### Example 1

```cpp
nums = [12, 21, 30, 3]
d = 1
```

First, calculate the digit sum:

| Index | Number | Digit Sum |
|---|---:|---:|
| 0 | 12 | 3 |
| 1 | 21 | 3 |
| 2 | 30 | 3 |
| 3 | 3 | 3 |

Now all elements have the same digit sum.

Valid pairs:

```text
(0,1)
(0,2)
(0,3)
(1,2)
(1,3)
(2,3)
```

Total pairs = **6**

**Output:**
```text
6
```

### Example 2

```cpp
nums = [13, 23, 5, 31]
d = 2
```

Digit sums:

```text
Index:     0   1   2   3
nums:     13  23   5  31
DigitSum:  4   5   5   4
```

Check the pairs:

| Pair | Digit Sum Equal? | Index Difference | Valid? |
|---|---|---:|---|
| (0,1) | No | 1 | No |
| (0,2) | No | 2 | No |
| (0,3) | Yes | 3 | Yes |
| (1,2) | Yes | 1 | No |
| (1,3) | No | 2 | No |
| (2,3) | No | 1 | No |

Only `(0,3)` is valid.

**Output:**
```text
1
```

---

# Core Concept ⭐

We have two approaches:

| Approach | Technique |
|---|---|
| Approach 1 | Brute Force – Nested Loops |
| Approach 2 | Optimized – Hashing + Frequency Counting |

The main optimization is:

Instead of checking every possible pair, we maintain the frequency of digit sums using an `unordered_map`.

---

# Approach 1 – Brute Force

### Intuition

In brute force, we check every possible pair `(i, j)`.

For every pair:

1. Check whether `j - i >= d`.
2. Calculate the digit sum of `nums[i]`.
3. Calculate the digit sum of `nums[j]`.
4. If both conditions are satisfied, increment `ans`.

### C++ Code

```cpp
class Solution {
public:

    // Calculate sum of digits
    int digitSum(int n) {

        int sum = 0;

        while (n > 0) {
            sum += n % 10;
            n = n / 10;
        }

        return sum;
    }

    long long countPairs(vector<int>& nums, int d) {

        int n = nums.size();

        long long ans = 0;

        for (int i = 0; i < n; i++) {

            for (int j = i + 1; j < n; j++) {

                if (j - i >= d &&
                    digitSum(nums[i]) == digitSum(nums[j])) {

                    ans++;
                }
            }
        }

        return ans;
    }
};
```

### Code Explanation

**1. Digit Sum Function**

```cpp
int digitSum(int n) {

    int sum = 0;

    while (n > 0) {
        sum += n % 10;
        n = n / 10;
    }

    return sum;
}
```

This function calculates the sum of digits.

Example:

```text
n = 123

sum = 0

123 % 10 = 3  → sum = 3
12 % 10  = 2  → sum = 5
1 % 10   = 1  → sum = 6

Return 6
```

**2. Nested Loops**

```cpp
for (int i = 0; i < n; i++) {

    for (int j = i + 1; j < n; j++) {
```

These loops generate every possible pair.

For example, if:

```text
nums = [12, 21, 30, 3]
```

Pairs generated:

```text
(0,1)
(0,2)
(0,3)
(1,2)
(1,3)
(2,3)
```

**3. Check Both Conditions**

```cpp
if (j - i >= d &&
    digitSum(nums[i]) == digitSum(nums[j])) {

    ans++;
}
```

- `j - i >= d` checks the index gap.
- `digitSum(nums[i]) == digitSum(nums[j])` checks whether digit sums are equal.
- If both are true, increase `ans`.

### Complexity Analysis

Let:
- `n` = Number of elements.
- `D` = Maximum number of digits in an element.

| Complexity | Value |
|---|---|
| Time | O(n² × D) |
| Space | O(1) |

**Problem:** We repeatedly calculate digit sums and check every possible pair. This is inefficient for large arrays.

The constraints allow `n` up to `10⁵`, so brute force can give TLE. [LeetCode](https://leetcode.com/problems/count-pairs-with-equal-digit-sum-and-index-gap/?utm_source=chatgpt.com)

---

# Approach 2 – Optimized (Hashing + Frequency Counting) ⭐

This is the most important approach in this problem.

### Core Intuition

Think about this:

Suppose the current index is `j`.

We need to find previous indices `i` satisfying:

```cpp
j - i >= d
```

Rearrange the condition:

```cpp
i <= j - d
```

This is the most important observation.

It means we don't need to check every previous index.

We only need to maintain the frequency of digit sums of eligible previous elements.

For this, we use:

```cpp
unordered_map<int, int> mp;
```

### What will the Hash Map Store?

```cpp
unordered_map<int, int> mp;
```

| Part | Meaning |
|---|---|
| Key | Digit Sum |
| Value | Frequency of that digit sum |

Example:

```cpp
nums = [12, 21, 30, 3]
```

All digit sums are `3`.

Suppose three eligible elements have already been inserted.

Then:

```text
mp = {
    3 : 3
}
```

Meaning:

There are 3 eligible previous elements whose digit sum is 3.

If the current element also has digit sum 3, we can directly add 3 to our answer.

**We don't need to compare these elements individually!**

---

# Optimized C++ Code

```cpp
class Solution {
public:

    int digitSum(int n) {

        int sum = 0;

        while (n > 0) {
            sum += n % 10;
            n = n / 10;
        }

        return sum;
    }

    long long countPairs(vector<int>& nums, int d) {

        int n = nums.size();

        unordered_map<int, int> mp;

        long long ans = 0;

        for (int j = d; j < n; j++) {

            // Add eligible previous index
            int i = j - d;

            mp[digitSum(nums[i])]++;

            // Count previous elements with same digit sum
            int sum = digitSum(nums[j]);

            ans += mp[sum];
        }

        return ans;
    }
};
```

---

# Optimized Code Explanation

Let's understand every important line.

### Step 1: Create Hash Map

```cpp
unordered_map<int, int> mp;
```

We use a Hash Map to store:

```text
Digit Sum → Frequency
```

Example:

```text
mp = {
    3 : 2,
    4 : 1,
    5 : 3
}
```

Meaning:
- Digit sum 3 appeared 2 times.
- Digit sum 4 appeared 1 time.
- Digit sum 5 appeared 3 times.

These frequencies represent only the eligible previous indices.

### Step 2: Initialize Answer

```cpp
long long ans = 0;
```

Stores the total number of valid pairs.

We use `long long` because the number of pairs can be very large.

For example, with 100,000 elements, the number of possible pairs can exceed the range of `int`.

### Step 3: Start the Loop From `d`

```cpp
for (int j = d; j < n; j++)
```

Why start from `d` instead of `0`?

Because the condition is:

```cpp
j - i >= d
```

For `j < d`, no previous index can satisfy this condition.

Therefore, we start from `j = d`.

### Step 4: Find the Eligible Previous Index

```cpp
int i = j - d;
```

This line finds the newly eligible index.

Remember:

```text
i <= j - d
```

As `j` moves forward, one new index becomes eligible at every iteration.

For example, if `d = 2`:

| Current j | Newly Eligible i = j-d |
|---:|---:|
| 2 | 0 |
| 3 | 1 |
| 4 | 2 |
| 5 | 3 |

Notice that previously eligible indices remain eligible.

That's why we keep their frequencies in the map.

### Step 5: Insert Digit Sum Into Map

```cpp
mp[digitSum(nums[i])]++;
```

This is a very important line.

It:
1. Takes the element at index `i`.
2. Calculates its digit sum.
3. Inserts that digit sum into the map.
4. Increases its frequency by 1.

Example:

```cpp
nums = [13, 23, 5, 31]
d = 2
```

When `j = 2`:

```cpp
i = 2 - 2 = 0;
```

Now:

```cpp
mp[digitSum(nums[0])]++;
```

Since `nums[0] = 13`:

```text
digitSum(13) = 4

mp = {4 : 1}
```

### Step 6: Calculate Current Element's Digit Sum

```cpp
int sum = digitSum(nums[j]);
```

We calculate the digit sum of the current element.

For example:

```cpp
j = 2

nums[2] = 5

sum = 5
```

### Step 7: Count Matching Previous Elements

```cpp
ans += mp[sum];
```

This is the most important optimization!

It checks how many eligible previous elements have the same digit sum as the current element.

Suppose:

```text
mp = {
    3 : 4,
    5 : 2
}
```

And:

```cpp
sum = 3;
```

Then:

```cpp
ans += mp[3];
```

We add `4` to our answer because four eligible previous elements have the same digit sum.

**No nested loop is required!**

---

# Detailed Dry Run – Optimized Approach

Let's take Example 1.

```cpp
nums = [12, 21, 30, 3]
d = 1
```

Digit sums:

```text
Index:      0    1    2    3
nums:      12   21   30    3
DigitSum:   3    3    3    3
```

Initially:

```cpp
mp = {};
ans = 0;
```

### Iteration 1: j = 1

```cpp
int i = j - d;
i = 1 - 1 = 0;
```

Insert digit sum of index 0:

```cpp
mp[digitSum(12)]++;
```

Now:

```text
mp = {3 : 1}
```

Calculate current digit sum:

```cpp
sum = digitSum(21) = 3;
```

Update answer:

```cpp
ans += mp[3];

ans = 0 + 1 = 1;
```

We found one valid pair:

```text
(0,1)
```

### Iteration 2: j = 2

```cpp
i = j - d;
i = 2 - 1 = 1;
```

Insert digit sum of index 1:

```cpp
mp[digitSum(21)]++;
```

Now:

```text
mp = {3 : 2}
```

Current digit sum:

```cpp
sum = digitSum(30) = 3;
```

Update answer:

```cpp
ans += mp[3];

ans = 1 + 2 = 3;
```

New valid pairs:

```text
(0,2)
(1,2)
```

### Iteration 3: j = 3

```cpp
i = j - d;
i = 3 - 1 = 2;
```

Insert digit sum of index 2:

```cpp
mp[digitSum(30)]++;
```

Now:

```text
mp = {3 : 3}
```

Current digit sum:

```cpp
sum = digitSum(3) = 3;
```

Update answer:

```cpp
ans += mp[3];

ans = 3 + 3 = 6;
```

New valid pairs:

```text
(0,3)
(1,3)
(2,3)
```

### Final Dry Run Table

| j | i = j-d | Inserted Digit Sum | Current Digit Sum | mp[3] | ans |
|---:|---:|---:|---:|---:|---:|
| 1 | 0 | 3 | 3 | 1 | 1 |
| 2 | 1 | 3 | 3 | 2 | 3 |
| 3 | 2 | 3 | 3 | 3 | 6 |

Final:

```text
Output = 6
```

---

# Why Does This Approach Work?

Let's understand the logic with the original condition.

Question says:

```cpp
j - i >= d
```

Rearranging:

```cpp
i <= j - d
```

At every current index `j`, we need all previous indices up to `j-d`.

Our loop inserts one newly eligible index:

```cpp
int i = j - d;
mp[digitSum(nums[i])]++;
```

Because older eligible indices are already present in the map, we don't need to insert them again.

Then:

```cpp
ans += mp[sum];
```

counts all eligible previous elements with the same digit sum.

This is why the approach works.

**Important:** We insert the newly eligible index before counting the current element. This ensures pairs with an index difference exactly equal to `d` are also counted.

---

# Complexity Analysis

Let:
- `n` = Number of elements.
- `D` = Maximum number of digits in an element.

| Approach | Time Complexity | Space Complexity |
|---|---|---|
| Brute Force | O(n² × D) | O(1) |
| Optimized | O(n × D) average | O(n) |

Why optimized is faster:

- We traverse the array only once.
- We calculate digit sums.
- Hash Map provides average O(1) insertion and lookup.


---


## Pattern
**Hashing + Frequency Counting + Digit Manipulation**
