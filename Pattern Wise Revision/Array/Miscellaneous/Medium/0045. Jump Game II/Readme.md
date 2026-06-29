# Jump Game II (LeetCode 45)

## Problem Summary

You are given an array `nums`.

Each element represents the **maximum jump length** from that position.

Your task is to return the **minimum number of jumps** required to reach the last index.

It is guaranteed that you can always reach the last index.

---

# Example 1

Input:

```text id="5mjlwm1"
nums = [2,3,1,1,4]
```

Output:

```text id="5m’wini2"
2
```

Explanation:

```text id="5m’wini3"
Jump 1

0 → 1

Jump 2

1 → 4
```

Minimum jumps = **2**

---

# Example 2

Input:

```text id="5m’wini4"
nums = [2,3,0,1,4]
```

Output:

```text id="5m’wini5"
2
```

Possible path:

```text id="5m’wini6"
0 → 1 → 4
```

---

# Pattern

```text id="5m’wini7"
Greedy
```

---

# Relation with Jump Game (LeetCode 55)

### Jump Game (55)

Question:

```text id="5m’wini8"
Can I reach the last index?
```

Maintain:

```text id="5m’wini9"
farthest
```


### Jump Game II (45)

Question:

```text id="5m’wini10"
Minimum jumps to reach
the last index?
```

Maintain:

```text id="5m’wini11"
farthest

currentEnd

jumps
```

---

# Variables

### 1. farthest

```text id="5m’wini12"
Maximum index
reachable till now.
```

Update:

```cpp id="5m’wini13"
farthest = max(farthest,i+nums[i]);
```



### 2. currentEnd

```text id="5m’wini14"
Current jump can reach
only till this index.
```

When we reach this index,

we must take another jump.



### 3. jumps

```text id="5m’wini15"
Counts minimum jumps.
```

---

# Greedy Idea

While walking inside the current jump,

keep calculating

```text id="5m’wini16"
How far can I reach?
```

Store it in

```text id="5m’wini17"
farthest
```

Once we reach

```text id="5m’wini18"
currentEnd
```

our current jump is over.

Take another jump.

---

# Approach

### Step 1

Initialize

```cpp id="5m’wini19"
jumps = 0;

currentEnd = 0;

farthest = 0;
```



### Step 2

Traverse till

```cpp id="5m’wini20"
nums.size()-1
```

We don't need to jump from the last index.



### Step 3

Update maximum reachable index.

```cpp id="5m’wini21"
farthest = max(farthest,i+nums[i]);
```


### Step 4

Check

```cpp id="5m’wini22"
if(i==currentEnd)
```

Meaning

```text id="5m’wini23"
Current jump finished.
```

Take another jump.

```cpp id="5m’wini24"
jumps++;

currentEnd=farthest;
```


### Step 5

Return

```cpp id="5m’wini25"
jumps;
```

---

# Dry Run

Input

```text id="5m’wini26"
nums = [2,3,1,1,4]
```

Initially

```text id="5m’wini27"
jumps = 0

currentEnd = 0

farthest = 0
```



## i = 0

Value

```text id="5m’wini28"
2
```

Update

```text id="5m’wini29"
farthest = max(0,0+2)

=2
```

Check

```text id="5m’wini30"
i==currentEnd

0==0

Yes
```

Take jump

```text id="5m’wini31"
jumps=1

currentEnd=2
```

Current status

```text id="5m’wini32"
Jump 1

0 ------------> 2
```



## i = 1

Update

```text id="5m’wini33"
farthest=max(2,1+3)

=4
```

Check

```text id="5m’wini34"
1==2

No
```

Continue.


## i = 2

Update

```text id="5m’wini35"
farthest=max(4,2+1)

=4
```

Check

```text id="5m’wini36"
2==2

Yes
```

Take jump

```text id="5m’wini37"
jumps=2

currentEnd=4
```

Visualization

```text id="5m’wini38"
Jump 2

2 ------------> 4
```

Reached end.

Return

```text id="5m’wini39"
2
```


# Visualization

```text id="5m’wini40"
nums

Index

0    1    2    3    4

2    3    1    1    4

Jump 1

0 -------------> 2

Inside this range,

best reachable index = 4

↓

Take Jump 2

2 ----------------------> 4

Reached End
```

---

# Time Complexity

The array is traversed only once.

O(n)


---

# Space Complexity

```text id="5m’wini43"
O(1)
```

Only three variables are used.

```text id="5m’wini44"
jumps

currentEnd

farthest
```

---

# Why does `i == currentEnd` mean a new jump?

Suppose

```text id="5m’wini45"
Jump 1

can reach till index 2.
```

While walking from

```text id="5m’wini46"
0 → 2
```

we keep finding

```text id="5m’wini47"
How much farther can I reach?
```

Once we arrive at

```text id="5m’wini48"
index = 2
```

the current jump is exhausted.

To move further,

we **must** take another jump.

That's why

```cpp id="5m’wini49"
jumps++;

currentEnd=farthest;
```

