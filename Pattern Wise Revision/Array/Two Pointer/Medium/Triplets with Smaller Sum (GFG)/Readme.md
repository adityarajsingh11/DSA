
# 📝 GFG - Triplets with Smaller Sum

### GFG Link

[Triplets with Smaller Sum](https://www.geeksforgeeks.org/problems/count-triplets-with-sum-smaller-than-x/1)

---

# Problem Statement

Hume ek array `nums` aur ek integer `sum` diya gaya hai.

Hume **aise triplets count karne hain** jinka sum given `sum` se **strictly smaller** ho.

Mathematically:

```text
nums[i] + nums[j] + nums[k] < sum
```

### Example

```text
nums = [-2, 0, 1, 3]
sum = 2
```

Possible triplets:

```text
-2 + 0 + 1 = -1  < 2  ✓
-2 + 0 + 3 =  1  < 2  ✓
-2 + 1 + 3 =  2  < 2  ✗
 0 + 1 + 3 =  4  < 2  ✗
```

Answer:

```text
2
```

---

# Core Concept ⭐

Is problem ka main concept hai:

> **Sorting + Fix one element + Two Pointers + Counting multiple pairs at once**

Ye 3Sum problems ka hi ek variation hai.

```text
3Sum
  ↓
Fix nums[i]
  ↓
Find nums[left] + nums[right]
  ↓
But yahan exact sum nahi chahiye
  ↓
Sirf check: currSum < target?
```

---

# Step 1: Sort the Array

```cpp
sort(nums.begin(), nums.end());
```



Example:

```text
[-2, 3, 0, 1]

      ↓ sort

[-2, 0, 1, 3]
```

Sorting sabse important hai because isse hum ek saath multiple triplets count kar sakte hain.

---

# Step 2: Fix First Element

```cpp
for(int i = 0; i < n - 2; i++)
```

`nums[i]` ko first element fix karte hain.

```text
        i
        ↓
[-2, 0, 1, 3]
```

Remaining elements ke liye:

```cpp
int left = i + 1;
int right = n - 1;
```

Diagram:

```text
        i   left          right
        ↓    ↓              ↓
[-2,    0,    1,            3]
```

---

# Step 3: Current Sum

```cpp
int currSum = nums[i] + nums[left] + nums[right];
```

Example:

```text
nums[i]     = -2
nums[left]  = 0
nums[right] = 3

currSum = -2 + 0 + 3
        = 1
```

Now check:

```text
1 < target?
```

---

# ⭐ Most Important Concept

Suppose sorted array hai:

```text
[-2, 0, 1, 3, 4, 5]
```

Suppose:

```text
i = -2
left = 0
right = 5
target = 5
```

Current sum:

```text
-2 + 0 + 5 = 3
```

Since:

```text
3 < 5
```

Ab **sirf ek triplet** count nahi karenge.

Because `right` se left tak ke **saare elements** `left` ke saath valid honge.

Why?

Array sorted hai:

```text
        left              right
          ↓                 ↓
[-2,      0, 1, 3, 4,      5]
```

We know:

```text
-2 + 0 + 5 < 5
```

Agar `5` ki jagah usse smaller elements le:

```text
-2 + 0 + 4 < 5
-2 + 0 + 3 < 5
-2 + 0 + 1 < 5
```

Sab valid honge.

So valid pairs are:

```text
(left, left+1)
(left, left+2)
...
(left, right)
```

Number of pairs:

```text
right - left
```

Therefore:

```cpp
count += right - left;
```

🔥 **Ye is problem ki sabse important line hai.**

---

# Why `right - left`?

Suppose:

```text
left = 1
right = 5
```

Positions:

```text
1   2   3   4   5
↑               ↑
left           right
```

Valid choices for third element:

```text
2
3
4
5
```

Total:

```text
5 - 1 = 4
```

Therefore:

```cpp
count += right - left;
```

---

# Step 4: `left++`

When:

```cpp
if(currSum < sum)
```

we do:

```cpp
count += right - left;
left++;
```

Why `left++`?

Current `left` ke saath saare valid pairs already count ho gaye.

So next possible `left` par move karo.

```text
currSum < target
       ↓
count all pairs
       ↓
    left++
```

---

# Step 5: `currSum >= sum`

Tumhare code mein:

```cpp
else {
    right--;
}
```

Why?

Agar:

```text
currSum >= target
```

to current sum valid nahi hai.

Since array sorted hai, sum ko kam karna hoga.

So:

```text
right--
```

Example:

```text
target = 5

currSum = 7
```

Need smaller sum.

```text
right--
```

Right pointer smaller value par jayega.

---

# Rule

```text
currSum < target
        ↓
count += right - left
        ↓
left++

currSum >= target
        ↓
right--
```

Notice yahan `currSum == target` bhi invalid hai because question asks:

```text
sum < target
```

not:

```text
sum <= target
```

---

# Complete Code

```cpp
class Solution {
public:
    int countTriplets(int sum, vector<int>& nums) {

        // Step 1: Sort
        sort(nums.begin(), nums.end());

        int n = nums.size();
        int count = 0;

        // Step 2: Fix first element
        for(int i = 0; i < n - 2; i++) {

            int left = i + 1;
            int right = n - 1;

            // Step 3: Two pointers
            while(left < right) {

                int currSum = nums[i] + nums[left] + nums[right];

                if(currSum < sum) {

                    // All elements from left+1 to right
                    // will also form a valid triplet
                    count += right - left;

                    left++;
                }
                else {
                    right--;
                }
            }
        }

        return count;
    }
};
```

---

# 🔍 Detailed Dry Run

Input:

```text
nums = [-2, 0, 1, 3]
sum = 2
```

Already sorted:

```text
[-2, 0, 1, 3]
```

Initial:

```text
count = 0
```

---

## i = 0

```text
  i   left       right
  ↓    ↓           ↓
[-2,   0,   1,     3]
```

Current:

```text
currSum = -2 + 0 + 3
        = 1
```

Check:

```text
1 < 2 ✓
```

Therefore:

```cpp
count += right - left;
```

```text
count += 3 - 1
       += 2
```

Why 2?

Because these two triplets are valid:

```text
[-2, 0, 1]
[-2, 0, 3]
```

Now:

```cpp
left++;
```

So:

```text
        i       left   right
        ↓        ↓      ↓
[-2,     0,      1,     3]
```

---

### Next iteration

```text
currSum = -2 + 1 + 3
        = 2
```

Check:

```text
2 < 2 ✗
```

So:

```cpp
right--;
```

Now:

```text
        i      left
        ↓       ↓
[-2,    0,      1,     3]
                ↑
              right
```

`left == right`, loop stops.

---

## i = 1

```text
          i   left   right
          ↓    ↓      ↓
[-2,      0,   1,      3]
```

Current:

```text
currSum = 0 + 1 + 3
        = 4
```

Check:

```text
4 < 2 ✗
```

So:

```cpp
right--;
```

Now:

```text
left == right
```

Stop.

---

## Final Answer

```text
count = 2
```

Valid triplets:

```text
[-2, 0, 1]
[-2, 0, 3]
```

---

# 📊 Dry Run Table

| `i` | `left` | `right` | `currSum` | Condition | Count | Move      |
| --: | -----: | ------: | --------: | --------- | ----: | --------- |
|   0 |      1 |       3 |         1 | `1 < 2` ✓ |     2 | `left++`  |
|   0 |      2 |       3 |         2 | `2 < 2` ✗ |     2 | `right--` |
|   1 |      2 |       3 |         4 | `4 < 2` ✗ |     2 | `right--` |

Final:

```text
answer = 2
```

---

# 🧠 Why We Don't Store the Triplets?

3Sum mein:

```cpp
res.push_back({...});
```

karna padta tha because humein **triplets return** karne the.

Yahan question sirf pooch raha hai:

> Kitne triplets hain?

So:

```cpp
count
```

enough hai.

We don't need to store every triplet.

---


# 🔥 Difference: 3Sum Problems

Ab tak ke 3 questions ko ek saath yaad rakho:

| Problem                       | Goal                  |
| ----------------------------- | --------------------- |
| **3Sum**                      | Sum exactly `0`       |
| **3Sum Closest**              | Sum target ke closest |
| **Triplets with Smaller Sum** | Sum `< target`        |

### 3Sum

```text
sum == target
→ triplet store
```

### 3Sum Closest

```text
distance = |target - sum|
→ closest sum store
```

### Smaller Sum

```text
sum < target
→ count += right-left
```
---

# ⏱️ Complexity

### Time

Sorting:

```text
O(n log n)
```

Two-pointer loops:

```text
O(n²)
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

