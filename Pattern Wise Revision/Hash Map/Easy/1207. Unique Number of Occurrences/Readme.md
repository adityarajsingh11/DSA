# Unique Number of Occurrences (LeetCode 1207)

## Problem Summary

Given an integer array `arr`, return `true` if the number of occurrences of each value in the array is unique.

Otherwise return `false`.

---

## Example 1

Input:

```text id="zdqg3r"
arr = [1,2,2,1,1,3]
```

Frequency Table:

```text id="fnyg93"
1 -> 3
2 -> 2
3 -> 1
```

Occurrences:

```text id="0v0txo"
3, 2, 1
```

All are unique.

Output:

```text id="wtt9wj"
true
```

---

## Example 2

Input:

```text id="2qvjks"
arr = [1,2]
```

Frequency Table:

```text id="76l0wn"
1 -> 1
2 -> 1
```

Occurrences:

```text id="h9zcng"
1, 1
```

Duplicate frequency exists.

Output:

```text id="h8ik2j"
false
```

---

# Key Observation

We need to check:

```text id="qtq5k5"
Are all frequencies unique?
```

Example:

```text id="qu6i26"
1 -> 3
2 -> 2
3 -> 1
```

Frequencies:

```text id="0e69gq"
3, 2, 1
```

Unique ✅

---

# Approach

## Step 1

Create a frequency map.

```cpp id="h10k6y"
unordered_map<int,int> freq;
```

Store:

```text id="8z6vfx"
Number -> Frequency
```

Example:

```text id="8tdjlwm"
1 -> 3
2 -> 2
3 -> 1
```


## Step 2

Create another hashmap.

```cpp id="wjlwm44"
unordered_map<int,int> seen;
```

Store:

```text id="jlwm45"
Frequency -> Seen or Not
```

## Step 3

Traverse frequency map.

```cpp id="jlwm46"
for(auto it : freq)
```

Get frequency:

```cpp id="jlwm47"
int frequency = it.second;
```



## Step 4

Check:

```cpp id="jlwm48"
if(seen[frequency] > 0)
{
    return false;
}
```

Meaning:

```text id="jlwm49"
This frequency already appeared before.
```

Duplicate frequency found ❌


## Step 5

Otherwise mark frequency as seen.

```cpp id="jlwm50"
seen[frequency] = 1;
```

## Step 6

If loop completes:

```cpp id="jlwm51"
return true;
```

All frequencies are unique.

---

# Dry Run

Input:

```text id="jlwm52"
arr = [1,2,2,1,1,3]
```



### Frequency Map

```text id="jlwm53"
1 -> 3
2 -> 2
3 -> 1
```



### Seen Map

Initially:

```text id="jlwm54"
{}
```


### Frequency = 3

Check:

```cpp id="jlwm55"
seen[3] > 0
```

```text id="jlwm56"
0 > 0
```

False

Mark:

```cpp id="jlwm57"
seen[3] = 1;
```

Map:

```text id="jlwm58"
{3}
```



### Frequency = 2

Check:

```cpp id="jlwm59"
seen[2] > 0
```

False

Mark:

```cpp id="jlwm60"
seen[2] = 1;
```

Map:

```text id="jlwm61"
{3,2}
```


### Frequency = 1

Check:

```cpp id="jlwm62"
seen[1] > 0
```

False

Mark:

```cpp id="jlwm63"
seen[1] = 1;
```

Map:

```text id="jlwm64"
{3,2,1}
```

No duplicate frequency found.

Return:

```text id="jlwm65"
true
```


---

## Time Complexity

```text id="jlwm67"
O(n)
```

* One pass for frequency counting.
* One pass over hashmap.


## Space Complexity

```text id="jlwm68"
O(n)
```

For storing frequencies.
