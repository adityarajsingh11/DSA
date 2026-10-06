# 📝 GFG - Count Distinct Elements in Every Window

### GFG Link

[Count Distinct Elements in Every Window](https://www.geeksforgeeks.org/problems/count-distinct-elements-in-every-window/1)

---

# Problem Statement

Given an integer array `arr[]` and an integer `k`, find the **number of distinct elements in every window of size `k`**.

### Example

```text
arr = [1, 2, 1, 3, 4, 2, 3]
k = 4
```

Windows:

```text
[1, 2, 1, 3] → 3
   [2, 1, 3, 4] → 4
      [1, 3, 4, 2] → 4
         [3, 4, 2, 3] → 3
```

Answer:

```text
[3, 4, 4, 3]
```

---

# Core Concept ⭐

### Pattern Used:

## **Sliding Window + HashMap (Frequency Map)** 🔥

This is a very important pattern.

Whenever the question says:

> **"Every window of size K"**

Think:

```text
Sliding Window
```

And if it also asks:

> **"count / frequency / distinct elements"**

Think:

```text
Sliding Window + HashMap
```

### Main Idea

Instead of calculating distinct elements **again and again** for every window:

```text
Old Window → Remove one element
New Window → Add one element
```

So we maintain the frequency using:

```cpp
unordered_map<int, int> mp;
```

---

# Code

```cpp
class Solution {
public:
    vector<int> countDistinct(vector<int> &arr, int k) {

        int n = arr.size();

        vector<int> ans;

        unordered_map<int, int> mp;

        // First window
        for(int i = 0; i < k; i++) {
            mp[arr[i]]++;
        }

        ans.push_back(mp.size());

        // Remaining windows
        for(int i = k; i < n; i++) {

            // Remove the element going out
            mp[arr[i-k]]--;

            if(mp[arr[i-k]] == 0) {
                mp.erase(arr[i-k]);
            }

            // Add the new element
            mp[arr[i]]++;

            ans.push_back(mp.size());
        }

        return ans;
    }
};
```

---

# 🔑 Important Concepts

## 1. Why `unordered_map`?

We need to store:

```text
Element → Frequency
```

For example:

```text
Window = [1, 2, 1, 3]
```

Map:

```text
1 → 2
2 → 1
3 → 1
```

So:

```cpp
mp.size()
```

gives:

```text
3
```

because there are 3 distinct elements.


## 2. First Window

```cpp
for(int i = 0; i < k; i++) {
    mp[arr[i]]++;
}
```

For:

```text
arr = [1, 2, 1, 3, 4, 2, 3]
k = 4
```

First window:

```text
[1, 2, 1, 3]
```

Map becomes:

```text
1 → 2
2 → 1
3 → 1
```

Therefore:

```cpp
mp.size() = 3
```

So:

```cpp
ans.push_back(3);
```

## 3. Sliding the Window ⭐

This is the most important part:

```cpp
for(int i = k; i < n; i++)
```

Initially:

```text
Window = [1, 2, 1, 3]
```

Next window should be:

```text
       [2, 1, 3, 4]
```

What happened?

```text
Remove → 1
Add    → 4
```


## Remove the old element

```cpp
mp[arr[i-k]]--;
```

Why `i-k`?

For first movement:

```text
i = 4
k = 4

i-k = 0
```

Therefore:

```cpp
arr[i-k] = arr[0] = 1
```

So we remove `1`.

Before:

```text
1 → 2
2 → 1
3 → 1
```

After:

```text
1 → 1
2 → 1
3 → 1
```

Notice: **we don't erase `1`**, because one `1` is still present.


## 4. Why `if(mp[arr[i-k]] == 0)`?

```cpp
if(mp[arr[i-k]] == 0) {
    mp.erase(arr[i-k]);
}
```

Suppose:

```text
2 → 1
```

We remove `2`:

```text
2 → 0
```

Now `2` is completely absent from the current window.

Therefore:

```cpp
mp.erase(2);
```

This is important because `mp.size()` should count only elements that actually exist in the window.


## 5. Add New Element

```cpp
mp[arr[i]]++;
```

For first movement:

```text
i = 4
arr[4] = 4
```

So:

```cpp
mp[4]++;
```

Map:

```text
1 → 1
2 → 1
3 → 1
4 → 1
```

Current window:

```text
[2, 1, 3, 4]
```

Distinct:

```text
4
```

So:

```cpp
ans.push_back(mp.size());
```

---

# Dry Run

Given:

```text
arr = [1, 2, 1, 3, 4, 2, 3]
k = 4
```

| Window      | Remove | Add | Map Frequencies      | Distinct |
| ----------- | ------ | --- | -------------------- | -------: |
| `[1,2,1,3]` | —      | —   | `1:2, 2:1, 3:1`      |        3 |
| `[2,1,3,4]` | 1      | 4   | `1:1, 2:1, 3:1, 4:1` |        4 |
| `[1,3,4,2]` | 2      | 2   | `1:1, 2:1, 3:1, 4:1` |        4 |
| `[3,4,2,3]` | 1      | 3   | `2:1, 3:2, 4:1`      |        3 |

Final:

```text
ans = [3, 4, 4, 3]
```

---

# 🧠 Why This is Better Than Nested Loops?

Your initial thought was something like:

```cpp
for every window
    count distinct elements
```

That means for every window we may scan `k` elements again.

Instead, Sliding Window does:

```text
First window → calculate once

Every next window:
    Remove 1 element
    Add 1 element
```

So we don't recalculate the entire window.

---

# ⏱️ Complexity

### Time Complexity

```text
O(n) average
```

Each element is essentially added and removed once.

### Space Complexity

```text
O(k)
```

The map stores at most `k` distinct elements in the current window.

