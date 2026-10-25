# 📝 LeetCode 476 — Number Complement

### LeetCode Link

[476. Number Complement](https://leetcode.com/problems/number-complement/)

### GFG Link

No exact GFG equivalent identified.

---

# Problem Statement

You are given a positive integer `num`.

To find its complement:

1. Convert the number into binary.
2. Flip every bit (`0` becomes `1` and `1` becomes `0`).
3. Convert the resulting binary number back into decimal.

**Important:** Only flip the bits present in the original binary representation. Do not add leading zeros.

### Example

```text
Input: num = 5
```

Binary representation:

```text
5 → 101
```

Flip the bits:

```text
101 → 010
```

Convert back to decimal:

```text
010 → 2
```

Output:

```text
2
```
---

# Core Concept ⭐

**Binary Conversion + Bit Flipping + Decimal Conversion**

Your solution uses three main steps:

```text
Decimal
   ↓
Binary Conversion
   ↓
Flip Bits
   ↓
Decimal Conversion
   ↓
Answer
```

---

## C++ Solution

```cpp
class Solution {
public:
    string binary(int num) {
        string s = "";

        while (num > 0) {
            int rem = num % 2;
            s += to_string(rem);
            num /= 2;
        }

        reverse(s.begin(), s.end());
        return s;
    }

    int decimal(string s) {
        int ans = 0;

        for (int i = 0; i < s.size(); i++) {
            ans = ans * 2 + (s[i] - '0');
        }

        return ans;
    }

    int findComplement(int num) {
        // Step 1: Decimal to binary
        string s1 = binary(num);

        // Step 2: Flip bits
        for (int i = 0; i < s1.size(); i++) {
            if (s1[i] == '0') {
                s1[i] = '1';
            } else {
                s1[i] = '0';
            }
        }

        // Step 3: Binary to decimal
        return decimal(s1);
    }
};
```
---

# Code Explanation

## Step 1: Decimal to Binary

```cpp
string binary(int num) {
    string s = "";

    while (num > 0) {
        int rem = num % 2;
        s += to_string(rem);
        num /= 2;
    }

    reverse(s.begin(), s.end());
    return s;
}
```

We repeatedly divide the number by `2` and collect the remainders.

Example:

```text
num = 5

5 / 2 → remainder 1
2 / 2 → remainder 0
1 / 2 → remainder 1
```

Collected digits:

```text
101
```

After reversing, the binary representation is:

```text
101
```

## Step 2: Flip Bits

```cpp
for (int i = 0; i < s1.size(); i++) {
    if (s1[i] == '0') {
        s1[i] = '1';
    } else {
        s1[i] = '0';
    }
}
```

This loop visits each binary digit.

| Original bit | Flipped bit |
| ------------ | ----------- |
| `0`          | `1`         |
| `1`          | `0`         |

Example:

```text
Original: 101

Index 0: 1 → 0
Index 1: 0 → 1
Index 2: 1 → 0

Flipped: 010
```

## Step 3: Binary to Decimal

```cpp
int decimal(string s) {
    int ans = 0;

    for (int i = 0; i < s.size(); i++) {
        ans = ans * 2 + (s[i] - '0');
    }

    return ans;
}
```

The formula:

```cpp
ans = ans * 2 + (s[i] - '0');
```

converts the binary digits into a decimal number from left to right.

Example:

```text
Binary = 010

Start: ans = 0

Read 0:
ans = 0 * 2 + 0 = 0

Read 1:
ans = 0 * 2 + 1 = 1

Read 0:
ans = 1 * 2 + 0 = 2
```

Therefore:

```text
Decimal = 2
```
---

# Dry Run ⭐

Input:

```cpp
num = 10;
```

## Step 1: Convert to Binary

```text
10 → 1010
```

```cpp
string s1 = binary(num);
```

Current value:

```text
s1 = "1010"
```

## Step 2: Flip Every Bit

| `i` | `s1[i]` before | `s1[i]` after | Updated string |
| --: | :------------: | :-----------: | -------------- |
|   0 |        1       |       0       | `0010`         |
|   1 |        0       |       1       | `0110`         |
|   2 |        1       |       0       | `0100`         |
|   3 |        0       |       1       | `0101`         |

After flipping:

```text
s1 = "0101"
```

## Step 3: Convert Binary to Decimal

Initially:

```text
ans = 0
```

| `i` | Digit | Calculation | `ans` |
| --: | :---: | ----------- | ----: |
|   0 |   0   | `0 * 2 + 0` |     0 |
|   1 |   1   | `0 * 2 + 1` |     1 |
|   2 |   0   | `1 * 2 + 0` |     2 |
|   3 |   1   | `2 * 2 + 1` |     5 |

Final:

```text
Binary complement = 0101
Decimal answer = 5
```

**Output: `5`**

---

# Time and Space Complexity

Let `n` be the number of bits in `num`.

* **Time Complexity:** `O(log num)` — binary conversion, bit flipping, and decimal conversion take linear time in the number of binary digits.
* **Auxiliary Space Complexity:** `O(log num)` — the binary string stores the digits.

# Pattern Recognition 🎯

**Main Pattern: Binary Conversion + String Manipulation**

Recognize this approach when a problem asks you to:

* Convert a decimal number to binary.
* Flip or modify binary digits.
* Convert the result back to decimal.
