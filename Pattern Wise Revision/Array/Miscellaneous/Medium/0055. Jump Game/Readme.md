# Jump Game (LeetCode 55)

## Problem Summary

You are given an array `nums`.

Each element represents the **maximum number of steps** you can jump forward from that index.

Return:

* `true` → if you can reach the last index.
* `false` → otherwise.

---

# Example 1

Input:

```text id="3pqj1o"
nums = [2,3,1,1,4]
```

Output:

```text id="4d71qn"
true
```

Explanation:

```text id="k3jlwm"
Index : 0 1 2 3 4
Value : 2 3 1 1 4
```

Possible path:

```text id="4jlwm1"
0 → 1 → 4
```

Reached last index.

---

# Example 2

Input:

```text id="5jlwm2"
nums = [3,2,1,0,4]
```

Output:

```text id="6jlwm3"
false
```

Explanation:

```text id="7jlwm4"
0 → 1 → 2 → 3

Value at index 3 = 0

Cannot move further.
```

Last index cannot be reached.

---

# Pattern

```text id="8jlwm5"
Greedy
```

---

# Key Observation

Don't think:

```text id="9jlwm6"
If 0 exists → false
```

This is **wrong**.

Example:

```text id="10jlwm7"
nums = [2,5,0,0]
```

From index 1:

```text id="11’wini8"
Jump directly to the last index.
```

Answer is still:

```text id="12’wini9"
true
```

---

Instead think:

```text id="13’wini10"
What is the farthest index
I can reach so far?
```

---

# Greedy Idea

Maintain one variable:

```cpp id="14’wini11"
farthest
```

Meaning:

```text id="15’wini12"
Maximum index reachable till now.
```

---

# Approach

### Step 1

Initially,

```cpp id="16’wini13"
farthest = 0;
```

At the beginning,

we can only stand at index `0`.


### Step 2

Traverse the array.

```cpp id="17’wini14"
for(int i = 0; i < nums.size(); i++)
```


### Step 3

Check whether current index is reachable.

```cpp id="18’wini15"
if(i > farthest)
```

Meaning:

```text id="19’wini16"
Current index cannot be reached.
```

Return:

```cpp id="20’wini17"
false;
```


### Step 4

Otherwise,

update the farthest reachable index.

```cpp id="21’wini18"
farthest = max(farthest, i + nums[i]);
```

Meaning:

```text id="22’wini19"
From current index,

how far can I jump?
```

Take the maximum.


### Step 5

If loop completes,

return:

```cpp id="23’wini20"
true;
```

---

# Dry Run

## Input

```text id="24’wini21"
nums = [2,3,1,1,4]
```

Initially

```text id="25’wini22"
farthest = 0
```


### i = 0

Reachable?

```text id="26’wini23"
0 <= 0

Yes
```

Update

```text id="27’wini24"
max(0,0+2)

=

2
```

Now

```text id="28’wini25"
farthest = 2
```



### i = 1

```text id="29’wini26"
1 <= 2

Yes
```

Update

```text id="30’wini27"
max(2,1+3)

=

4
```

Now

```text id="31’wini28"
farthest = 4
```


### i = 2

```text id="32’wini29"
2 <= 4

Yes
```

Update

```text id="33’wini30"
max(4,2+1)

=

4
```



### i = 3

```text id="34’wini31"
3 <= 4

Yes
```

Update

```text id="35’wini32"
max(4,3+1)

=

4
```



### i = 4

```text id="36’wini33"
4 <= 4

Yes
```

Loop ends.

Return:

```text id="37’wini34"
true
```

---

# Dry Run 2

Input

```text id="38’wini35"
nums = [3,2,1,0,4]
```

Initially

```text id="39’wini36"
farthest = 0
```



### i = 0

```text id="40’wini37"
farthest = 3
```



### i = 1

```text id="41’wini38"
farthest = max(3,3)

=

3
```

### i = 2

```text id="42’wini39"
farthest = max(3,3)

=

3
```


### i = 3

```text id="43’wini40"
farthest = max(3,3)

=

3
```

### i = 4

Check

```text id="44’wini41"
4 > 3

Yes
```

Meaning:

```text id="45’wini42"
Index 4 cannot be reached.
```

Return

```text id="46’wini43"
false
```


---

# Why Greedy?

At every index,

we only care about

```text id="48’wini45"
How far can I reach?
```

We never need to try all possible jumps.

We simply keep updating the farthest reachable index.

---

## Time Complexity

```text id="49’wini46"
O(n)
```

Reason:

* One loop over the array.
* Each index is processed exactly once.
* `max()` takes constant time.


## Space Complexity

```text id="50’wini47"
O(1)
```

Only one variable (`farthest`) is used.
