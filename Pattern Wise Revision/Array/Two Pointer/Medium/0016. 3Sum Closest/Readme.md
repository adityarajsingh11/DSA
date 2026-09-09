# 📝 LeetCode 16 - 3Sum Closest

### LeetCode Link

[3Sum Closest](https://leetcode.com/problems/3sum-closest/)

### GFG Link

[Three Sum Closest](https://www.geeksforgeeks.org/problems/three-sum-closest/1)

---

# Problem Statement

Hume array `nums` aur ek `target` diya hai.

Hume **3 different elements** choose karne hain jinka sum `target` ke **sabse close** ho.

Return karna hai:

> **3 elements ka closest sum**

### Example

```text
nums = [-1, 2, 1, -4]
target = 1
```

Possible triplets:

```text
-1 + 2 + 1  = 2
-1 + 2 - 4  = -3
-1 + 1 - 4  = -4
 2 + 1 - 4  = -1
```

Target:

```text
1
```

Closest sum:

```text
2
```

Because:

```text
|1 - 2| = 1
```

---

# Core Concept ⭐

Same concept as **3Sum**, but ek important difference hai:

### 3Sum

```text
3 numbers ka sum = 0
```

### 3Sum Closest

```text
3 numbers ka sum = target ke closest
```

Is problem mein exact sum milna zaroori nahi hai.

---

# Main Approach

Hum use karenge:

```text
Sorting
   ↓
Fix one element
   ↓
Two Pointers
   ↓
Closest sum maintain karo
```

Mathematically:

```text
nums[i] + nums[left] + nums[right]
```

ko `target` ke saath compare karenge.

---

# Step 1: Sort the Array

```cpp
sort(nums.begin(), nums.end());
```

Example:

```text
[-1, 2, 1, -4]

       ↓ sort

[-4, -1, 1, 2]
```

Sorting important hai because two pointers ko intelligently move karna hai.

---

# Step 2: Initial Answer

Tumhare code mein:

```cpp
int ans = nums[0] + nums[1] + nums[2];
```

Hum initially first 3 elements ka sum maan lete hain as the closest answer.

Example:

```text
nums = [-4, -1, 1, 2]

ans = -4 + (-1) + 1
    = -4
```

Baad mein agar koi better/closer sum mila, `ans` update hoga.

---

# Step 3: Fix `i`

```cpp
for(int i = 0; i < n - 2; i++)
```

`nums[i]` ko first element fix karenge.

```text
        i
        ↓
[-4, -1, 1, 2]
```

Remaining two elements ke liye:

```cpp
int left = i + 1;
int right = n - 1;
```

Diagram:

```text
        i      left          right
        ↓       ↓              ↓
[-4,    -1,     1,             2]
```

---

# Step 4: Current Sum

```cpp
int curr = nums[i] + nums[left] + nums[right];
```

Example:

```text
nums[i]     = -4
nums[left]  = 1
nums[right] = 2

curr = -4 + 1 + 2
     = -1
```

Now check:

```text
curr target ke kitna close hai?
```

---

# ⭐ Step 5: Closest Check

Most important line:

```cpp
if(abs(target - curr) < abs(target - ans)) {
    ans = curr;
}
```

Why `abs()`?

Because humein **distance** check karna hai.

Example:

```text
target = 5

curr = 3
distance = |5 - 3| = 2
```

Another sum:

```text
curr = 7
distance = |5 - 7| = 2
```

Dono equally close hain.

So:

```text
distance = |target - sum|
```

Jiska distance minimum → woh closest answer.

---

# ⭐ Same Distance Case

Tumhare code mein:

```cpp
else if(abs(target - curr) == abs(target - ans)) {
    ans = max(ans, curr);
}
```

Ye GFG ke tie-breaking requirement ke liye important hai.

Agar dono sums target se equally close hain:

```text
target = 5

curr = 3
ans  = 7
```

Distances:

```text
|5 - 3| = 2
|5 - 7| = 2
```

Dono same distance par hain.

Then:

```cpp
ans = max(ans, curr);
```

means **larger sum choose karo**.

So answer:

```text
7
```

---

# Step 6: Two Pointer Movement ⭐

Now:

```cpp
if(curr < target) {
    left++;
}
else if(curr > target) {
    right--;
}
else {
    return curr;
}
```

## Case 1: `curr < target`

Example:

```text
target = 5
curr = 2
```

Humein sum increase karna hai.

Array sorted hai:

```text
small → large
```

So:

```cpp
left++;
```

Because `left` ko right ki taraf move karne par larger value milegi.

```text
curr < target
      ↓
   left++
```


## Case 2: `curr > target`

Example:

```text
target = 5
curr = 8
```

Humein sum decrease karna hai.

`right` ko left ki taraf move karne par smaller value milegi.

```cpp
right--;
```

So:

```text
curr > target
      ↓
   right--
```


## Case 3: `curr == target`

```cpp
else {
    return curr;
}
```

Agar:

```text
curr == target
```

to distance:

```text
|target - curr| = 0
```

Isse closer kuch ho hi nahi sakta.

So immediately return.

---

# 🔥 Golden Rule

```text
curr < target  → left++

curr > target  → right--

curr == target → return
```

And before moving pointers:

```text
closest answer update karo
```

---

# 🔍 Detailed Dry Run

Let's take:

```text
nums = [-1, 2, 1, -4]
target = 1
```

### Sort

```text
[-4, -1, 1, 2]
```

Initial:

```text
ans = -4 + (-1) + 1
    = -4
```

---

## `i = 0`

```text
i
↓
[-4, -1, 1, 2]
```

```text
left = 1
right = 3
```

### Iteration 1

```text
        i   left        right
        ↓    ↓            ↓
[-4,   -1,   1,           2]
```

Current sum:

```text
curr = -4 + (-1) + 2
     = -3
```

Target:

```text
1
```

Distance:

```text
|1 - (-3)| = 4
```

Current `ans = -4`:

```text
|1 - (-4)| = 5
```

So `-3` is closer.

```text
ans = -3
```

Now:

```text
curr < target
-3 < 1
```

Therefore:

```text
left++
```

---

### Iteration 2

```text
          i       left right
          ↓        ↓    ↓
[-4,    -1,        1,   2]
```

```text
curr = -4 + 1 + 2
     = -1
```

Distance:

```text
|1 - (-1)| = 2
```

Current ans:

```text
ans = -3

|1 - (-3)| = 4
```

`-1` is closer.

```text
ans = -1
```

Again:

```text
curr < target
-1 < 1
```

So:

```text
left++
```

Now:

```text
left == right
```

Stop.

---

## `i = 1`

```text
[-4, -1, 1, 2]
      ↑
      i
```

```text
left = 2
right = 3
```

Current:

```text
curr = -1 + 1 + 2
     = 2
```

Distance:

```text
|1 - 2| = 1
```

Previous:

```text
|1 - (-1)| = 2
```

So:

```text
ans = 2
```

Now:

```text
curr > target
2 > 1
```

Therefore:

```text
right--
```

Now:

```text
left == right
```

Stop.

Final:

```text
ans = 2
```

---

# 📊 Dry Run Table

| `i` | `left` | `right` | `curr` | Target | Action    | `ans` |
| --: | -----: | ------: | -----: | -----: | --------- | ----: |
|   0 |      1 |       3 |     -3 |      1 | `left++`  |    -3 |
|   0 |      2 |       3 |     -1 |      1 | `left++`  |    -1 |
|   1 |      2 |       3 |      2 |      1 | `right--` |     2 |

Final answer:

```text
2
```

---

# 🧠 Why `ans` Update Happens Before Pointer Movement?

Tumhare code mein:

```cpp
int curr = ...;

// Check closest
if(...) {
    ans = curr;
}

// Then move pointers
if(curr < target) {
    left++;
}
```

Ye order correct hai.

Pehle current combination check karo:

```text
current combination
       ↓
Is it closer?
       ↓
Update ans
       ↓
Move pointer
```

Agar pehle pointer move kar diya, to current combination ko properly process nahi karoge.

---

# Difference: 3Sum vs 3Sum Closest

| 3Sum                            | 3Sum Closest                          |
| ------------------------------- | ------------------------------------- |
| Target generally `0`            | Target given hota hai                 |
| Exact sum chahiye               | Closest sum chahiye                   |
| Valid triplets store karte hain | Sirf closest sum store karte hain     |
| Duplicate skip important        | Usually duplicate skip necessary nahi |
| `sum == target` → answer        | `sum == target` → immediately return  |
| `sum < target` → left++         | `sum < target` → left++               |
| `sum > target` → right--        | `sum > target` → right--              |

---

# Complete Code

```cpp
class Solution {
public:
    int threeSumClosest(vector<int>& nums, int target) {

        // Step 1: Sort
        sort(nums.begin(), nums.end());

        int n = nums.size();

        // Initial closest sum
        int ans = nums[0] + nums[1] + nums[2];

        // Fix first element
        for(int i = 0; i < n - 2; i++) {

            int left = i + 1;
            int right = n - 1;

            while(left < right) {

                // Current 3 elements sum
                int curr = nums[i] + nums[left] + nums[right];

                // Check if current sum is closer
                if(abs(target - curr) < abs(target - ans)) {
                    ans = curr;
                }

                // Same distance → choose larger sum
                else if(abs(target - curr) == abs(target - ans)) {
                    ans = max(ans, curr);
                }

                // Move pointers
                if(curr < target) {
                    left++;
                }
                else if(curr > target) {
                    right--;
                }
                else {
                    // Exact target found
                    return curr;
                }
            }
        }

        return ans;
    }
};
```

---

# ⏱️ Complexity

### Time

Sorting:

```text
O(n log n)
```

For every `i`, two pointers:

```text
O(n)
```

Overall:

```text
O(n²)
```

### Space

Extra space:

```text
O(1)
```

apart from the sorting implementation's stack.
