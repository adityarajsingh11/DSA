# 📝 LeetCode 152 - Maximum Product Subarray

### LeetCode Link

[Maximum Product Subarray](https://leetcode.com/problems/maximum-product-subarray/)


### 🔗 GFG 

[Maximum Product Subarray ](https://www.geeksforgeeks.org/problems/maximum-product-subarray3604/1?utm_source=chatgpt.com)


---

# Problem Statement

Given an integer array `nums`, find the **contiguous subarray** that has the **largest product**, and return its product.

A subarray must contain **continuous elements**.

### Example

```text
nums = [2, 3, -2, 4]
```

Possible useful subarrays:

```text
[2]          → 2
[2,3]        → 6
[2,3,-2]     → -12
[3,-2]       → -6
[-2,4]       → -8
```

Maximum product:

```text
[2,3] → 2 × 3 = 6
```

Answer:

```text
6
```

---

# ⭐ Pattern Used: Prefix & Suffix Pattern

This problem can be solved using the **Prefix-Suffix Traversal Pattern**.

### Main idea

Array ko:

1. **Left → Right** traverse karke prefix product calculate karo.
2. **Right → Left** traverse karke suffix product calculate karo.
3. Dono mein se maximum product maintain karo.

```text
Left → Right
[2, 3, -2, 4]
 ↑
prefix

Right → Left
[2, 3, -2, 4]
          ↑
        suffix
```

---

# Why Prefix + Suffix?

Maximum product subarray mein **negative numbers** problem create karte hain.

Example:

```text
[-2, 3, -4]
```

Product:

```text
(-2) × 3 × (-4) = 24
```

Do negative numbers milkar positive product bana dete hain.

Isliye sirf left-to-right product maintain karna enough nahi hota.

### Example

```text
[-2, 3, -4]
```

Prefix:

```text
-2
-2 × 3 = -6
-6 × -4 = 24
```

Yahan prefix already 24 find kar lega.

But kuch cases mein maximum product **right side se start** ho sakta hai.

Isliye hum **suffix** bhi check karte hain.

---

# ⭐ Zero ka Role

Zero product ko break kar deta hai.

Example:

```text
[2, 3, 0, 4, 5]
```

Agar:

```text
prefix = 2 × 3 × 0
       = 0
```

Toh next subarray `4 × 5` ko separately consider karna padega.

Isliye:

```cpp
if(prefix == 0)
    prefix = 1;
```

Similarly:

```cpp
if(suffix == 0)
    suffix = 1;
```

### Meaning

Zero milne ke baad:

```text
old subarray → end
new subarray → start
```

---

# Code

Tumhara same Prefix-Suffix approach:

```cpp
class Solution {
public:
    int maxProduct(vector<int>& nums) {

        int n = nums.size();

        int prefix = 1;
        int suffix = 1;

        int maxi = INT_MIN;

        for(int i = 0; i < n; i++) {

            // Reset after zero
            if(prefix == 0)
                prefix = 1;

            if(suffix == 0)
                suffix = 1;

            // Prefix: left to right
            prefix = prefix * nums[i];

            // Suffix: right to left
            suffix = suffix * nums[n - i - 1];

            // Maximum product
            maxi = max(maxi, max(prefix, suffix));
        }

        return maxi;
    }
};
```

---

# Code Explanation

## 1. Variables

```cpp
int prefix = 1;
int suffix = 1;
int maxi = INT_MIN;
```

### `prefix`

Left se product maintain karega.

```text
nums[0], nums[1], nums[2]...
```

### `suffix`

Right se product maintain karega.

```text
nums[n-1], nums[n-2], nums[n-3]...
```

### `maxi`

Ab tak ka maximum product store karega.

---

# 2. Loop

```cpp
for(int i = 0; i < n; i++)
```

Ek hi loop mein dono directions handle kar rahe hain.

For prefix:

```cpp
nums[i]
```

For suffix:

```cpp
nums[n-i-1]
```

---

# 3. Prefix Product

```cpp
prefix = prefix * nums[i];
```

Example:

```text
nums = [2, 3, -2, 4]
```

Prefix products:

```text
i = 0 → 2
i = 1 → 2 × 3 = 6
i = 2 → 6 × -2 = -12
i = 3 → -12 × 4 = -48
```

---

# 4. Suffix Product

```cpp
suffix = suffix * nums[n-i-1];
```

Same array:

```text
[2, 3, -2, 4]
```

Right se:

```text
i = 0 → 4
i = 1 → 4 × -2 = -8
i = 2 → -8 × 3 = -24
i = 3 → -24 × 2 = -48
```

---

# 5. Maximum Update

```cpp
maxi = max(maxi, max(prefix, suffix));
```

Har step par:

```text
prefix ka product
        ↓
      compare
        ↓
suffix ka product
        ↓
      compare
        ↓
      maxi
```

---

# Dry Run

Example:

```text
nums = [-2, 3, -4]
```

Initially:

```text
prefix = 1
suffix = 1
maxi = INT_MIN
```

### Iteration 1

```text
i = 0
```

Prefix:

```text
prefix = 1 × -2
       = -2
```

Suffix:

```text
suffix = 1 × -4
       = -4
```

Maximum:

```text
max(-2, -4) = -2
```

So:

```text
maxi = -2
```

---

### Iteration 2

```text
i = 1
```

Prefix:

```text
prefix = -2 × 3
       = -6
```

Suffix:

```text
suffix = -4 × 3
       = -12
```

Maximum:

```text
max(-6, -12) = -6
```

`maxi` remains:

```text
-2
```

---

### Iteration 3

```text
i = 2
```

Prefix:

```text
prefix = -6 × -4
       = 24
```

Suffix:

```text
suffix = -12 × -2
       = 24
```

Maximum:

```text
max(24, 24) = 24
```

Therefore:

```text
maxi = 24
```

### Final Answer

```text
24
```

Because:

```text
[-2, 3, -4]

(-2) × 3 × (-4) = 24
```

---

# Zero Dry Run

Example:

```text
nums = [2, 3, 0, 4, 5]
```

Initially:

```text
prefix = 1
suffix = 1
```

At `i = 2`:

```text
prefix = 2 × 3 × 0
       = 0
```

Now next iteration:

```cpp
if(prefix == 0)
    prefix = 1;
```

So prefix becomes:

```text
1
```

Then:

```text
prefix = 1 × 4
       = 4
```

Thus `4 × 5 = 20` can be calculated separately.

### Simple meaning

```text
Zero
 ↓
Product break
 ↓
Reset to 1
 ↓
Start new subarray
```

---

# Prefix-Suffix Pattern

This problem ka important pattern:

```text
              Array
                |
        ┌───────┴───────┐
        ↓               ↓
   Left → Right     Right → Left
     Prefix            Suffix
        ↓               ↓
     Product          Product
        └───────┬───────┘
                ↓
          Maximum Answer
```

### When to think about this pattern?

When:

* product is involved
* negative numbers are present
* maximum/minimum contiguous product is required
* zero can break the product

---

# Kadane vs Maximum Product Subarray

Maximum Sum Subarray mein normal Kadane:

```cpp
currSum = max(nums[i], currSum + nums[i]);
```

But product mein direct same logic nahi laga sakte.

Why?

Because:

```text
negative × negative = positive
```

Example:

```text
[-2, 3, -4]
```

`-2` currently negative hai, but another `-4` ke saath multiply hone par:

```text
(-2) × 3 × (-4) = 24
```

So maximum product ke liye **Prefix + Suffix** approach useful hai.

---

# Complexity

```text
Time Complexity  : O(n)
Space Complexity : O(1)
```

Array ko sirf ek loop mein prefix aur suffix dono direction se process kar rahe hain.

---
---
---

# But we can use Modified Kadane's Algo 

**Pattern:** Modified **Kadane's Algorithm**

### Core idea

Maximum product ke liye **`maxi` aur `mini` dono** maintain karo.

Why?
Because:

```text
negative × negative = positive
```

So current **minimum negative product** future mein maximum ban sakta hai.

### Formula

```cpp
maxi = max(x, maxi * x);
mini = min(x, mini * x);
```

Agar `x < 0`:

```cpp
swap(maxi, mini);
```

### Algorithm

```text
1. maxi = nums[0]
2. mini = nums[0]
3. ans = nums[0]

4. Har element x ke liye:
   → negative hai → swap(maxi, mini)
   → maxi update
   → mini update
   → ans update

5. return ans
```

### Code

```cpp
int maxi = nums[0];
int mini = nums[0];
int ans = nums[0];

for(int i = 1; i < nums.size(); i++) {
    int x = nums[i];

    if(x < 0)
        swap(maxi, mini);

    maxi = max(x, maxi * x);
    mini = min(x, mini * x);

    ans = max(ans, maxi);
}

return ans;
```

### Example

```text
[-2, 3, -4]

-2 → max=-2, min=-2
 3 → max=3,  min=-6
-4 → swap → max=-6, min=3
      max=max(-4, -6×-4)=24
```

**Answer = 24**

### Complexity

* **Time:** `O(n)`
* **Space:** `O(1)`

