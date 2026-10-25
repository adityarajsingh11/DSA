# 📝 LeetCode 4092 — Binary Digit Score

### LeetCode Link

[4092. Binary Digit Score](https://leetcode.com/problems/binary-digit-score/)

### GFG Link

No exact GFG equivalent identified.

# Problem Statement

You are given two integers `a` and `b`.

Let:

* `s1` = number of set bits (`1`s) in the binary representation of `a`.
* `s2` = number of set bits (`1`s) in the binary representation of `b`.

The score is calculated using these rules:

* If `s1 >= s2`, return `s1 * s2`.
* Otherwise, return `s2 / s1` using integer division.

A **set bit** is a bit whose value is `1` in binary representation.

### Example

```text
Input: a = 14, b = 6

Output: 6
```

Explanation:

```text
14 → 1110 → 3 set bits
 6 →  110 → 2 set bits
```

Since `s1 >= s2`:

```text
Score = s1 * s2
      = 3 * 2
      = 6
```

---

# Core Concept ⭐

**Binary Conversion + Counting Set Bits + Conditional Logic**

We use three concepts:

1. **Binary Conversion:** Convert a decimal number into binary.
2. **Counting Set Bits:** Count the number of `1`s in the binary representation.
3. **Conditional Logic:** Compare the counts and calculate the score.

---

# C++ Solution

This solution follows your original approach.

```cpp
class Solution {
public:
    string binary(int num) {
        string binary = "";

        while (num > 0) {
            int rem = num % 2;
            binary += to_string(rem);
            num = num / 2;
        }

        reverse(binary.begin(), binary.end());
        return binary;
    }

    int calculateScore(int a, int b) {
        string s1 = binary(a);
        string s2 = binary(b);

        int countA = 0;

        for (int i = 0; i < s1.size(); i++) {
            if (s1[i] == '1') {
                countA++;
            }
        }

        int countB = 0;

        for (int i = 0; i < s2.size(); i++) {
            if (s2[i] == '1') {
                countB++;
            }
        }

        if (countA >= countB) {
            return countA * countB;
        } else {
            return countB / countA;
        }
    }
};
```

---

# Concept 1: Decimal to Binary Conversion

Our function:

```cpp
string binary(int num)
```

converts a decimal number into binary.

### Example: `a = 14`

We repeatedly divide the number by `2`.

| Number | Remainder |
| -----: | --------: |
|     14 |         0 |
|      7 |         1 |
|      3 |         1 |
|      1 |         1 |

Read the remainders from bottom to top:

```text
1110
```

Therefore:

```text
14 → 1110
```

### Important Code

```cpp
int rem = num % 2;
binary += to_string(rem);
num = num / 2;
```

* `num % 2` gives the remainder.
* `num / 2` divides the number by `2`.
* `to_string(rem)` converts the remainder into a string.
* `reverse()` puts the digits in the correct order.

---

# Concept 2: Counting Set Bits

A **set bit** means a bit equal to `1`.

For example:

```text
Binary = 1110
```

Count the `1`s:

```text
1  1  1  0
↑  ↑  ↑
```

Therefore:

```text
Number of set bits = 3
```

### Code

```cpp
int countA = 0;

for (int i = 0; i < s1.size(); i++) {
    if (s1[i] == '1') {
        countA++;
    }
}
```

**How it works:**

* Traverse each character of the binary string.
* If the character is `'1'`, increment `countA`.
* Repeat the same process for `s2` to calculate `countB`.

---

# Full Dry Run

Input:

```text
a = 14
b = 6
```

## Step 1: Convert Both Numbers to Binary

For `a = 14`:

```text
14 → 1110
```

For `b = 6`:

```text
6 → 110
```

Therefore:

```cpp
s1 = "1110";
s2 = "110";
```

## Step 2: Count Set Bits in `s1`

```text
s1 = "1110"
```

| Index | Character | Action    | `countA` |
| ----: | :-------: | --------- | -------: |
|     0 |     1     | Increment |        1 |
|     1 |     1     | Increment |        2 |
|     2 |     1     | Increment |        3 |
|     3 |     0     | Skip      |        3 |

Result:

```text
countA = 3
```

## Step 3: Count Set Bits in `s2`

```text
s2 = "110"
```

| Index | Character | Action    | `countB` |
| ----: | :-------: | --------- | -------: |
|     0 |     1     | Increment |        1 |
|     1 |     1     | Increment |        2 |
|     2 |     0     | Skip      |        2 |

Result:

```text
countB = 2
```

## Step 4: Calculate the Score

Condition:

```cpp
if (countA >= countB)
```

Substitute the values:

```text
3 >= 2 → true
```

Therefore, execute:

```cpp
return countA * countB;
```

Calculation:

```text
Score = 3 * 2
      = 6
```

**Final Output:**

```text
6
```

# Time and Space Complexity

Let `A` and `B` be the input numbers.

* **Time Complexity:** `O(log A + log B)` — binary conversion and set-bit counting both take logarithmic time.
* **Auxiliary Space Complexity:** `O(log A + log B)` — binary strings store the binary representations.

# Pattern Recognition 🎯

### Main Pattern: Counting Set Bits

This question combines:

| Concept           | Purpose                           |
| ----------------- | --------------------------------- |
| Binary Conversion | Convert decimal numbers to binary |
| String Traversal  | Visit every binary digit          |
| Counting Set Bits | Count the number of `1`s          |
| Conditional Logic | Calculate the score               |
