# LeetCode 380 - Insert Delete GetRandom O(1)

## Problem Summary

Design a data structure that supports the following operations in **O(1)** average time.

* `insert(val)` → Insert the value if it does not already exist.
* `remove(val)` → Remove the value if it exists.
* `getRandom()` → Return a random element from the current set.

---

# Example

Input

```text
insert(1)
insert(2)
remove(1)
getRandom()
```

Output

```text
true
true
true
2
```

---

# Pattern

```text
Design Data Structure

↓

HashMap + Vector
```

---

# Why Vector?

Vector provides:

```text
push_back()    → O(1)

pop_back()     → O(1)

Random Access  → O(1)
```

But deleting from the middle is **O(n)** because elements shift.

---

# Why HashMap?

HashMap stores:

```text
Value → Index
```

Example

```text
Vector

[5,10,20]

HashMap

5  → 0
10 → 1
20 → 2
```

Now finding the index of any value takes:

```text
O(1)
```

---

# Data Structures Used

```cpp
vector<int> nums;
unordered_map<int,int> mp;
```

Meaning

```text
nums

Stores all elements.

mp

Stores

Value → Index
```

---

# Approach

## 1. Insert

### Step 1

Check if value already exists.

```cpp
if(mp.find(val) != mp.end())
{
    return false;
}
```


### Step 2

Insert into vector.

```cpp
nums.push_back(val);
```


### Step 3

Store index.

```cpp
mp[val] = nums.size()-1;
```

Return

```cpp
true;
```


## 2. Remove

### Step 1

Check if value exists.

```cpp
if(mp.find(val)==mp.end())
{
    return false;
}
```


### Step 2

Find index.

```cpp
int index = mp[val];
```


### Step 3

Take last element.

```cpp
int lastElement = nums.back();
```


### Step 4

Replace element with last element.

```cpp
nums[index] = lastElement;
```


### Step 5

Update map.

```cpp
mp[lastElement] = index;
```


### Step 6

Delete last element.

```cpp
nums.pop_back();
```


### Step 7

Delete removed value from map.

```cpp
mp.erase(val);
```

Return

```cpp
true;
```



## 3. getRandom()

Generate random index.

```cpp
int randomIndex = rand() % nums.size();
```

Return

```cpp
nums[randomIndex];
```

---

# Dry Run

Initially

```text
nums = []

mp = {}
```



## insert(5)

Vector

```text
[5]
```

Map

```text
5 → 0
```



## insert(10)

Vector

```text
[5,10]
```

Map

```text
5  → 0
10 → 1
```


## insert(20)

Vector

```text
[5,10,20]
```

Map

```text
5  → 0
10 → 1
20 → 2
```


## remove(10)

Current

```text
nums = [5,10,20]
```

Map

```text
5  → 0
10 → 1
20 → 2
```

### Step 1

Index of 10

```text
index = 1
```



### Step 2

Last element

```text
20
```



### Step 3

Replace

```text
nums[1] = 20
```

Vector

```text
[5,20,20]
```



### Step 4

Update map

```text
20 → 1
```


### Step 5

Delete last element

```text
pop_back()
```

Vector

```text
[5,20]
```



### Step 6

Erase

```text
10
```

Final

Vector

```text
[5,20]
```

Map

```text
5  → 0
20 → 1
```



## getRandom()

Current vector

```text
[5,20]
```

Generate

```cpp
rand()%2
```

Possible outputs

```text
5

or

20
```

---

# Why do we swap with the last element?

Suppose

```text
Vector

[5,8,10,20]
```

Need to remove

```text
8
```

### Normal erase

```text
[5,10,20]
```

Elements shift left.

Time

```text
O(n)
```


### Our approach

Swap

```text
[5,20,10,8]
```

Then

```text
pop_back()
```

Result

```text
[5,20,10]
```

No shifting.

Time

```text
O(1)
```

---

# Why HashMap?

Without HashMap,

to remove an element we must first search it.

Searching in vector:

```text
O(n)
```

HashMap directly gives

```text
Value → Index
```

in

```text
O(1)
```

---

## Time Complexity

| Operation | Time     |
| --------- | -------- |
| Insert    | **O(1)** |
| Remove    | **O(1)** |
| getRandom | **O(1)** |



## Space Complexity

```text
O(n)
```

* Vector stores all elements.
* HashMap stores `Value → Index`.

