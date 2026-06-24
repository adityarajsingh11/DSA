# Find the Highest Altitude (LeetCode 1732)

## Problem Summary

A biker starts at altitude:

```text id="9uz4m7"
0
```

You are given an array `gain` where:

```text id="s76iw4"
gain[i]
```

represents the net altitude change between points.

Find the highest altitude reached by the biker.

---

## Example

Input:

```text id="wstl2c"
gain = [-5,1,5,0,-7]
```

Altitude changes:

```text id="a8o31w"
Start = 0

0 + (-5) = -5
-5 + 1   = -4
-4 + 5   = 1
1 + 0    = 1
1 + (-7) = -6
```

Altitudes:

```text id="eg7k71"
[0,-5,-4,1,1,-6]
```

Output:

```text id="txsy7v"
1
```

---


# Key Observation

Current altitude depends on:

```text id="h0j6k4"
Previous altitude + current gain
```

So we continuously build a running sum.

---

# Approach

### Step 1

Start altitude:

```cpp id="9ad2fd"
0
```

Store it in the altitude array.



### Step 2

Compute all altitudes.

```cpp id="2l4o2f"
sum += gain[i];
```

Store:

```cpp id="u6h24v"
altitude.push_back(sum);
```



### Step 3

Traverse altitude array and find maximum.

```cpp id="pupn9o"
maxi = max(maxi, altitude[i]);
```

---

# Dry Run

Input:

```text id="2oc8hp"
gain = [-5,1,5,0,-7]
```

Initially:

```text id="xv5d5r"
altitude = [0]
sum = 0
```


### i = 0

```text id="zpj2sx"
sum = -5
```

Altitude:

```text id="wzwnja"
[0,-5]
```


### i = 1

```text id="q7w9hl"
sum = -4
```

Altitude:

```text id="3tmihj"
[0,-5,-4]
```


### i = 2

```text id="0xv4aq"
sum = 1
```

Altitude:

```text id="z7s5z0"
[0,-5,-4,1]
```


### i = 3

```text id="g7s0y8"
sum = 1
```

Altitude:

```text id="ij83i0"
[0,-5,-4,1,1]
```


### i = 4

```text id="n7fny5"
sum = -6
```

Altitude:

```text id="snl9eu"
[0,-5,-4,1,1,-6]
```


### Find Maximum

```text id="n4mjlwm"
max([0,-5,-4,1,1,-6])

= 1
```

Output:

```text id="p69tz7"
1
```

---

# Code Improvement

You don't need an extra vector.

Use only running sum and maximum.

```cpp id="4ih75g"
class Solution {
public:
    int largestAltitude(vector<int>& gain) {

        int sum = 0;
        int maxi = 0;

        for(int i = 0; i < gain.size(); i++)
        {
            sum += gain[i];
            maxi = max(maxi, sum);
        }

        return maxi;
    }
};
```



## Why Better?

```text id="vwjlwm"
No altitude vector needed.

Store only:
1. Current altitude (sum)
2. Highest altitude (maxi)
```

---

## Time Complexity

```text id="q2h31o"
O(n)
```


## Space Complexity

```text id="zn6m3v"
O(1)
```

---
