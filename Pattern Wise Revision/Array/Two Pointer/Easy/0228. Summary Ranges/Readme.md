# 📘 LeetCode 228: Summary Ranges

## 🔗 Question Link

**Link:** [LeetCode 228 - Summary Ranges](https://leetcode.com/problems/summary-ranges/?utm_source=chatgpt.com)

---

# 📝 Problem Summary

You are given a **sorted** and **unique** integer array `nums`.

Group all **consecutive numbers** into one range.

Return:

* `"a"` → if the range contains only one number.
* `"a->b"` → if the range contains multiple consecutive numbers.

---

#  Example

```text
nums = [0,1,2,4,5,7]
```

Grouping

```text

        0 1 2 becoz it is consecutive numbers.

            ↓

        0->2

        ----------------

        4 5

            ↓

        4->5

        ----------------

        7

        ↓

        7
```

Answer

```text
["0->2","4->5","7"]
```

---

#  Example 2

```text
nums = [0,2,3,4,6,8,9]
```

Grouping

```text

0

↓

0

----------------

2 3 4

↓

2->4

----------------

6

↓

6

----------------

8 9

↓

8->9
```

Answer

```text
["0","2->4","6","8->9"]
```

---

# 💡 Intuition

Take the current number as the **start** of a range.

Keep moving while the next number is consecutive.

When consecutive numbers stop:

* If `start == end` → store only one number.
* Else → store `"start->end"`.

Repeat for the next range.

---

# 📌 Algorithm

### Step 1

Take current element as

```cpp
start = nums[i];
```


### Step 2

Move while numbers are consecutive.

```cpp
nums[i] + 1 == nums[i+1]
```

### Step 3

Current element becomes

```cpp
end = nums[i];
```


### Step 4

If

```cpp
start == end
```

Store

```text
"start"
```

Else

Store

```text
"start->end"
```


### Step 5

Move to the next range.

---

# Dry Run

### Input

```text
nums = [0,1,2,4,5,7]
```

### First Range

```text
start = 0

0 → 1 → 2 ✅

2 → 4 ❌

end = 2

Store

0->2
```


### Second Range

```text
start = 4

4 → 5 ✅

5 → 7 ❌

end = 5

Store

4->5
```


### Third Range

```text
start = 7

No next element

end = 7

Store

7
```

Final Answer

```text
["0->2","4->5","7"]
```

---

# 🎯 Why `start == end`?

Suppose

```text
nums = [7]
```

Only one number exists.

So

```text
start = 7

end = 7
```

Output should be

```text
7
```

Not

```text
7->7
```

---

## ⏱️ Time Complexity

```text
O(N)
```

Each element is visited only once.

# 📦 Space Complexity

```text
O(1)
```

Extra space excluding the output array.

(Output array takes **O(K)** space, where `K` is the number of ranges.)
