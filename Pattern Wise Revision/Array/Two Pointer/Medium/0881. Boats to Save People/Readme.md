# 📝 LeetCode 881 – Boats to Save People

**Problem Link:**
[LeetCode 881 – Boats to Save People](https://leetcode.com/problems/boats-to-save-people/?utm_source=chatgpt.com)

---

# 📌 Problem Summary

You are given:

* `people[]` → weight of each person
* `limit` → maximum weight a boat can carry

Rules:

* Each boat can carry **at most 2 people**.
* Total weight in one boat **must not exceed** `limit`.

Return the **minimum number of boats** needed to rescue everyone.

---

# Example 1

### Input

```text
people = [1,2]

limit = 3
```

Boat

```text
1 + 2 = 3
```

Answer

```text
1
```

---

# Example 2

### Input

```text
people = [3,2,2,1]

limit = 3
```

Output

```text
3
```

Explanation

```text
Boat1

3

Boat2

1 + 2

Boat3

2
```


---

# 💡 Key Observation

The **heaviest person** must always be placed first.

There are only two possibilities:

```text
Largest + Smallest

OR

Largest Alone
```

No other pairing needs to be checked.

---

# 🤔 Why Only Smallest + Largest?

Suppose

```text
Sorted

1 2 3 5

Limit = 6
```

Check

```text
1 + 5 = 6
```

Fits.

Best pair

```text
1 + 5
```

---

Now suppose

```text
1 + 5 = 7

Limit = 6
```

Even the **smallest** person cannot sit with `5`.

Then

```text
2 + 5

3 + 5
```

will also exceed the limit.

So,

```text
5 must go alone.
```

This is the greedy observation.

---

# 🧠 Intuition

After sorting

```text
Smallest ---------------- Largest
left                     right
```

Always try to pair

```text
Smallest + Largest
```

If they fit,

take both.

Otherwise,

send the largest person alone.

---

# Algorithm

```text
Sort the array

↓

left = 0

right = n-1

boats = 0

↓

While(left <= right)

↓

people[left] + people[right] <= limit ?

↓

Yes

Pair both

left++

right--

↓

No

Largest goes alone

right--

↓

boats++

↓

Repeat

↓

Return boats
```

---

# Dry Run

### Input

```text
people = [3,2,2,1]

limit = 3
```

### Step 1

Sort

```text
1 2 2 3
```

Initially

```text
left = 0

right = 3

boats = 0
```

### Step 2

Check

```text
1 + 3 = 4
```

Not possible.

Largest goes alone.

```text
boats = 1

right = 2
```

### Step 3

Check

```text
1 + 2 = 3
```

Possible.

Pair them.

```text
boats = 2

left = 1

right = 1
```


### Step 4

One person remains.

```text
2
```

Needs one boat.

```text
boats = 3
```

Answer

```text
3
```

---

# Visualization

```text
Sorted

1 2 2 3
↑     ↑
L     R
```

↓

```text
1 + 3 = 4

Not Possible

3 Alone
```

↓

```text
1 2 2
↑   ↑
L   R
```

↓

```text
1 + 2 = 3

Possible

Pair
```

↓

```text
2
↑
```

↓

One Boat

Answer

```text
3
```

---

# Why `right--` in Else?

Suppose

```text
1 2 4

Limit = 4
```

Check

```text
1 + 4 = 5
```

Not possible.

If `4` cannot sit with the **smallest** person,

it cannot sit with `2` either.

Therefore,

```text
4 must go alone.
```

So,

```cpp
right--;
```

---

# Why `while(left <= right)`?

Suppose

```text
people = [3]
```

Initially

```text
left = 0

right = 0
```

If we use

```cpp
while(left < right)
```

Loop never executes.

Answer becomes

```text
0
```

Wrong.

Using

```cpp
while(left <= right)
```

correctly counts the last remaining person.

---

# Complexity

Sorting

```text
O(N log N)
```

Two Pointer Traversal

```text
O(N)
```

Overall

```text
Time  : O(N log N)

Space : O(1)
```
