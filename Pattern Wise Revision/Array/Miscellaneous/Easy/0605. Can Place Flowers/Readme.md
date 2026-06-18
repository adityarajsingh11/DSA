# Can Place Flowers (LeetCode 605)

## Problem Summary

You have a flowerbed represented by an array:

```text
0 → Empty plot
1 → Flower already planted
```

A flower cannot be planted in adjacent plots.

Given an integer `n`, determine if `n` new flowers can be planted without violating the no-adjacent-flowers rule.

Return:

```text
true  → if at least n flowers can be planted
false → otherwise
```

---

## Example 1

Input:

```text
flowerbed = [1,0,0,0,1]
n = 1
```

Output:

```text
true
```

Explanation:

```text
[1,0,0,0,1]

Plant at index 2

[1,0,1,0,1]
```

Total flowers planted:

```text
count = 1
```

Since:

```text
count >= n
1 >= 1
```

Answer = `true`

---

## Example 2

Input:

```text
flowerbed = [1,0,0,0,1]
n = 2
```

Output:

```text
false
```

Explanation:

Only one flower can be planted.

```text
count = 1
```

Since:

```text
1 >= 2
```

is false, answer = `false`.


---

## Key Observation

A flower can be planted at index `i` only when:

```text
Current plot = 0
Left plot    = 0 (or doesn't exist)
Right plot   = 0 (or doesn't exist)
```

Condition:

```cpp
prev == 0 && flowerbed[i] == 0 && next == 0
```

---

## Approach

### Step 1

Traverse the flowerbed.

### Step 2

For each position:

```text
Check left neighbor
Check current plot
Check right neighbor
```

### Step 3

If all are empty:

```cpp
flowerbed[i] = 1;
count++;
```

Plant the flower immediately.

### Step 4

After traversal:

```cpp
return count >= n;
```

---

## Why `count >= n` ?

Question asks:

```text
Can we place at least n flowers?
```

Examples:

```text
count = 3
n = 2

3 >= 2 → true
```

Even if more than `n` flowers can be planted, answer is still `true`.


---

## Time Complexity

```text
O(n)
```

One traversal of the array.

---

## Space Complexity

```text
O(1)
```

No extra data structure used.


