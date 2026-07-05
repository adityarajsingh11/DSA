# LeetCode 190 - Reverse Bits

**Question Link:**
[https://leetcode.com/problems/reverse-bits/](https://leetcode.com/problems/reverse-bits/)

---

# Problem Summary

You are given a **32-bit integer** `n`.

Your task is to **reverse all 32 bits** of the integer and return the reversed number.

---

# Example

### Input

```text
n = 43261596
```

Binary Representation

```text
00000010100101000001111010011100
```

Reverse all 32 bits

```text
00111001011110000010100101000000
```

Output

```text
964176192
```

---

# Easy Understanding

Think of the binary number as a sequence of 32 bits.

```text
Original

00000010100101000001111010011100
```

Reverse every bit

```text
00111001011110000010100101000000
```

Return the decimal value of the reversed binary.

---

# Key Idea

Process **one bit at a time**.

For every iteration:

1. Extract the last bit of `n`.
2. Shift `ans` left to make space.
3. Place the extracted bit into `ans`.
4. Shift `n` right to process the next bit.

Repeat this **32 times**.

---

# Why 32 Times?

The question says the integer is **32 bits**.

Even if `n` becomes `0`, the remaining leading `0`s are also part of the 32-bit representation and must be reversed.

---

# Approach

### Step 1

Initialize answer.

```cpp
int ans = 0;
```

### Step 2

Repeat for all 32 bits.

```cpp
for(int i = 0; i < 32; i++)
```

### Step 3

Shift answer left.

```cpp
ans <<= 1;
```

Meaning:

```text
Make one empty bit on the right.
```


### Step 4

Extract the last bit.

```cpp
int lastBit = n & 1;
```

Meaning:

```text
Take the last bit of n.
```


### Step 5

Place the last bit into answer.

```cpp
ans += lastBit;
```

(Equivalent to `ans |= lastBit`)

### Step 6

Remove the processed bit.

```cpp
n >>= 1;
```

Move to the next bit.



# Dry Run (4-bit Example)

Suppose

```text
n = 1101
```

Initially

```text
ans = 0000
```

| Iteration | n    | Last Bit | ans after `<<1` | ans after adding bit |
| --------- | ---- | -------- | --------------- | -------------------- |
| 1         | 1101 | 1        | 0000            | 0001                 |
| 2         | 0110 | 0        | 0010            | 0010                 |
| 3         | 0011 | 1        | 0100            | 0101                 |
| 4         | 0001 | 1        | 1010            | 1011                 |

Final

```text
Original

1101

↓

Reversed

1011
```


---

# Why `n & 1`?

`& 1` extracts the **last bit**.

Example

```text
1101
&
0001
----
0001
```

Result

```text
Last Bit = 1
```

---

# Why `ans <<= 1`?

It shifts all bits to the left and creates an empty space at the right.

Example

```text
0101

↓

1010
```

---

# Why `ans += lastBit`?

After shifting,

```text
1010
```

If

```text
lastBit = 1
```

Result

```text
1011
```

If

```text
lastBit = 0
```

Result

```text
1010
```

---

# Why `n >>= 1`?

It removes the last processed bit.

Example

```text
1101

↓

0110
```

Now the next bit becomes the last bit.

---

## Time Complexity

```text
O(32) = O(1)
```

Reason:

* Loop always runs exactly **32 times**.


## Space Complexity

```text
O(1)
```

Only a few variables are used.
