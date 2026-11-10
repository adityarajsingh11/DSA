# 📝 LeetCode 4097 – Minimum Value of Merged Integers

#### LeetCode Link
[Minimum Value of Merged Integers](https://leetcode.com/problems/minimum-value-of-merged-integers/)

# Problem Statement

You are given an integer array `nums` of even length.

You have to merge elements in fixed pairs:

- `nums[0]` with `nums[1]`
- `nums[2]` with `nums[3]`
- `nums[4]` with `nums[5]`
- And so on.

To merge two integers, concatenate the digits of the first integer followed by the digits of the second integer.

Return the **minimum value among all the merged integers**.

### Example 1

```cpp
Input: nums = {23, 55, 42, 21}

Output: 2355
```

**Explanation:**

```text
Pair 1: 23 + 55  → 2355
Pair 2: 42 + 21  → 4221

Minimum = min(2355, 4221)
        = 2355
```

### Example 2

```cpp
Input: nums = {34, 7, 11, 11}

Output: 347
```

**Explanation:**

```text
Pair 1: 34 + 7  → 347
Pair 2: 11 + 11 → 1111

Minimum = min(347, 1111)
        = 347
```

---

# Core Concept ⭐

We need to perform two operations:

1. **Concatenation:** Join the digits of two integers.
2. **Minimum:** Find the smallest value among all merged pairs.

### How to concatenate two integers?

We can use `to_string()` to convert integers into strings.

```cpp
int a = 23;
int b = 55;

string s = to_string(a) + to_string(b);
```

Result:

```text
s = "2355"
```

Now convert the string back into an integer using `stoi()`:

```cpp
int result = stoi(s);
```

Result:

```text
result = 2355
```

**Remember:**
- `to_string()` → Integer to String
- `+` → Joins two strings
- `stoi()` → String to Integer

---

# Approach – Pair Traversal

We will traverse the array using two pointers:

- `i` points to the first element of a pair.
- `j` points to the second element of a pair.

Initially:

```cpp
int i = 0;
int j = 1;
```

After processing each pair, increment both pointers by `2`.

```cpp
i += 2;
j += 2;
```

For every pair:

1. Convert both numbers into strings.
2. Concatenate them.
3. Convert the resulting string into an integer.
4. Update the minimum answer using `min()`.

---

# Complete C++ Code

```cpp
class Solution {
public:
    int minMergedInteger(vector<int>& nums) {
        int n = nums.size();

        int i = 0;
        int j = 1;

        int ans = INT_MAX;

        while (i < n && j < n) {

            // Concatenate both integers
            string sum = to_string(nums[i]) + to_string(nums[j]);

            // Convert string into integer
            int result = stoi(sum);

            // Find minimum
            ans = min(ans, result);

            // Move to next pair
            i += 2;
            j += 2;
        }

        return ans;
    }
};
```

---

# Dry Run

**Input:**

```cpp
nums = {23, 55, 42, 21}
```

Initially:

```cpp
n = 4
i = 0
j = 1
ans = INT_MAX
```

### Iteration 1

Condition:

```cpp
i < n && j < n
0 < 4 && 1 < 4  // true
```

First pair:

```cpp
nums[0] = 23
nums[1] = 55
```

Concatenation:

```cpp
string sum = "23" + "55";
sum = "2355";

result = stoi("2355");
result = 2355;
```

Update minimum:

```cpp
ans = min(INT_MAX, 2355);
ans = 2355;
```

Move to next pair:

```cpp
i = 0 + 2 = 2
j = 1 + 2 = 3
```

### Iteration 2

Condition:

```cpp
2 < 4 && 3 < 4  // true
```

Second pair:

```cpp
nums[2] = 42
nums[3] = 21
```

Concatenation:

```cpp
string sum = "42" + "21";
sum = "4221";

result = stoi("4221");
result = 4221;
```

Update minimum:

```cpp
ans = min(2355, 4221);
ans = 2355;
```

Move to next pair:

```cpp
i = 4
j = 5
```

### Iteration 3

Condition:

```cpp
4 < 4 && 5 < 4  // false
```

Loop stops.

Finally:

```cpp
return ans;
```

**Output:**

```cpp
2355
```

### Dry Run Table

| Iteration | i | j | Pair | Merged Value | ans |
|---|---:|---:|---|---:|---:|
| 1 | 0 | 1 | 23, 55 | 2355 | 2355 |
| 2 | 2 | 3 | 42, 21 | 4221 | 2355 |

---

# Understanding Important Code Lines

### 1. Why `ans = INT_MAX`?

```cpp
int ans = INT_MAX;
```

We want to find the minimum value.

So initially, we assign the largest possible integer value. Then every merged value can update `ans` if it is smaller.

### 2. Why `i += 2` and `j += 2`?

```cpp
i += 2;
j += 2;
```

Because we have to merge elements in fixed pairs.

For example:

```text
Index:  0   1   2   3   4   5
Nums:  10  20  30  40  50  60
        \__/    \__/    \__/
        Pair1   Pair2   Pair3
```

We skip the already processed pair and move to the next pair.

### 3. Why use `stoi()`?

```cpp
int result = stoi(sum);
```

Concatenation using strings produces a string, but we need an integer to compare merged values using `min()`.

Therefore, we convert it back into an integer.

---

# Time and Space Complexity

Let `n` be the size of the array.

**Time Complexity: O(n)**

- The loop processes `n/2` pairs.
- Each pair requires string conversion and concatenation.
- Assuming bounded-size integers, each operation takes constant time.

**Space Complexity: O(1)**

- We use a few variables and a temporary string.
- No additional data structure is used.
