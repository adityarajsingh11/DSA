# Ransom Note (LeetCode 383)

## Problem Summary

Given two strings:

* `ransomNote`
* `magazine`

Return `true` if you can construct `ransomNote` using the characters from `magazine`.

**Each character in `magazine` can be used only once.**

---

## Example 1

Input:

```text id="wjlwm1"
ransomNote = "a"
magazine = "b"
```

Output:

```text id="wjlwm2"
false
```

Reason:

```text id="wjlwm3"
'a' does not exist in magazine.
```

---

## Example 2

Input:

```text id="wjlwm4"
ransomNote = "aa"
magazine = "ab"
```

Output:

```text id="wjlwm5"
false
```

Reason:

```text id="wjlwm6"
Magazine contains only one 'a',
but ransomNote needs two.
```

---

## Example 3

Input:

```text id="wjlwm7"
ransomNote = "aa"
magazine = "aab"
```

Output:

```text id="wjlwm8"
true
```

Reason:

```text id="wjlwm9"
Magazine has enough characters.
```

---

# Key Observation

We must check **two conditions**:

### Condition 1

Every character in `ransomNote` must exist in `magazine`.

Example:

```text id="wjlwm11"
ransomNote = "abc"

magazine = "abd"
```

Character:

```text id="wjlwm12"
c
```

does not exist.

Return:

```text id="wjlwm13"
false
```


### Condition 2

Magazine should have enough frequency.

Example:

```text id="wjlwm14"
ransomNote

a -> 2
```

```text id="wjlwm15"
magazine

a -> 1
```

Need:

```text id="wjlwm16"
2 copies
```

Available:

```text id="wjlwm17"
1 copy
```

Return:

```text id="wjlwm18"
false
```

---

# Approach

## Step 1

Create two hashmaps.

```cpp id="wjlwm19"
unordered_map<char,int> RansomNote;
unordered_map<char,int> Magazine;
```


## Step 2

Store frequency of `ransomNote`.

```cpp id="wjlwm20"
RansomNote[ch]++;
```

Example:

```text id="wjlwm21"
aa

↓

a -> 2
```


## Step 3

Store frequency of `magazine`.

```cpp id="wjlwm22"
Magazine[ch]++;
```

Example:

```text id="wjlwm23"
aab

↓

a -> 2
b -> 1
```



## Step 4

Traverse `RansomNote`.

```cpp id="wjlwm24"
for(auto it : RansomNote)
```

Current:

```text id="wjlwm25"
Character
Frequency
```



### Check 1

```cpp id="wjlwm26"
if(Magazine.find(it.first) == Magazine.end())
```

Meaning:

```text id="wjlwm27"
Character does not exist
in magazine.
```

Return:

```text id="wjlwm28"
false
```


### Check 2

```cpp id="wjlwm29"
if(Magazine[it.first] < it.second)
```

Meaning:

```text id="wjlwm30"
Magazine has fewer copies
than required.
```

Return:

```text id="wjlwm31"
false
```


### Otherwise

Continue checking next character.


## Step 5

If all characters satisfy both conditions:

```cpp id="wjlwm32"
return true;
```

---

# Dry Run

Input:

```text id="wjlwm33"
ransomNote = "aa"
magazine = "aab"
```



### Frequency Maps

```text id="wjlwm34"
RansomNote

a -> 2
```

```text id="wjlwm35"
Magazine

a -> 2
b -> 1
```


### Traverse

Current:

```text id="wjlwm36"
a
```

Exists?

```text id="wjlwm37"
Yes
```

Frequency:

```text id="wjlwm38"
Magazine[a] = 2

RansomNote[a] = 2
```

Check:

```text id="wjlwm39"
2 < 2

False
```

Continue.

Loop ends.

Return:

```text id="wjlwm40"
true
```

---

# Another Dry Run

Input:

```text id="wjlwm41"
ransomNote = "aa"
magazine = "ab"
```

Maps:

```text id="wjlwm42"
RansomNote

a -> 2
```

```text id="wjlwm43"
Magazine

a -> 1
b -> 1
```

Check:

```text id="wjlwm44"
Magazine[a] < RansomNote[a]

1 < 2

True
```

Return:

```text id="wjlwm45"
false
```

---


## Time Complexity

```text id="wjlwm47"
O(n + m)
```

* Count frequency of both strings.
* Traverse hashmap once.


## Space Complexity

```text id="wjlwm48"
O(26)
```

For English lowercase letters, the number of distinct keys is at most **26**, so this is effectively constant space. More generally, it's **O(k)** where `k` is the number of distinct characters.

