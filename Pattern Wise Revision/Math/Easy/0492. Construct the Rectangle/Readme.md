# LeetCode 492 – Construct the Rectangle

**LeetCode Link:** [492. Construct the Rectangle](https://leetcode.com/problems/construct-the-rectangle/)

# Problem Statement

You are given an integer `area`, representing the area of a rectangle.

Find two integers `L` and `W` such that:

- `L * W = area`
- `L >= W`
- `L - W` is minimum.

Return the dimensions in the form `[L, W]`.

In simple words, find two factors of `area` whose difference is minimum.

### Examples

**Example 1:**

```cpp
Input: area = 4
Output: [2, 2]
```

Explanation: 2 × 2 = 4, and the difference is 0.

**Example 2:**

```cpp
Input: area = 37
Output: [37, 1]
```

Explanation: 37 is a prime number, so its only possible positive factor pair is 37 and 1.

**Example 3:**

```cpp
Input: area = 122122
Output: [427, 286]
```

Explanation: 427 × 286 = 122122.

---

# Core Concept

**Mathematics + Factors + Square Root**

We know:

```cpp
Length * Width = Area
```

We need the minimum difference between length and width.

For a fixed area, the two dimensions are closest when both are near the square root of the area.

Therefore, we start checking from:

```cpp
width = sqrt(area);
```

Then move backwards until we find a number that divides `area` completely.

---

# Approach – Using Square Root

1. Calculate the square root of `area`.
2. Store it in `width`.
3. Check whether `area % width == 0`.
4. If it is not divisible, decrease `width` by 1.
5. When a divisor is found, calculate:

```cpp
length = area / width;
```

6. Return `{length, width}`.

**Why start from sqrt(area)?**

Because we need the closest factor pair. Starting from the square root and moving down finds the largest possible width that divides the area, which gives the minimum difference.

---

# C++ Code

```cpp
class Solution {
public:
    vector<int> constructRectangle(int area) {
        int width = sqrt(area);

        while(area % width != 0) {
            width--;
        }

        int length = area / width;

        return {length, width};
    }
};
```

---

# Dry Run

**Input: `area = 37`**

Initially:

```cpp
width = sqrt(37) = 6;
```

Now check divisibility:

| Step | Width | 37 % Width | Condition |
|---|---:|---:|---|
| 1 | 6 | 1 | Not divisible |
| 2 | 5 | 2 | Not divisible |
| 3 | 4 | 1 | Not divisible |
| 4 | 3 | 1 | Not divisible |
| 5 | 2 | 1 | Not divisible |
| 6 | 1 | 0 | Divisible |

We found `width = 1`.

Now calculate:

```cpp
length = 37 / 1 = 37;
```

**Output:**

```cpp
[37, 1]
```

---

# Another Dry Run

**Input: `area = 36`**

Initially:

```cpp
width = sqrt(36) = 6;
```

Check:

```cpp
36 % 6 == 0
```

Condition is already satisfied.

Calculate:

```cpp
length = 36 / 6 = 6;
```

**Output:**

```cpp
[6, 6]
```

---

# Understanding Important Lines

**1. Calculate square root**

```cpp
int width = sqrt(area);
```

We start from the square root because the closest factor pair lies around this value.

**2. Check divisibility**

```cpp
while(area % width != 0)
```

The modulo operator checks whether `width` is a factor of `area`.

- If remainder is 0 → valid factor.
- If remainder is not 0 → decrease width.

**3. Decrease width**

```cpp
width--;
```

We try the next smaller factor until we find a valid one.

**4. Calculate length**

```cpp
int length = area / width;
```

Since `length * width = area`, we calculate the other dimension using division.

**5. Return dimensions**

```cpp
return {length, width};
```

Return length first and width second, ensuring `length >= width`.

---

# Can We Use Binary Search?

Binary Search is not necessary for this problem.

We are looking for the largest factor less than or equal to `sqrt(area)`. A simple backward loop is sufficient and easier to implement.

---

# Time and Space Complexity

- **Time Complexity:** O(√area) in the worst case. We may check factors from the square root down to 1.
- **Space Complexity:** O(1). We use only a few variables.
