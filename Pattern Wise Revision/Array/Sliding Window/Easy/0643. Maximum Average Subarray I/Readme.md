# Maximum Average Subarray I (LeetCode 643)

## Problem Summary

Given an integer array `nums` and an integer `k`, find the maximum average value of any contiguous subarray of size `k`.

Return the maximum average.

---

## Example

Input:

```text
nums = [1,12,-5,-6,50,3]
k = 4
```

Subarrays of size 4:

```text
[1,12,-5,-6]  -> sum = 2   -> avg = 0.5

[12,-5,-6,50] -> sum = 51  -> avg = 12.75

[-5,-6,50,3]  -> sum = 42  -> avg = 10.5
```

Output:

```text
12.75
```

---

# Key Observation

We need:

```text
Maximum average of a subarray of size k
```

Since `k` is fixed:

```text
Don't calculate every subarray from scratch.
```

Use a Sliding Window.

---

# Approach

### Step 1

Find the sum of the first `k` elements.

```cpp
for(int i = 0; i < k; i++)
{
    sum += nums[i];
}
```



### Step 2

Store it as:

```cpp
maxSum = sum;
```


### Step 3

Slide the window.

Add the new element:

```cpp
sum += nums[i];
```

Remove the old element:

```cpp
sum -= nums[i-k];
```

Update:

```cpp
maxSum = max(maxSum, sum);
```


# Dry Run

Input:

```text
nums = [1,12,-5,-6,50,3]
k = 4
```


## First Window

```text
[1,12,-5,-6]

sum = 2
maxSum = 2
```


## Slide Window

Remove:

```text
1
```

Add:

```text
50
```

New Window:

```text
[12,-5,-6,50]

sum = 51
maxSum = 51
```


## Slide Again

Remove:

```text
12
```

Add:

```text
3
```

New Window:

```text
[-5,-6,50,3]

sum = 42
maxSum = 51
```


## Final Answer

```text
maxAverage = 51 / 4

= 12.75
```

---

# Why Sliding Window?

Instead of:

```text
Recalculating sum of k elements every time
```

we do:

```text
Add new element
Remove old element
```

which saves time.

---

## Time Complexity

```text
O(n)
```

One traversal of the array.


## Space Complexity

```text
O(1)
```

No extra array used.

