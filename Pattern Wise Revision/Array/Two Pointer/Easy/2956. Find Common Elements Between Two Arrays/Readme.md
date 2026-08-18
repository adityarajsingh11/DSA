# LeetCode 2956 — Find Common Elements Between Two Arrays

**Question Link:**
[https://leetcode.com/problems/find-common-elements-between-two-arrays/](https://leetcode.com/problems/find-common-elements-between-two-arrays/)

# Problem Summary

You are given two arrays:

```text
nums1
nums2
```

You need to return:

```text
[answer1, answer2]
```

Where:

* `answer1` = number of elements in `nums1` that also appear in `nums2`
* `answer2` = number of elements in `nums2` that also appear in `nums1`

**Important:** duplicates count.

---

## Example

```text
nums1 = [4,3,2,3,1]
nums2 = [2,2,5,2,3,6]
```

### For `nums1`

Elements that exist in `nums2`:

```text
4 ❌
3 ✅
2 ✅
3 ✅
1 ❌
```

So:

```text
answer1 = 3
```

### For `nums2`

```text
2 ✅
2 ✅
5 ❌
2 ✅
3 ✅
6 ❌
```

So:

```text
answer2 = 4
```

Output:

```text
[3,4]
```

---

# Why Sorting?

Initially:

```text
nums1 = [4,3,2,3,1]
nums2 = [2,2,5,2,3,6]
```

After sorting:

```text
nums1 = [1,2,3,3,4]
nums2 = [2,2,2,3,5,6]
```

Now we can use two pointers.

```text
i → nums1
j → nums2
```

---

# Two Pointer Logic

### Case 1

```cpp
if(nums1[i] < nums2[j])
```

Example:

```text
nums1[i] = 1
nums2[j] = 2
```

Since `1` is smaller, it cannot match the current `2`.

So:

```cpp
i++;
```


### Case 2

```cpp
else if(nums1[i] > nums2[j])
```

Example:

```text
nums1[i] = 4
nums2[j] = 6
```

Here `6` is larger.

So:

```cpp
j++;
```

### Case 3 — Common Element

```cpp
else
```

Means:

```text
nums1[i] == nums2[j]
```

We found a common value.

Example:

```text
nums1[i] = 2
nums2[j] = 2
```

Now we count how many times `2` occurs in both arrays.

---

# Why Count Frequency?

Suppose:

```text
nums1 = [1,2,2,2,3]
nums2 = [2,2,5]
```

Common value:

```text
2
```

Frequency:

```text
nums1 → 3

nums2 → 2
```

For `answer1`:

```text
nums1 has 3 occurrences of 2
```

So:

```text
ans1 += 3
```

For `answer2`:

```text
nums2 has 2 occurrences of 2
```

So:

```text
ans2 += 2
```

That's why we cannot simply do:

```cpp
ans1++;
ans2++;
```

---

# Important Part of Your Code

```cpp
int value = nums1[i];

int count1 = 0;
int count2 = 0;
```

Save the common value and count its frequency.becoz wo dono array m mil rha h 

### Count in nums1

```cpp
while(i < nums1.size() && nums1[i] == value)
{
    count1++;
    i++;
}
```

### Count in nums2

```cpp
while(j < nums2.size() && nums2[j] == value)
{
    count2++;
    j++;
}
```

Then:

```cpp
ans1 += count1;
ans2 += count2;
```

---

# Complete Dry Run

Input:

```text
nums1 = [4,3,2,3,1]

nums2 = [2,2,5,2,3,6]
```

### After sorting

```text
nums1 = [1,2,3,3,4]
nums2 = [2,2,2,3,5,6]
```

Initially:

```text
i = 0
j = 0
ans1 = 0
ans2 = 0
```


### Step 1

```text
nums1[i] = 1
nums2[j] = 2
```

```text
1 < 2
```

So:

```cpp
i++;
```

Now:

```text
i = 1
j = 0
```

### Step 2

```text
nums1[i] = 2
nums2[j] = 2
```

Common value:

```text
2
```

Count in `nums1`:

```text
2 → 1 occurrence
```

Count in `nums2`:

```text
2 → 3 occurrences
```

Therefore:

```text
ans1 = 1
ans2 = 3
```

Now:

```text
i = 2
j = 3
```

### Step 3

```text
nums1[i] = 3
nums2[j] = 3
```

Common value:

```text
3
```

Count:

```text
nums1 → 2

nums2 → 1
```

Update:

```text
ans1 = 1 + 2 = 3

ans2 = 3 + 1 = 4
```

### Step 4

Now:

```text
nums1[i] = 4
nums2[j] = 5
```

Since:

```text
4 < 5
```

Move:

```cpp
i++;
```

Now `i` reaches the end.

Stop.



## Final Answer

```text
[3,4]
```

---

# Why This Works

Because after sorting:

```text
Smaller value → move its pointer
Equal value   → count both frequencies
Larger value  → move the other pointer
```

This guarantees that we don't unnecessarily compare every element with every other element.

---

## Time Complexity

### Sorting

```text
O(N log N + M log M)
```

where:

* `N = nums1.size()`
* `M = nums2.size()`

### Two Pointers

```text
O(N + M)
```

Therefore overall:

```text
O(N log N + M log M)
```


## Space Complexity

Ignoring the sorting implementation's internal stack:

```text
O(1)
```

because we only use:

```text
i
j
ans1
ans2
count1
count2
```

and modify the arrays in-place.
