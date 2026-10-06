# 📝 GFG — Leaders in an Array

### GFG Link

[Leaders in an Array](https://www.geeksforgeeks.org/problems/leaders-in-an-array-1587115620/1)

---

# Problem Statement

You are given an array of positive integers.

An element is called a **leader** if it is **greater than or equal to every element on its right side**.

👉 The **rightmost element is always a leader** because there is nothing to its right.

### Example

```text
Input:
[16, 17, 4, 3, 5, 2]

Output:
[17, 5, 2]
```

Explanation:

```text
16 → 17 is greater → ❌
17 → nothing greater on right → ✅
4  → 5 is greater → ❌
3  → 5 is greater → ❌
5  → 2 is smaller → ✅
2  → rightmost → ✅
```

---

# 1️⃣ Your Solution — Brute Force

Your approach:

```cpp
class Solution {
public:
    vector<int> leaders(vector<int>& arr) {

        int n = arr.size();

        vector<int> ans;

        for(int i = 0; i < n; i++) {

            int current = arr[i];
            int big = true;

            for(int j = i; j < n; j++) {

                if(current < arr[j]) {
                    big = false;
                }
            }

            if(big == true) {
                ans.push_back(current);
            }
        }

        return ans;
    }
};
```

---

# 🔹 Core Idea of Your Solution

For every element:

```text
arr[i]
```

you check **all elements on its right**.

```text
       right side
     ↓   ↓  ↓  ↓   ↓
[16, 17, 4, 3, 5, 2]
 ↑
current
```

If you find:

```cpp
current < arr[j]
```

then `current` cannot be a leader.

---

# 🔹 Dry Run of Your Approach

Array:

```text
[16, 17, 4, 3, 5, 2]
```

### i = 0

```text
current = 16
```

Check:

```text
16 < 16 → false
16 < 17 → true ❌
```

So `16` is not a leader.

### i = 1

```text
current = 17
```

Check:

```text
17 < 17 → false
17 < 4  → false
17 < 3  → false
17 < 5  → false
17 < 2  → false
```

So:

```text
17 → leader ✅
```


### i = 2

```text
current = 4
```

Check:

```text
4 < 3 → false
4 < 5 → true ❌
```

Not a leader.


### i = 4

```text
current = 5
```

Check:

```text
5 < 2 → false
```

Leader ✅

---

### Final

```text
[17, 5, 2]
```

### ❌ Problem with this approach

You repeatedly scan the right side.

```text
For 16 → scan 5 elements
For 17 → scan 4 elements
For 4  → scan 3 elements
For 3  → scan 2 elements
For 5  → scan 1 element
```

So:

```text
5 + 4 + 3 + 2 + 1
= 15 comparisons
```

For large `n`:

```text
O(n²)
```

That's why **TLE** happens.

---

# 2️⃣ Optimized Solution ⭐

### Core Concept

Instead of checking every element on the right again and again, maintain:

```cpp
maxi
```

which represents the **maximum element seen so far from the right**.

Since a leader must be:

```text
>= every element on its right
```

we only need to compare it with the **maximum on its right**.

---

## Important Observation

Start from the **right side**.

```text
[16, 17, 4, 3, 5, 2]
                  ↑
```

`2` is automatically a leader.

Now move left.

```text
5 >= 2 → leader
3 < 5  → not leader
4 < 5  → not leader
17 >= 5 → leader
16 < 17 → not leader
```

---

# ⭐ Optimized Code

```cpp
class Solution {
public:
    vector<int> leaders(vector<int>& arr) {

        int n = arr.size();
        vector<int> ans;

        int maxi = arr[n - 1];

        // Rightmost element is always a leader
        ans.push_back(maxi);

        for(int i = n - 2; i >= 0; i--) {

            if(arr[i] >= maxi) {
                ans.push_back(arr[i]);
                maxi = arr[i];
            }
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }
};
```

---

# 🔥 Understand `maxi`

This is the most important part:

```cpp
int maxi = arr[n - 1];
```

Initially:

```text
maxi = 2
```

Then:

```cpp
if(arr[i] >= maxi)
```

If current element is greater than or equal to the **maximum element on its right**, it is definitely a leader.

And then:

```cpp
maxi = arr[i];
```

because this element becomes the new maximum for elements further left.

---

# 🧪 Detailed Dry Run

```text
arr = [16, 17, 4, 3, 5, 2]
```

Start:

```text
maxi = 2
ans = [2]
```

| i | arr[i] | maxi before | Leader? | ans      | maxi after |
| - | -----: | ----------: | ------- | -------- | ---------: |
| 4 |      5 |           2 | ✅       | [2,5]    |          5 |
| 3 |      3 |           5 | ❌       | [2,5]    |          5 |
| 2 |      4 |           5 | ❌       | [2,5]    |          5 |
| 1 |     17 |           5 | ✅       | [2,5,17] |         17 |
| 0 |     16 |          17 | ❌       | [2,5,17] |         17 |

Currently:

```text
ans = [2, 5, 17]
```

But required order is left → right:

```text
[17, 5, 2]
```

Therefore:

```cpp
reverse(ans.begin(), ans.end());
```

Final:

```text
[17, 5, 2]
```

---

# ⭐ Why `>=` and not `>`?

Very important because the question says:

> greater than **or equal to** all elements on its right.

Example:

```text
[10, 4, 2, 4, 1]
```

For the second `4`:

```text
4 >= 1 → ✅
```

For the first `4`:

```text
4 >= 2
4 >= 4
4 >= 1
```

So it is also a leader.

Output:

```text
[10, 4, 4, 1]
```

Therefore condition must be:

```cpp
if(arr[i] >= maxi)
```

not:

```cpp
if(arr[i] > maxi)
```

---

# 🧠 Why Traverse From Right?

The definition itself says:

```text
Leader = element >= everything on RIGHT
```

So instead of repeatedly asking:

> "What's the maximum on my right?"

we start from the right and **already know the maximum**.

```text
                RIGHT
                  ↓
[16, 17, 4, 3, 5, 2]
                  ↑
                start
```

Maintain:

```text
maxi = maximum seen so far
```

This converts:

```text
Brute Force → O(n²)
```

into:

```text
Optimized → O(n)
```

---

# 📊 Comparison

| Approach      | Direction    | Technique                 | Time      | Space |
| ------------- | ------------ | ------------------------- | --------- | ----- |
| Your solution | Left → Right | Check every right element | **O(n²)** | O(k)  |
| Optimized     | Right → Left | Maintain maximum          | **O(n)**  | O(k)  |

`k` = number of leaders stored in `ans`.

---

# 🔑 Pattern Recognition

Whenever you see:

> **"Find elements that are greater/smaller than all elements on their right/left"**

Think:

```text
➡️ Right-side condition
      ↓
Traverse from RIGHT
      ↓
Maintain MAX/MIN
```

For this problem:

```text
Leader
↓
Greater/equal than everything on RIGHT
↓
Traverse RIGHT → LEFT
↓
Maintain MAX
```

### One-line interview trick 💡

> **Array Leader = Traverse from right + maintain maximum + reverse answer.**

### Complexity

**Time:** `O(n)`
Reverse ke liye : O(K) hota h k = No. of leaders

**Space:** `O(k)` for the output vector.
