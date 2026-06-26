# Determine if Two Strings Are Close (LeetCode 1657)

## Problem Summary

Two strings are called **close** if we can transform one string into the other using the allowed operations.

Allowed Operations:

1. Swap any two existing characters.
2. Change one existing character into another existing character (and vice versa).

Return `true` if both strings are close, otherwise return `false`.

---

## Example 1

Input:

```text
word1 = "abc"
word2 = "bca"
```

Output:

```text
true
```

Explanation:

Characters are the same and frequencies are also the same.

---

## Example 2

Input:

```text
word1 = "a"
word2 = "aa"
```

Output:

```text
false
```

Reason:

```text
Different lengths
```

---


# Key Observations

Both conditions must be true.

### Condition 1

Both strings must contain the same unique characters.

Example:

```text
word1 = abc
word2 = abd
```

Character:

```text
d
```

does not exist in `word1`.

Answer:

```text
false
```


### Condition 2

Frequency values must be the same after sorting.

Example:

```text
word1

a -> 2
b -> 1
c -> 3
```

```text
word2

x -> 2
y -> 3
z -> 1
```

Frequency arrays:

```text
[2,1,3]
```

↓

Sort

```text
[1,2,3]
```

Both are equal.

Answer:

```text
true
```

---

# Approach

### Step 1

Check size.

```cpp
if(word1.size() != word2.size())
    return false;
```


### Step 2

Create frequency maps.

```cpp
unordered_map<char,int> freq1;
unordered_map<char,int> freq2;
```

Store:

```text
Character → Frequency
```


### Step 3

Check whether every character of `word1` exists in `word2`.

```cpp
for(auto it : freq1)
{
    if(freq2.find(it.first) == freq2.end())
    {
        return false;
    }
}
```

Meaning:

```text
Current character of word1
does not exist in word2

↓

Return false
```


### Step 4

Store frequencies in vectors.

```cpp
vector<int> f1;
vector<int> f2;
```

Example:

```text
freq1

a -> 2
b -> 1
c -> 3

↓

f1

[2,1,3]
```



### Step 5

Sort both vectors.

```cpp
sort(f1.begin(), f1.end());
sort(f2.begin(), f2.end());
```

Now:

```text
[1,2,3]
```


### Step 6

Compare both vectors.

```cpp
return f1 == f2;
```

If equal:

```text
true
```

Otherwise:

```text
false
```

---

# Dry Run

Input:

```text
word1 = "cabbba"
word2 = "abbccc"
```



## Step 1: Check Length

```text
word1.size() = 6
word2.size() = 6
```

Both are equal


## Step 2: Build Frequency Maps

### word1

```text
c a b b b a
```

Frequency:

```text
a -> 2
b -> 3
c -> 1
```

So,

```text
freq1

a : 2
b : 3
c : 1
```


### word2

```text
a b b c c c
```

Frequency:

```text
a -> 1
b -> 2
c -> 3
```

So,

```text
freq2

a : 1
b : 2
c : 3
```



# Step 3: Check Same Characters

Loop:

```cpp
for(auto it : freq1)
```



### Iteration 1

```text
it.first = a
it.second = 2
```

Check:

```cpp
freq2.find('a')
```

Found 


### Iteration 2

```text
it.first = b
```

Check:

```cpp
freq2.find('b')
```

Found 

### Iteration 3

```text
it.first = c
```

Check:

```cpp
freq2.find('c')
```

Found 

All characters exist.



## Step 4: Store Frequencies in Vectors

From `freq1`

```text
a -> 2
b -> 3
c -> 1
```

Vector:

```text
f1 = [2,3,1]
```



From `freq2`

```text
a -> 1
b -> 2
c -> 3
```

Vector:

```text
f2 = [1,2,3]
```



## Step 5: Sort Both Vectors

Before sorting:

```text
f1 = [2,3,1]
f2 = [1,2,3]
```

After sorting:

```text
f1 = [1,2,3]
f2 = [1,2,3]
```



## Step 6: Compare

```cpp
return f1 == f2;
```

Check:

```text
[1,2,3] == [1,2,3]
```

 True

Return:

```text
true
```


## Why does sorting frequencies work?

We are **not matching characters one by one**. The operation allows us to **rename existing characters**.

Example:

```text
word1:
a -> 2
b -> 3
c -> 1
```

can become

```text
word2:
a -> 1
b -> 2
c -> 3
```

by renaming:

```text
c → a
a → b
b → c
```

The important thing is that the **multiset of frequencies** is the same:

```text
{1,2,3} == {1,2,3}
```

---

## Time Complexity

```text
O(n log n)
```

* Frequency counting → `O(n)`
* Sorting frequency vectors → `O(26 log 26)` for lowercase English letters, which is effectively constant time, though the general approach is often described as `O(n log n)` when not assuming a fixed alphabet.


## Space Complexity

```text
O(n)
```

For storing hash maps and frequency vectors.

---

