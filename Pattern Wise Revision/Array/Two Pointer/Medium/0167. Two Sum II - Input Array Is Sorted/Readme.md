# 📝 LeetCode 167 - Two Sum II: Input Array Is Sorted

### LeetCode Link

[Two Sum II: Input Array Is Sorted](https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/)

### GFG Link

[Two Sum in Sorted Array](https://www.geeksforgeeks.org/problems/two-sum-in-sorted-array/1)

---

# Problem Statement

Given a **1-indexed sorted array** `numbers` and an integer `target`, find two numbers whose sum is equal to `target`.

Return their **1-based indices**.

There is exactly one solution.

### Example

```text
numbers = [2, 7, 11, 15]
target = 9
```

```text
2 + 7 = 9
```

Therefore:

```text
Output = [1, 2]
```

---

# ⭐ Core Concept

Since the array is already **sorted**, we can use the **Two Pointer** pattern.

```text
[2, 7, 11, 15]
 ↑           ↑
start       end
```

* `start` → smallest element
* `end` → largest element

Calculate:

```text
sum = numbers[start] + numbers[end]
```

### Three Cases

```text
sum == target
→ Answer found

sum < target
→ start++

sum > target
→ end--
```

### Why?

Because array sorted hai:

```text
sum < target
```

Current sum chhota hai → bigger value chahiye:

```text
start++
```

And:

```text
sum > target
```

Current sum bada hai → smaller value chahiye:

```text
end--
```

---

# Code

Your code has one small syntax error:

```cpp
int start = 0,
int end = ...
```

There should not be a comma before `int end`.

### Correct Code

```cpp
class Solution {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {

        vector<int> ans;

        int start = 0;
        int end = numbers.size() - 1;

        while(start < end) {

            int sum = numbers[start] + numbers[end];

            if(sum == target) {
                ans.push_back(start + 1);
                ans.push_back(end + 1);   // 1-based indexing
                return ans;
            }
            else if(sum < target) {
                start++;
            }
            else {
                end--;
            }
        }

        return ans;
    }
};
```

---

# 🔍 Dry Run

```text
numbers = [2, 7, 11, 15]
target = 9
```

Initially:

```text
start = 0
end = 3
```

```text
[2, 7, 11, 15]
 ↑           ↑
start       end
```

### Step 1

```text
2 + 15 = 17
```

```text
17 > 9
```

Sum is too large → `end--`

```text
end = 2
```

---

### Step 2

```text
[2, 7, 11, 15]
 ↑       ↑
start   end
```

```text
2 + 11 = 13
```

```text
13 > 9
```

Again:

```text
end--
```

Now:

```text
end = 1
```

---

### Step 3

```text
[2, 7, 11, 15]
 ↑   ↑
start end
```

```text
2 + 7 = 9
```

🎯 Target found.

Indices are:

```text
start + 1 = 1
end + 1   = 2
```

Therefore:

```text
Answer = [1, 2]
```

---

# ⭐ Why `start + 1` and `end + 1`?

LeetCode question asks for **1-based indexing**.

But C++ vector uses **0-based indexing**.

```text
C++ index:       0   1   2   3
Array:          [2,  7, 11, 15]

Question index:  1   2   3   4
```

Therefore:

```cpp
start + 1
end + 1
```

---

# Complexity

```text
Time Complexity  : O(n)
Space Complexity : O(1)
```

Each pointer moves only in one direction, so the array is traversed at most once.

---

# 🧠 Pattern Used

### **Two Pointers on Sorted Array**

Whenever you see:

> **Sorted array + find two elements with given sum**

Think:

```text
Two Pointers
↓
start = 0
end = n - 1
```

Then:

```text
sum < target → start++

sum > target → end--

sum == target → answer
```
