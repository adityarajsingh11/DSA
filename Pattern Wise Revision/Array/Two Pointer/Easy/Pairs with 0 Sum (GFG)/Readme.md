# 📝 GFG – Pairs with 0 Sum

### GFG Link

[Pairs with 0 Sum](https://www.geeksforgeeks.org/problems/count-pairs-with-given-sum5022/1)

---

# Problem Statement

Given an integer array `numbers`, find all **unique pairs** whose sum is `0`.

```text
numbers[i] + numbers[j] = 0
```

The result should not contain duplicate pairs.

### Example

```text
numbers = [-1, 0, 1, 2, -1, -4]
```

Valid pairs:

```text
[-1, 1]
[-1, 1]
```

Duplicate pair is counted only once.

So:

```text
Output = [[-1, 1]]
```

---

# ⭐ Core Concept

### Pattern: **Sorting + Two Pointers + Duplicate Handling**

First sort the array:

```text
[-1, 0, 1, 2, -1, -4]

        ↓ sort

[-4, -1, -1, 0, 1, 2]
```

Use two pointers:

```text
[-4, -1, -1, 0, 1, 2]
 ↑                   ↑
start               end
```

Calculate:

```text
sum = numbers[start] + numbers[end]
```

### Three Cases

```text
sum == 0
→ pair found
→ skip duplicates
→ start++, end--

sum < 0
→ sum is too small
→ start++

sum > 0
→ sum is too large
→ end--
```

---

# Code

```cpp
class Solution {
public:
    vector<vector<int>> getPairs(vector<int>& numbers) {

        vector<vector<int>> res;

        sort(numbers.begin(), numbers.end());

        int start = 0;
        int end = numbers.size() - 1;

        while(start < end) {

            int sum = numbers[start] + numbers[end];

            if(sum == 0) {

                res.push_back({numbers[start], numbers[end]});

                // Skip duplicate left values
                while(start < end &&
                      numbers[start] == numbers[start + 1]) {
                    start++;
                }

                // Skip duplicate right values
                while(start < end &&
                      numbers[end] == numbers[end - 1]) {
                    end--;
                }

                start++;
                end--;
            }

            else if(sum < 0) {
                start++;
            }

            else {
                end--;
            }
        }

        return res;
    }
};
```

---

# 🔍 Why Two Pointers Work?

Because array is sorted.

Suppose:

```text
[-4, -1, 0, 1, 2]
 ↑           ↑
```

If:

```text
-4 + 2 = -2
```

Sum is negative, so we need a **bigger value**.

Therefore:

```cpp
start++;
```

If:

```text
-1 + 2 = 1
```

Sum is positive, so we need a **smaller value**.

Therefore:

```cpp
end--;
```

---

# ⭐ Duplicate Handling

Suppose:

```text
numbers = [-1, -1, 0, 1, 1]
```

We find:

```text
-1 + 1 = 0
```

We add:

```text
[-1, 1]
```

But there are duplicate `-1` and `1`.

So:

```cpp
while(numbers[start] == numbers[start + 1])
    start++;
```

and:

```cpp
while(numbers[end] == numbers[end - 1])
    end--;
```

This makes sure:

```text
[-1, 1]
```

is added only once.

---

# 🔍 Dry Run

```text
numbers = [-1, 0, 1, 2, -1, -4]
```

After sorting:

```text
[-4, -1, -1, 0, 1, 2]
 ↑                   ↑
start               end
```

### Step 1

```text
-4 + 2 = -2
```

`sum < 0`:

```text
start++
```

### Step 2

```text
-1 + 2 = 1
```

`sum > 0`:

```text
end--
```

### Step 3

```text
-1 + 1 = 0
```

Pair found:

```text
[-1, 1]
```

Then skip duplicate `-1` and move both pointers.

No more valid unique pairs.

### Final Answer

```text
[[-1, 1]]
```

---

# Complexity

```text
Sorting       → O(n log n)
Two pointers  → O(n)

Total Time    → O(n log n)
Space         → O(1) auxiliary
```
