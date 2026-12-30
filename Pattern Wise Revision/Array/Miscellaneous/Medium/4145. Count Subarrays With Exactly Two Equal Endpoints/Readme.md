# 📝 LeetCode 4145 – Count Subarrays With Exactly Two Equal Endpoints

### LeetCode Link
[4145. Count Subarrays With Exactly Two Equal Endpoints](https://leetcode.com/problems/count-subarrays-with-exactly-two-equal-endpoints/)

### GFG Link
There is no exact GFG equivalent of this problem.

---

# Problem Statement

You are given an integer array `nums`.

A subarray is called **valid** if:

1. Its first and last elements are equal.
2. That particular value occurs exactly twice in the subarray.

Return the total number of valid subarrays.

---

# Understanding the Question with Examples

### Example 1

**Input:**

```cpp
nums = [1, 2, 1, 2, 1];
```

We need to find subarrays whose first and last elements are equal and that value occurs exactly twice.

Valid subarrays:

| Subarray | First Element | Last Element | Frequency | Valid? |
|:---|---:|---:|---:|:---:|
| [1, 2, 1] | 1 | 1 | 2 | ✅ |
| [2, 1, 2] | 2 | 2 | 2 | ✅ |
| [1, 2, 1] | 1 | 1 | 2 | ✅ |

Therefore:

```text
Output = 3
```

**Important:** `[1, 2, 1, 2, 1]` is not valid because the value `1` occurs three times.

### Example 2

**Input:**

```cpp
nums = [2, 2, 2];
```

Valid subarrays:

| Subarray | Frequency of Endpoint Value | Valid? |
|:---|---:|:---:|
| [2, 2] (index 0 to 1) | 2 | ✅ |
| [2, 2] (index 1 to 2) | 2 | ✅ |
| [2, 2, 2] | 3 | ❌ |

Therefore:

```text
Output = 2
```

### Example 3

**Input:**

```cpp
nums = [1, 2, 3];
```

No two elements have the same value at the endpoints of a subarray.

Therefore:

```text
Output = 0
```

---

# Core Concept ⭐

**Array Traversal + Frequency Counting + Hash Set**

We can solve this problem using two approaches:

1. Brute Force Approach – O(n²)
2. Optimized Approach – O(n) average

The main observation is that a valid subarray must start and end with the same value, and that value must occur exactly twice.

---

# Approach 1: Brute Force

### Logic

We use two nested loops to generate every possible subarray.

- First loop selects the starting index `i`.
- Second loop selects the ending index `j`.
- Maintain a `count` variable to track how many times `nums[i]` occurs in the current subarray.
- If `nums[i] == nums[j]` and its frequency is exactly `2`, increment the answer.

### C++ Solution – Brute Force

```cpp
class Solution {
public:
    int countSubarrays(vector<int>& nums) {
        int n = nums.size();
        int ans = 0;

        for(int i = 0; i < n; i++) {
            int count = 0;

            for(int j = i; j < n; j++) {

                if(nums[j] == nums[i]) {
                    count++;
                }

                if(nums[i] == nums[j] && count == 2) {
                    ans++;
                }
            }
        }

        return ans;
    }
};
```

### Code Explanation

**1. Calculate Array Size**

```cpp
int n = nums.size();
```

Stores the total number of elements.

**2. Initialize Answer**

```cpp
int ans = 0;
```

Stores the total number of valid subarrays.

**3. Select Starting Index**

```cpp
for(int i = 0; i < n; i++)
```

Selects the starting index of the subarray.

The value at this index will be our endpoint value.

```cpp
nums[i]
```

**4. Initialize Frequency Count**

```cpp
int count = 0;
```

Tracks how many times `nums[i]` occurs in the current subarray.

We initialize it inside the outer loop because every new starting index creates a new subarray group.

**5. Select Ending Index**

```cpp
for(int j = i; j < n; j++)
```

Selects the ending index and expands the current subarray.

**6. Count Occurrences**

```cpp
if(nums[j] == nums[i]) {
    count++;
}
```

Whenever the current element equals the starting element, increase its frequency.

**7. Check Valid Subarray**

```cpp
if(nums[i] == nums[j] && count == 2) {
    ans++;
}
```

Two conditions must be satisfied:

- First and last elements must be equal.
- The endpoint value must occur exactly twice.

If both conditions are true, increment `ans`.

**8. Return Answer**

```cpp
return ans;
```

Returns the total number of valid subarrays.

---

# Detailed Dry Run – Brute Force Approach

**Input:**

```cpp
nums = [1, 2, 1, 2, 1];
```

Initially:

```text
n = 5
ans = 0
```

### Step 1: Starting Index i = 0

```text
nums[i] = 1
count = 0
```

| j | nums[j] | Count of 1 | Subarray | Valid? |
|---:|---:|---:|:---|:---:|
| 0 | 1 | 1 | [1] | ❌ |
| 1 | 2 | 1 | [1,2] | ❌ |
| 2 | 1 | 2 | [1,2,1] | ✅ |
| 3 | 2 | 2 | [1,2,1,2] | ❌ |
| 4 | 1 | 3 | [1,2,1,2,1] | ❌ |

At `j = 2`, both conditions are satisfied.

```text
ans = 1
```

At `j = 4`, the frequency becomes 3, so the subarray is not valid.

### Step 2: Starting Index i = 1

```text
nums[i] = 2
count = 0
```

| j | nums[j] | Count of 2 | Subarray | Valid? |
|---:|---:|---:|:---|:---:|
| 1 | 2 | 1 | [2] | ❌ |
| 2 | 1 | 1 | [2,1] | ❌ |
| 3 | 2 | 2 | [2,1,2] | ✅ |
| 4 | 1 | 2 | [2,1,2,1] | ❌ |

At `j = 3`:

```text
ans = 2
```

### Step 3: Starting Index i = 2

```text
nums[i] = 1
count = 0
```

| j | nums[j] | Count of 1 | Subarray | Valid? |
|---:|---:|---:|:---|:---:|
| 2 | 1 | 1 | [1] | ❌ |
| 3 | 2 | 1 | [1,2] | ❌ |
| 4 | 1 | 2 | [1,2,1] | ✅ |

At `j = 4`:

```text
ans = 3
```

### Step 4: Starting Index i = 3

```text
nums[i] = 2
count = 0
```

| j | nums[j] | Count of 2 | Valid? |
|---:|---:|---:|:---:|
| 3 | 2 | 1 | ❌ |
| 4 | 1 | 1 | ❌ |

No valid subarray.

### Step 5: Starting Index i = 4

```text
nums[i] = 1
count = 0
```

| j | nums[j] | Count of 1 | Valid? |
|---:|---:|---:|:---:|
| 4 | 1 | 1 | ❌ |

No valid subarray.

### Final Dry Run Summary

| Starting Index | Valid Subarrays | Count |
|---:|:---|---:|
| 0 | [1,2,1] | 1 |
| 1 | [2,1,2] | 1 |
| 2 | [1,2,1] | 1 |
| 3 | None | 0 |
| 4 | None | 0 |

**Final Output:**

```cpp
3
```

---

# Approach 2: Optimized Approach – Hashing Using Set

### Core Observation ⭐

We can solve this problem without generating every subarray.

Consider:

```cpp
nums = [1, 2, 1, 2, 1];
```

Positions of each value:

```text
Value 1 → Indexes: 0, 2, 4
Value 2 → Indexes: 1, 3
```

Now observe:

For a value to appear exactly twice in a subarray, its endpoints must be two consecutive occurrences of that value in the original array.

**Why?**

Suppose the positions of a value are:

```text
0, 2, 4
```

- Index 0 to 2 → Contains two occurrences of `1` ✅
- Index 2 to 4 → Contains two occurrences of `1` ✅
- Index 0 to 4 → Contains three occurrences of `1` ❌

Therefore, if a value occurs `f` times, it creates exactly:

```text
f - 1
```

valid subarrays.


#### Ab formula kaise bana?

Humne dekha:

```plaintext
Value 1 → Frequency 3 → 2 valid
Value 2 → Frequency 2 → 1 valid
```

Matlab:

```plaintext
Answer = (3 - 1) + (2 - 1)

       = 3 + 2 - 2

       = 5 - 2

       = 3
```

Yahan:

- `5` = Total elements (`n`)
- `2` = Distinct values (1 and 2)

Therefore:

```plaintext
Answer = n - Number of Distinct Elements
```



### Important Formula

For every distinct value:

```text
Valid Subarrays = Frequency - 1
```

Adding this for all distinct values:

```text
Answer = Sum of (Frequency - 1)
```

Since the sum of all frequencies equals `n`:

```text
Answer = n - Number of Distinct Elements
```

This is the main optimization.

### C++ Solution – Optimized

```cpp
class Solution {
public:
    int countSubarrays(vector<int>& nums) {
        unordered_set<int> st;

        for(int i = 0; i < nums.size(); i++) {
            st.insert(nums[i]);
        }

        return nums.size() - st.size();
    }
};
```

---

# Code Explanation – Optimized Approach

### 1. Create Hash Set

```cpp
unordered_set<int> st;
```

Creates a Hash Set.

A Hash Set stores only unique elements.

If we insert the same value multiple times, it stores that value only once.

### 2. Traverse the Array

```cpp
for(int i = 0; i < nums.size(); i++) {
    st.insert(nums[i]);
}
```

We traverse the complete array and insert every element into the set.

Example:

```text
nums = [1, 2, 1, 2, 1]
```

Set insertion:

| i | nums[i] | Set |
|---:|---:|:---|
| 0 | 1 | {1} |
| 1 | 2 | {1, 2} |
| 2 | 1 | {1, 2} |
| 3 | 2 | {1, 2} |
| 4 | 1 | {1, 2} |

Duplicates are automatically ignored.

Finally:

```text
st = {1, 2}
st.size() = 2
```

### 3. Calculate the Answer

```cpp
return nums.size() - st.size();
```

Here:

- `nums.size()` = Total number of elements.
- `st.size()` = Total number of distinct elements.

Therefore:

```text
Answer = Total Elements - Distinct Elements
       = 5 - 2
       = 3
```

---

# Detailed Dry Run – Optimized Approach

**Input:**

```cpp
nums = [1, 2, 1, 2, 1];
```

Initially:

```text
n = 5
st = {}
```

### Step 1: Traverse the Array

| i | nums[i] | Set After Insertion |
|---:|---:|:---|
| 0 | 1 | {1} |
| 1 | 2 | {1, 2} |
| 2 | 1 | {1, 2} |
| 3 | 2 | {1, 2} |
| 4 | 1 | {1, 2} |

### Step 2: Calculate Answer

```text
Total Elements = 5
Distinct Elements = 2

Answer = 5 - 2
       = 3
```

**Final Output:**

```cpp
3
```

---

# Another Example – Optimized Approach

**Input:**

```cpp
nums = [2, 2, 2];
```

After inserting elements:

```text
st = {2}
```

Calculation:

```text
Total Elements = 3
Distinct Elements = 1

Answer = 3 - 1
       = 2
```

Valid subarrays:

```text
[2, 2]  // Index 0 to 1
[2, 2]  // Index 1 to 2
```

The subarray `[2, 2, 2]` is not valid because the value `2` occurs three times.

**Final Output:**

```cpp
2
```

---

# Why Is the Optimized Approach Better?

| Brute Force | Optimized |
|:---|:---|
| Generates every possible subarray | Counts distinct elements |
| Uses two nested loops | Uses one loop |
| Tracks endpoint frequency | Uses Hash Set |
| O(n²) | O(n) average |

The main improvement is that we do not need to generate and check every subarray.

We only need to count the total elements and distinct elements.


---

# Time and Space Complexity

### Brute Force Approach

| Operation | Complexity |
|:---|:---|
| Starting index | O(n) |
| Ending index | O(n) |
| Updating frequency | O(1) |

**Overall Time Complexity: O(n²)**

**Space Complexity: O(1)**

### Optimized Approach

| Operation | Complexity |
|:---|:---|
| Hash Set creation | O(1) |
| Array traversal and insertion | O(n) average |
| Answer calculation | O(1) |

**Overall Time Complexity: O(n) average**

**Space Complexity: O(n)**

---

## Pattern : **Frequency Counting + Hash Set**
