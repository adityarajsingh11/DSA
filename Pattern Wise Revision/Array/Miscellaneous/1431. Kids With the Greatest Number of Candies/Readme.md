# Kids With the Greatest Number of Candies (LeetCode 1431)

## Problem Summary

Given an array `candies` where `candies[i]` represents the number of candies a child has, and an integer `extraCandies`, determine for each child whether giving all the extra candies to that child would make them have the greatest number of candies among all children.

Return a boolean array where:

```text
true  → child can have the greatest number of candies
false → child cannot have the greatest number of candies
```

---

## Example

Input:

```text
candies = [2,3,5,1,3]
extraCandies = 3
```

Maximum candies:

```text
maxi = 5
```

Check each child:

| Candies | After Adding Extra | Result |
| ------- | ------------------ | ------ |
| 2       | 5                  | true   |
| 3       | 6                  | true   |
| 5       | 8                  | true   |
| 1       | 4                  | false  |
| 3       | 6                  | true   |

Output:

```text
[true,true,true,false,true]
```

---

## Approach

### Step 1

Find the maximum number of candies in the array.

```cpp
int maxi = candies[0];

for(int i = 1; i < n; i++)
{
    maxi = max(maxi, candies[i]);
}
```

### Step 2

For every child:

```cpp
candies[i] + extraCandies
```

If:

```cpp
candies[i] + extraCandies >= maxi
```

then answer is:

```text
true
```

otherwise:

```text
false
```

---

## Key Observation

```text
A child can have the greatest number of candies if:

current candies + extraCandies >= maximum candies
```

---

## Time Complexity

```text
O(n)
```

* One pass to find maximum.
* One pass to build answer.

---

## Space Complexity

```text
O(n)
```

For storing the result array.

