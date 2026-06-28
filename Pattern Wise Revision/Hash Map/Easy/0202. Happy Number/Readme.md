# Happy Number (LeetCode 202)

## Problem Summary

A **Happy Number** is a number that eventually becomes **1** after repeatedly replacing the number with the **sum of the squares of its digits**.

If the process enters a cycle and never reaches `1`, the number is **not happy**.

Return:

```text
true  -> Happy Number
false -> Not Happy Number
```

---

# Example 1

Input:

```text
n = 19
```

Process:

```text
19
↓
1² + 9²
= 1 + 81
= 82

82
↓
8² + 2²
= 64 + 4
= 68

68
↓
36 + 64
= 100

100
↓
1² + 0² + 0²
= 1
```

Output:

```text
true
```

---

# Example 2

Input:

```text
n = 2
```

Process:

```text
2
↓
4
↓
16
↓
37
↓
58
↓
89
↓
145
↓
42
↓
20
↓
4
```

Notice:

```text
4 → 16 → 37 → 58 → 89 → 145 → 42 → 20 → 4
```

A cycle is formed.

Output:

```text
false
```


---

# Key Observation

Each number transforms into another number.

Two possibilities:

1. It reaches **1** ✅
2. It starts repeating numbers (cycle) ❌

So we must remember all previously seen numbers.

---

# Approach

## Step 1

Create a function to calculate the sum of the squares of digits.

```cpp
int sumOfSquareDigits(int n)
```

Example:

```text
123

↓

1² + 2² + 3²

↓

1 + 4 + 9

↓

14
```



## Step 2

Create a HashSet.

```cpp
unordered_set<int> seen;
```

It stores all numbers already visited.



## Step 3

Repeat until `n == 1`.

```cpp
while(n != 1)
```



## Step 4

Check whether current number already exists.

```cpp
if(seen.find(n) != seen.end())
```

Meaning:

```text
Number already visited

↓

Cycle detected

↓

Return false
```


## Step 5

Otherwise,

Store current number.

```cpp
seen.insert(n);
```


## Step 6

Generate next number.

```cpp
n = sumOfSquareDigits(n);
```


## Step 7

If loop ends,

```cpp
return true;
```

---

# Dry Run

## Input

```text
n = 19
```

Initially:

```text
seen = {}
```


### Iteration 1

```text
n = 19
```

Not present.

Insert:

```text
{19}
```

Next:

```text
82
```



### Iteration 2

```text
n = 82
```

Insert:

```text
{19,82}
```

Next:

```text
68
```


### Iteration 3

```text
n = 68
```

Insert:

```text
{19,82,68}
```

Next:

```text
100
```


### Iteration 4

```text
n = 100
```

Insert:

```text
{19,82,68,100}
```

Next:

```text
1
```

Loop ends.

Return:

```text
true
```

---

# Another Dry Run

Input:

```text
n = 2
```

Sequence:

```text
2
↓

4
↓

16
↓

37
↓

58
↓

89
↓

145
↓

42
↓

20
↓

4
```

Before processing `4` again:

```text
seen = {2,4,16,37,58,89,145,42,20}
```

`4` is already present.

Cycle detected.

Return:

```text
false
```


---

## Time Complexity

```text
O(log n × k)
```

* `sumOfSquareDigits()` takes **O(log n)** (number of digits).
* The sequence reaches `1` or enters a small cycle after a limited number of iterations (`k`), which is bounded for integers.

In practice, this runs very fast.


## Space Complexity

```text
O(k)
```

Where `k` is the number of unique values stored before reaching `1` or detecting a cycle.
