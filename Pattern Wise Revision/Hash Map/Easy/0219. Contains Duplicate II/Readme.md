# Contains Duplicate II (LeetCode 219)

## Problem Summary

Given an integer array `nums` and an integer `k`, determine whether there are two **different indices** `i` and `j` such that:

* `nums[i] == nums[j]`
* `|i - j| <= k`

Return `true` if such a pair exists, otherwise return `false`.

---

## Example 1

Input:

```text
nums = [1,2,3,1]
k = 3
```

Output:

```text
true
```

Explanation:

```text
nums[0] = 1
nums[3] = 1

Distance = 3

3 <= 3

Answer = true
```

---

## Example 2

Input:

```text
nums = [1,0,1,1]
k = 1
```

Output:

```text
true
```

Explanation:

```text
nums[2] = 1
nums[3] = 1

Distance = 1
```

---

## Example 3

Input:

```text
nums = [1,2,3,1,2,3]
k = 2
```

Output:

```text
false
```

Reason:

```text
Duplicates exist

But all duplicate indices are farther than k.
```


---

# Key Observation

We only need to know:

```text
Where was this element seen last?
```

Store:

```text
Element → Last (Latest) Index
```

Example:

```text
nums = [1,0,1,1]
```

Map changes like this:

```text
i = 0

1 → 0
```

↓

```text
i = 2

1 → 2
```

↓

```text
i = 3

1 → 3
```

Notice:

```text
Every time we store

mp[nums[i]] = i

the current index replaces the old one.

So the map always stores the latest (last) index.
```

---

# Approach

## Step 1

Create a HashMap.

```cpp
unordered_map<int,int> mp;
```

Store:

```text
Element → Last Index
```



## Step 2

Traverse the array.

```cpp
for(int i = 0; i < nums.size(); i++)
```



## Step 3

Check whether the current element already exists.

```cpp
if(mp.find(nums[i]) != mp.end())
```

Meaning:

```text
Current element appeared before.
```



## Step 4

Calculate distance.

```cpp
i - mp[nums[i]]
```

If:

```cpp
i - mp[nums[i]] <= k
```

Return:

```cpp
true;
```



## Step 5

Update the latest index.

```cpp
mp[nums[i]] = i;
```

Meaning:

```text
Store current index.

Old index gets replaced.

Now current index becomes the latest index.
```

---

## Dry Run

Input:

```text
nums = [1,0,1,1]
k = 1
```

Initially:

```text
mp = {}
```



### i = 0

Current:

```text
1
```

Not found.

Store:

```text
1 → 0
```


### i = 1

Current:

```text
0
```

Not found.

Store:

```text
0 → 1
```

Map:

```text
1 → 0
0 → 1
```



### i = 2

Current:

```text
1
```

Already exists.

Previous index:

```text
0
```

Distance:

```text
2 - 0 = 2
```

```text
2 > 1
```

Not valid.

Update:

```text
1 → 2
```

Map:

```text
1 → 2
0 → 1
```



### i = 3

Current:

```text
1
```

Already exists.

Previous index:

```text
2
```

Distance:

```text
3 - 2 = 1
```

```text
1 <= 1
```

Return:

```text
true
```

---

# Why Update the Index?

Example:

```text
nums = [1,0,1,1]
```

If we **don't update**:

```text
1 → 0
```

then for the last `1`:

```text
Distance = 3 - 0 = 3
```

Wrong answer.

By updating:

```text
1 → 2
```

Distance becomes:

```text
3 - 2 = 1
```

Correct answer.

---

## Time Complexity

```text
O(n)
```

Each element is visited once.


## Space Complexity

```text
O(n)
```

HashMap stores the latest index of each distinct element.
