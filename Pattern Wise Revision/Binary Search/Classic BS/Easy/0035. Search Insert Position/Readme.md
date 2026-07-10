# 📘 LeetCode 35: Search Insert Position

## 🔗 Question Link


**Link:** [LeetCode 35 - Search Insert Position](https://leetcode.com/problems/search-insert-position/?utm_source=chatgpt.com)

---

# 📝 Problem Summary

Given a **sorted array** `nums` and a `target`:

* If the target exists → return its index.
* Otherwise → return the index where it should be inserted to keep the array sorted.

---

##  Example 1

```text
nums = [1,3,5,6]

target = 5

Output = 2
```

---

##  Example 2

```text
nums = [1,3,5,6]

target = 2

Output = 1
```

After insertion

```text
1 2 3 5 6
```

---

##  Example 3

```text
nums = [1,3,5,6]

target = 7

Output = 4
```

---


# 💡 Intuition

Use Binary Search.

* If `nums[mid] == target` → return `mid`.
* If `nums[mid] < target` → search in the right half.
* If `nums[mid] > target` → search in the left half.

If the target is **not found**, `low` will point to the correct insertion position.

---

# 📌 Algorithm

1. Initialize

```cpp
low = 0;
high = n-1;
```

2. Find mid

```cpp
mid = low + (high-low)/2;
```

3. Compare

```text
Equal  → Return mid

Less   → Search Right

Greater→ Search Left
```

4. Loop ends

```cpp
return low;
```

---

#  Dry Run

Input

```text
nums = [1,3,5,6]

target = 2
```

Initially

```text
low = 0

high = 3
```

### Iteration 1

```text
mid = 1

nums[mid] = 3
```

Since

```text
3 > 2
```

Move Left

```text
high = mid - 1 = 1-1 = 0
```

### Iteration 2

```text
low = 0

high = 0
```

```text
mid = 0

nums[mid] = 1
```

Since

```text
1 < 2
```

Move Right

```text
low = mid + 1 = 0 + 1 = 1
```


Loop Ends

```text
low = 1

high = 0
```

Answer

```text
1
```

---

#  Dry Run 2

Input

```text
nums = [1,3,5,6]

target = 7
```

### Iteration 1

```text
mid = 1

3 < 7

low = 2
```


### Iteration 2

```text
mid = 2

5 < 7

low = 3
```

### Iteration 3

```text
mid = 3

6 < 7

low = 4
```

Loop Ends

```text
low = 4
```

Return

```text
4
```

---

# 🎯 Why Return `low`?

After Binary Search finishes,

```text
low > high
```

At that moment,

```text
high → Last element smaller than target

low  → First position where target can be inserted
```

Example

```text
nums = [1,3,5,6]

target = 2

        low
         ↓
1   3   5   6
↑
high
```

Insert at

```text
index = low = 1
```

---

## ⏱️ Time Complexity

Binary Search halves the search space every iteration.

```text
O(log N)
```



## 📦 Space Complexity

```text
O(1)
```
