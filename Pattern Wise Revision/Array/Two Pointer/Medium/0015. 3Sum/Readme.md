
# 📝 LeetCode 15 - 3Sum
### LeetCode Link

[3Sum](https://leetcode.com/problems/3sum/)

### GFG Link

Same: [3Sum](https://www.geeksforgeeks.org/problems/three-sum/1)

Similar: [Find Triplets with Zero Sum](https://www.geeksforgeeks.org/problems/find-triplets-with-zero-sum/1)

Similar: [Triplet Sum in Array](https://www.geeksforgeeks.org/problems/triplet-sum-in-array-1587115621/1)


---

# Problem Statement

Given an integer array `nums`, find **all unique triplets**:

```text
[a, b, c]
```

such that:

```text
a + b + c = 0
```

### Example

```text
nums = [-1, 0, 1, 2, -1, -4]
```

Valid triplets:

```text
[-1, -1, 2]  → -1 + -1 + 2 = 0
[-1,  0, 1]  → -1 +  0 + 1 = 0
```

Answer:

```text
[[-1,-1,2], [-1,0,1]]
```

### Important

Duplicate triplets nahi chahiye.

For example:

```text
[-1,0,1]
[-1,0,1]
```

sirf ek baar answer mein aayega.

---

# Core Concept ⭐

## Sorting + Two Pointers

3Sum ko hum **2Sum problem** mein convert karenge.

Suppose:

```text
a + b + c = 0
```

Agar `a` fix kar diya:

```text
b + c = -a
```

So:

```text
target = 0 - a
```

Ab humein array mein **2 numbers find karne hain jinka sum = target**.

Iske liye:

```text
i        left                right
↓         ↓                    ↓
[-4, -1, -1, 0, 1, 2]
```

* `i` → first number fix karega
* `left` → second number
* `right` → third number

---

# Step 1: Array Sort Karo

```cpp
sort(nums.begin(), nums.end());
```

### Important clarification

`nums` yahan **vector** hai, normal C++ array nahi.

```cpp
vector<int>& nums
```

Isliye:

```cpp
sort(nums.begin(), nums.end());
```

use karte hain.

Sorting ke baad:

```text
[-1, 0, 1, 2, -1, -4]

        ↓ sort

[-4, -1, -1, 0, 1, 2]
```

Sorting se two-pointer technique possible hoti hai.

---

# Step 2: `i` ko Fix Karo

```cpp
for (int i = 0; i < n - 2; i++)
```

Hum `i` ko first element maanenge.

Example:

```text
i
↓
[-4, -1, -1, 0, 1, 2]
```

Then:

```text
left = i + 1
right = n - 1
```

So:

```text
i     left                 right
↓      ↓                     ↓
[-4,  -1,  -1,  0,  1,      2]
```

---

# Step 3: Target Calculate Karo

Tumhare code mein:

```cpp
int target = 0;
int ans = target - nums[i];
```

Since:

```text
nums[i] + nums[left] + nums[right] = 0
```

Therefore:

```text
nums[left] + nums[right] = -nums[i]
```

So:

```cpp
ans = 0 - nums[i];
```

For example:

```text
nums[i] = -4

ans = 0 - (-4)
    = 4
```

Ab humein `left + right = 4` find karna hai.

---

# Step 4: Two Pointers

```cpp
while (left < right)
```

Har iteration mein:

```cpp
int sum = nums[left] + nums[right];
```

Then 3 cases.

---

## Case 1: `sum == ans`

```cpp
if (sum == ans)
```

Matlab humein required pair mil gaya.

Example:

```text
nums[i] = -1
nums[left] = 0
nums[right] = 1
```

Then:

```text
-1 + 0 + 1 = 0
```

So:

```cpp
res.push_back({nums[i], nums[left], nums[right]});
```

Answer mein add:

```text
[-1, 0, 1]
```

---

# Step 5: Duplicate Skip Karna ⭐

3Sum ka very important part.

Suppose:

```text
[-1, -1, 0, 1, 1]
```

Agar same value dobara use hui, duplicate answer aa sakta hai.

### Duplicate `i` skip

```cpp
if (i > 0 && nums[i] == nums[i - 1])
    continue;
```

Example:

```text
[-4, -1, -1, 0, 1, 2]
      ↑   ↑
      i  previous i
```

Agar:

```text
nums[i] == nums[i-1]
```

to same triplets dobara generate honge.

Isliye:

```cpp
continue;
```


## Duplicate `left` skip

```cpp
while (left < right && nums[left] == nums[left + 1])
    left++;
```

Example:

```text
[-1, 0, 0, 0, 1]
     ↑  ↑
   left duplicate
```

Same `left` value se same triplet banega.

So duplicate skip.

## Duplicate `right` skip

```cpp
while (left < right && nums[right] == nums[right - 1])
    right--;
```

Same reason.

---

# Step 6: Pointers Move Karo

Pair milne ke baad:

```cpp
left++;
right--;
```

Why?

Because current pair already use ho chuka hai.

```text
       left       right
        ↓          ↓
[-4, -1, 0, 1, 2, 3]
```

Next possible pair:

```text
          left   right
           ↓      ↓
[-4, -1, 0, 1, 2, 3]
```

---

# If `sum < ans`

```cpp
else if (sum < ans) {
    left++;
}
```

Because array sorted hai.

Suppose:

```text
target = 3

left = 0
right = 2

sum = 2
```

Humein sum increase karna hai.

Sorted array mein:

```text
left++
```

karne se value increase hogi.

So:

```text
sum < target
      ↓
   left++
```

---

# If `sum > ans`

```cpp
else {
    right--;
}
```

Suppose:

```text
target = 3
sum = 5
```

Sum kam karna hai.

Sorted array mein right ko left ki taraf move karne se smaller value milegi.

So:

```text
sum > target
      ↓
   right--
```

### Golden Rule ⭐

```text
sum < target → left++

sum > target → right--

sum == target → answer + left++ + right--
```

---

# 🔥 Complete Code

```cpp
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {

        // Step 1: Sort
        sort(nums.begin(), nums.end());

        int n = nums.size();
        vector<vector<int>> res;

        // Step 2: Fix first element
        for (int i = 0; i < n - 2; i++) {

            // Skip duplicate first element
            if (i > 0 && nums[i] == nums[i - 1])
                continue;

            // Required pair sum
            int ans = 0 - nums[i];

            int left = i + 1;
            int right = n - 1;

            // Step 3: Two pointers
            while (left < right) {

                int sum = nums[left] + nums[right];

                if (sum == ans) {

                    // Triplet found
                    res.push_back({
                        nums[i],
                        nums[left],
                        nums[right]
                    });

                    // Skip duplicate left values
                    while (left < right &&
                           nums[left] == nums[left + 1])
                        left++;

                    // Skip duplicate right values
                    while (left < right &&
                           nums[right] == nums[right - 1])
                        right--;

                    left++;
                    right--;
                }

                else if (sum < ans) {
                    left++;
                }

                else {
                    right--;
                }
            }
        }

        return res;
    }
};
```

---

# 🔍 Detailed Dry Run

Input:

```text
nums = [-1, 0, 1, 2, -1, -4]
```

### After sorting:

```text
[-4, -1, -1, 0, 1, 2]
```

---

## `i = 0`

```text
i
↓
[-4, -1, -1, 0, 1, 2]
```

```text
nums[i] = -4
target = 0 - (-4) = 4
```

Pointers:

```text
        left             right
          ↓                ↓
[-4, -1, -1, 0, 1, 2]
```

### Iteration 1

```text
sum = -1 + 2
    = 1
```

```text
1 < 4
```

So:

```cpp
left++;
```

---

### Iteration 2

```text
        left          right
          ↓             ↓
[-4, -1, -1, 0, 1, 2]
```

```text
sum = -1 + 2 = 1
```

Again:

```text
1 < 4
```

`left++`

---

### Iteration 3

```text
             left      right
               ↓         ↓
[-4, -1, -1, 0, 1, 2]
```

```text
sum = 0 + 2 = 2
```

Still:

```text
2 < 4
```

`left++`

---

### Iteration 4

```text
                  left  right
                    ↓     ↓
[-4, -1, -1, 0, 1, 2]
```

```text
sum = 1 + 2 = 3
```

```text
3 < 4
```

`left++`

Now:

```text
left == right
```

Stop.

No answer for `i = 0`.

---

## `i = 1`

```text
        i
        ↓
[-4, -1, -1, 0, 1, 2]
```

```text
nums[i] = -1
target = 0 - (-1)
       = 1
```

Pointers:

```text
             left       right
               ↓          ↓
[-4, -1, -1, 0, 1, 2]
```

### Iteration 1

```text
sum = -1 + 2
    = 1
```

Target bhi `1`.

So:

```text
-1 + (-1) + 2 = 0
```

Add:

```text
[-1, -1, 2]
```

Then:

```cpp
left++;
right--;
```

Pointers:

```text
                  left right
                    ↓   ↓
[-4, -1, -1, 0, 1, 2]
```

---

### Next pair

```text
sum = 0 + 1
    = 1
```

Again target `1`.

So:

```text
-1 + 0 + 1 = 0
```

Add:

```text
[-1, 0, 1]
```

Pointers move:

```text
left++
right--
```

Now:

```text
left >= right
```

Stop.

---

# `i = 2`

```text
[-4, -1, -1, 0, 1, 2]
       ↑
       i
```

But:

```cpp
nums[i] == nums[i-1]
```

because:

```text
nums[2] = -1
nums[1] = -1
```

So:

```cpp
continue;
```

This avoids duplicate triplets.

---

# Remaining `i`

No more valid triplets.

Final:

```text
[
    [-1,-1,2],
    [-1,0,1]
]
```

---

# Why Sorting is Important?

Without sorting, we cannot confidently decide:

```text
sum < target → left++
sum > target → right--
```

Sorting gives us:

```text
small ←────────────→ large
left                 right
```

So pointer movement tells us whether to increase or decrease the sum.

---

# Why `i < n-2`?

Because we need **3 elements**:

```text
i       left       right
↓        ↓           ↓
first   second      third
```

If:

```text
i = n-2
```

then only:

```text
i, i+1
```

two positions remain.

So maximum:

```cpp
i = n-3
```

Therefore:

```cpp
i < n-2
```

---

# Complexity ⭐

### Sorting

```text
O(n log n)
```

### Two-pointer search

For every `i`, `left/right` together move at most `O(n)`.

```text
O(n²)
```

Overall:

```text
O(n log n) + O(n²)
= O(n²)
```

### Space

Ignoring the output:

```text
O(1)
```

`sort()` is in-place for the vector (with implementation-dependent recursion stack).

Including answer:

```text
O(k)
```

where `k` = number of triplets returned.
