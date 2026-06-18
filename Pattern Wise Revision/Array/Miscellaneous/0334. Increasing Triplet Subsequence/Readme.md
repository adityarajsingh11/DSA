# Increasing Triplet Subsequence (LeetCode 334)

## Problem Summary

Given an integer array `nums`, return `true` if there exists a triplet of indices:

```text
i < j < k
```

such that:

```text
nums[i] < nums[j] < nums[k]
```

Otherwise, return `false`.

---

## Example 1

Input:

```text
nums = [1,2,3,4,5]
```

Output:

```text
true
```

Explanation:

```text
1 < 2 < 3
```

An increasing triplet exists.

---

## Example 2

Input:

```text
nums = [5,4,3,2,1]
```

Output:

```text
false
```

Explanation:

```text
No increasing triplet exists.
```

---

# Solution 1: Prefix Minimum + Suffix Maximum

## Idea

For every element `nums[i]`, check:

```text
Is there a smaller element on the left?
Is there a greater element on the right?
```

If yes:

```text
left < nums[i] < right
```

Then triplet exists.



## Approach

### Step 1

Create:

```text
leftMin[i]
```

Stores the minimum element from:

```text
0 to i
```

### Step 2

Create:

```text
rightMax[i]
```

Stores the maximum element from:

```text
i to n-1
```

### Step 3

For every middle element:

```cpp
leftMin[i-1] < nums[i]
&&
nums[i] < rightMax[i+1]
```

If true:

```text
Triplet exists
```

## Dry Run

```

nums      = [2, 1, 5, 0, 4, 6]

leftMin   = [2, 1, 1, 0, 0, 0]
rightMax  = [6, 6, 6, 6, 6, 6]

                 ↑
              nums[2]=5

left side smallest  = 1
right side largest  = 6

1 < 5 < 6

```

## Code

```cpp
class Solution {
public:
    bool increasingTriplet(vector<int>& nums) {

        int n = nums.size();

        vector<int> leftMin(n);
        vector<int> rightMax(n);

        leftMin[0] = nums[0];

        for(int i = 1; i < n; i++)
        {
            leftMin[i] = min(leftMin[i - 1], nums[i]);
        }

        rightMax[n - 1] = nums[n - 1];

        for(int i = n - 2; i >= 0; i--)
        {
            rightMax[i] = max(rightMax[i + 1], nums[i]);
        }

        for(int i = 1; i < n - 1; i++)
        {
            if(leftMin[i - 1] < nums[i] &&
               nums[i] < rightMax[i + 1])
            {
                return true;
            }
        }

        return false;
    }
};
```

## Complexity

```text
Time  : O(n)
Space : O(n)
```

---

# Solution 2: Greedy (Optimal)

## Idea

Maintain:

```text
first  = smallest element
second = second smallest element
```

If we find:

```text
current > second
```

Then:

```text
first < second < current
```

Triplet exists.


## Approach

### Initially

```text
first  = INF
second = INF
```

### Traverse Array

If:

```cpp
nums[i] <= first
```

Update:

```text
first
```

Else if:

```cpp
nums[i] <= second
```

Update:

```text
second
```

Else:

```text
nums[i] > second
```

Triplet found.

## Code

```cpp
class Solution {
public:
    bool increasingTriplet(vector<int>& nums) {

        int first = INT_MAX;
        int second = INT_MAX;

        for(int i = 0; i < nums.size(); i++)
        {
            if(nums[i] <= first)
            {
                first = nums[i];
            }
            else if(nums[i] <= second)
            {
                second = nums[i];
            }
            else
            {
                return true;
            }
        }

        return false;
    }
};
```


## Dry Run

Input:

```text
nums = [2,1,5,0,4,6]
```

| Current | first | second |
| ------- | ----- | ------ |
| 2       | 2     | INF    |
| 1       | 1     | INF    |
| 5       | 1     | 5      |
| 0       | 0     | 5      |
| 4       | 0     | 4      |
| 6       | 0     | 4      |

Since:

```text
6 > second(4)
```

We have:

```text
0 < 4 < 6
```

Return:

```text
true
```

---

# Complexity Comparison

| Method                  | Time | Space |
| ----------------------- | ---- | ----- |
| Prefix Min + Suffix Max | O(n) | O(n)  |
| Greedy (Optimal)        | O(n) | O(1)  |


