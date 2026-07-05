# LeetCode 67 - Add Binary

## Problem Summary

You are given two **binary strings** `a` and `b`.

Return their **sum** as a binary string.
---

# Example

### Input

```text
a = "11"
b = "1"
```

### Output

```text
100
```

Explanation

```text
   11
+  01
-----
 100
```

---

# Key Idea

Perform binary addition exactly like school addition.

Start from the **last digit** of both strings.

Maintain:

* `i` → last index of `a`
* `j` → last index of `b`
* `carry`

At every step:

```text
sum = bitA + bitB + carry

Current Bit = sum % 2

New Carry = sum / 2
```

---

# Approach

### Step 1

Initialize pointers.

```cpp
int i = a.size() - 1;
int j = b.size() - 1;
```

These pointers start from the last character.


### Step 2

Initialize carry.

```cpp
int carry = 0;
```

Initially, there is no carry.


### Step 3

Create answer string.

```cpp
string ans = "";
```

### Step 4

Continue while:

* `a` still has digits, or
* `b` still has digits, or
* carry exists.

```cpp
while(i >= 0 || j >= 0 || carry)
```


### Step 5

Start with carry.

```cpp
int sum = carry;
```


### Step 6

If `a` has a digit left,

convert character into integer.

```cpp
sum += a[i] - '0';
```

Why?

```cpp
'1' - '0' = 1
'0' - '0' = 0
```

### Step 7

Do the same for string `b`.

```cpp
sum += b[j] - '0';
```


### Step 8

Store current binary digit.

```cpp
ans += (sum % 2) + '0';
```

Meaning

```text
Current Bit = sum % 2
```


### Step 9

Update carry.

```cpp
carry = sum / 2;
```

Meaning

```text
Carry = sum / 2
```


### Step 10

Reverse the answer.

Since we added digits from **right to left**, the answer is stored in reverse order.

```cpp
reverse(ans.begin(), ans.end());
```

---

# Dry Run

### Input

```text
a = "11"
b = "1"
```

Initially

```text
i = 1
j = 0
carry = 0
ans = ""
```



## Iteration 1

### Current Position

```text
a[i] = '1'
b[j] = '1'
```

Start with carry

```cpp
sum = carry = 0
```

Add a[i]

```text
sum = 0 + 1 = 1
```

Add b[j]

```text
sum = 1 + 1 = 2
```

Current bit

```cpp
sum % 2 = 0
```

Append

```text
ans = "0"
```

New carry

```cpp
carry = sum / 2 = 1
```

Move pointers

```text
i = 0
j = -1
```

### Status

| Variable | Value |
| -------- | ----- |
| i        | 0     |
| j        | -1    |
| carry    | 1     |
| ans      | `"0"` |


## Iteration 2

Condition

```text
i>=0 || j>=0 || carry

0>=0 ✔
```

Start

```cpp
sum = carry = 1
```

Add a[i]

```text
sum = 1 + 1 = 2
```

`j < 0`

So nothing from `b`.

Current bit

```cpp
2 % 2 = 0
```

Append

```text
ans = "00"
```

Carry

```cpp
2 / 2 = 1
```

Move pointer

```text
i = -1
j = -1
```


### Status

| Variable | Value  |
| -------- | ------ |
| i        | -1     |
| j        | -1     |
| carry    | 1      |
| ans      | `"00"` |


## Iteration 3

Condition

```text
carry = 1

Loop continues.
```

Start

```cpp
sum = carry = 1
```

No digits left.

Current bit

```cpp
1 % 2 = 1
```

Append

```text
ans = "001"
```

Carry

```cpp
1 / 2 = 0
```


### Status

| Variable | Value   |
| -------- | ------- |
| i        | -1      |
| j        | -1      |
| carry    | 0       |
| ans      | `"001"` |


Loop stops because

```text
i < 0

j < 0

carry = 0
```


## Reverse

Current

```text
ans = "001"
```

Reverse

```text
ans = "100"
```

Return

```text
100
```

---

# Why `sum % 2`?

Binary digits can only be:

```text
0 or 1
```

So,

```text
sum = 0 → bit = 0

sum = 1 → bit = 1

sum = 2 → bit = 0

sum = 3 → bit = 1
```

Using

```cpp
sum % 2
```

gives the current binary digit.

---

# Why `sum / 2`?

Whenever

```text
sum = 2

or

sum = 3
```

we generate a carry.

Examples

```text
2 / 2 = 1

3 / 2 = 1
```

So,

```cpp
carry = sum / 2;
```

---

# Why Reverse?

We add digits from **right to left**, so the answer is built in reverse order.

Example

```text
Step 1 → 0

Step 2 → 00

Step 3 → 001
```

Correct answer

```text
100
```

Hence,

```cpp
reverse(ans.begin(), ans.end());
```

---

## Time Complexity

```text
O(max(n, m))
```

We traverse both strings only once.


## Space Complexity

```text
O(max(n, m))
```

Extra space is used to store the answer string.
