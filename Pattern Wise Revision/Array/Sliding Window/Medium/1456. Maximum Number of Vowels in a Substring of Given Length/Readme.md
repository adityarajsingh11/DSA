# Maximum Number of Vowels in a Substring of Given Length (LeetCode 1456)

## Problem Summary

Given a string `s` and an integer `k`, return the maximum number of vowels present in any substring of length `k`.

Vowels are:

```text
a, e, i, o, u
```

---

## Example

Input:

```text
s = "abciiidef"
k = 3
```

Substrings of length 3:

```text
abc -> 1 vowel

bci -> 1 vowel

cii -> 2 vowels

iii -> 3 vowels

iid -> 2 vowels

ide -> 2 vowels

def -> 1 vowel
```

Output:

```text
3
```


---

# Key Observation

We need:

```text
Maximum vowels in a substring of length k
```

Since `k` is fixed:

```text
Use Fixed Size Sliding Window
```

Instead of counting vowels from scratch for every substring.

---

# Approach

### Step 1

Count vowels in the first window of size `k`.

```cpp
for(int i = 0; i < k; i++)
{
    if(isVowel(s[i]))
        count++;
}
```


### Step 2

Store:

```cpp
ans = count;
```


### Step 3

Slide the window.

Remove left character:

```cpp
s[i-k]
```

If it is a vowel:

```cpp
count--;
```

Add new character:

```cpp
s[i]
```

If it is a vowel:

```cpp
count++;
```

Update:

```cpp
ans = max(ans, count);
```

---

# Dry Run

Input:

```text
s = "abciiidef"
k = 3
```


## First Window

```text
abc
```

Vowels:

```text
a
```

Count:

```text
1
```

ans = 1


## Window 2

```text
bci
```

Remove:

```text
a
```

Add:

```text
i
```

Count:

```text
1
```

ans = 1


## Window 3

```text
cii
```

Count:

```text
2
```

ans = 2



## Window 4

```text
iii
```

Count:

```text
3
```

ans = 3


Remaining windows have at most:

```text
2 vowels
```

Final:

```text
ans = 3
```

---


# Time Complexity

```text
O(n)
```

Each character is processed once.



## Space Complexity

```text
O(1)
```

No extra data structure used.

