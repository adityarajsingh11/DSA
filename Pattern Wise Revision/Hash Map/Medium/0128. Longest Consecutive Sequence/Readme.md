# Longest Consecutive Sequence (LeetCode 128)

## Problem Summary

Given an unsorted integer array `nums`, return the length of the **longest consecutive sequence**.

The consecutive numbers **do not need to be adjacent** in the array.

**Expected Time Complexity:** `O(n)`

---

# Example 1

Input:

```text
nums = [100,4,200,1,3,2]
```

Output:

```text
4
```

Explanation:

```text
Longest Consecutive Sequence

1 → 2 → 3 → 4

Length = 4
```

---

# Example 2

Input:

```text
nums = [0,3,7,2,5,8,4,6,0,1]
```

Output:

```text
9
```

Explanation:

```text
0 → 1 → 2 → 3 → 4 → 5 → 6 → 7 → 8

Length = 9
```



---

# Why HashSet?

We only need to answer one question repeatedly:

```text
"Does this number exist?"
```

`unordered_set` provides:

```text
Insert  → O(1)

Find    → O(1)
```

It also removes duplicate elements automatically.

Example:

```text
nums = [1,2,2,3,4]
```

HashSet:

```text
{1,2,3,4}
```

Duplicate `2` is stored only once.

---

# Key Observation

We should **start counting only from the first element** of a sequence.

How to find the first element?

Check:

```cpp
if(st.find(num - 1) == st.end())
```

Meaning:

```text
Previous number does not exist.

↓

Current number is the starting point.
```

Example:

```text
nums = [100,4,200,1,3,2]
```

| Number | `num-1` Exists? | Start Sequence? |
| ------ | --------------- | --------------- |
| 100    | 99 ❌            | ✅ Yes           |
| 4      | 3 ✅             | ❌ No            |
| 200    | 199 ❌           | ✅ Yes           |
| 1      | 0 ❌             | ✅ Yes           |
| 3      | 2 ✅             | ❌ No            |
| 2      | 1 ✅             | ❌ No            |

Only these numbers start counting:

```text
100
200
1
```

---

# Approach

### Step 1

Store all elements in HashSet.

```cpp
unordered_set<int> st(nums.begin(), nums.end());
```



### Step 2

Traverse every unique element.

```cpp
for(int num : st)
```



### Step 3

Check whether it is the starting element.

```cpp
if(st.find(num-1) == st.end())
```

If yes,

start counting.

Otherwise,

skip it.



### Step 4

Expand the sequence.

```cpp
while(st.find(current+1) != st.end())
{
    current++;
    count++;
}
```



### Step 5

Update answer.

```cpp
longest = max(longest,count);
```

---

# Dry Run

### Input

```text
nums = [100,4,200,1,3,2]
```

### HashSet

```text
{100,4,200,1,3,2}
```



## Iteration 1

```text
num = 100
```

Check:

```text
99 exists?

No
```

Start sequence.

```text
100

↓

101 not found
```

Length:

```text
1
```

Longest:

```text
1
```



## Iteration 2

```text
num = 4
```

Check:

```text
3 exists?

Yes
```

Skip.



## Iteration 3

```text
num = 200
```

Check:

```text
199 exists?

No
```

Sequence:

```text
200

↓

201 not found
```

Length:

```text
1
```

Longest:

```text
1
```



## Iteration 4

```text
num = 1
```

Check:

```text
0 exists?

No
```

Start sequence.

```text
1

↓

2

↓

3

↓

4

↓

5 not found
```

Length:

```text
4
```

Longest:

```text
4
```



## Iteration 5

```text
num = 3
```

Previous exists.

Skip.


## Iteration 6

```text
num = 2
```

Previous exists.

Skip.


---

# Why Time Complexity is O(n)?

At first glance:

```text
for
   while
```

looks like:

```text
O(n²)
```

But it is actually **O(n)**.

### Reason

Each number is expanded **only once**.

Example:

```text
nums = [1,2,3,4]
```

Only `1` starts the sequence because:

```text
0 doesn't exist.
```

Sequence:

```text
1 → 2 → 3 → 4
```

After that,

`2`, `3`, and `4` are skipped because they have a previous element.

So:

```text
1 expands the sequence.

2 → Skip

3 → Skip

4 → Skip
```

Every element participates in sequence expansion only once.

Therefore:

```text
Building HashSet      = O(n)

Outer Loop            = O(n)

All While Loops Total = O(n)

Overall               = O(n)
```

---

# Space Complexity

```text
O(n)
```

HashSet stores all unique elements.

---

# Why iterate over HashSet instead of nums?

Suppose:

```text
nums = [1,1,1,2,3,4]
```

If we iterate over `nums`:

```text
1 starts sequence
1 starts again
1 starts again
```

The same sequence is processed multiple times.

HashSet removes duplicates:

```text
{1,2,3,4}
```

Now the sequence starts only once.

This avoids unnecessary work and helps prevent TLE.


