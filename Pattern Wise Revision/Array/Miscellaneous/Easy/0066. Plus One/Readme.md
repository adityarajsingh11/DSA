# 📘 LeetCode 66: Plus One

## 🔗 Question Link

**Link:** [LeetCode 66 - Plus One](https://leetcode.com/problems/plus-one/?utm_source=chatgpt.com)

---

# 📝 Problem Summary

You are given a vector `digits` where each element represents **one digit** of a number.

Add **1** to the number and return the updated vector.

> **Important:** The number can be **very large**, so **do not convert the whole vector into an integer**.

---

# Example 1

```text
digits = [1,2,3]
```

Represents

```text
123
```

After adding 1

```text
124
```

Answer

```text
[1,2,4]
```

---

# Example 2

```text
digits = [1,2,9]
```

```text
129 + 1 = 130
```

Answer

```text
[1,3,0]
```

---

#  Example 3

```text
digits = [9,9,9]
```

```text
999 + 1 = 1000
```

Answer

```text
[1,0,0,0]
```

---

# 💡 Intuition

This problem is exactly like **school addition**.

Start from the **last digit** because we always add `1` to the units place.

* If the digit is **less than 9**, increase it by 1 and return.
* If the digit is **9**, make it `0` and carry `1` to the previous digit.
* If every digit is `9`, insert `1` at the beginning.

---

# ❓ Why Start From the Last?

Because addition always starts from the **rightmost digit**.

Example

```text
  4 5 8
+     1
-------
  4 5 9
```

Another example

```text
  4 5 9
+     1
-------
  4 6 0
```

Carry goes to the previous digit.

---

# 📌 Algorithm

### Step 1

Start from the last index.

```cpp
for(int i=n-1;i>=0;i--)
```


### Step 2

If current digit is less than 9

```cpp
digits[i]++;
return digits;
```

No carry is generated.


### Step 3

Else

```cpp
digits[i]=0;
```

Carry moves to the previous digit.


### Step 4

If loop finishes,

all digits were `9`.

Insert `1` at the beginning.

```cpp
digits.insert(digits.begin(),1);
```

---

# Short Dry Run

## Example 1

```text
digits = [1,2,3]
```

Last digit

```text
3 < 9
```

Increase

```text
4
```

Answer

```text
[1,2,4]
```

---

## Example 2

```text
digits = [1,2,9]
```

Last digit

```text
9

↓

0
```

Carry

Previous digit

```text
2

↓

3
```

Answer

```text
[1,3,0]
```

---

## Example 3

```text
digits = [9,9,9]
```

```
i = 2

9 → 0

↓

[9,9,0]
```

```
i = 1

9 → 0

↓

[9,0,0]
```

```
i = 0

9 → 0

↓

[0,0,0]
```

Loop finished.

Carry still exists.

Insert

```cpp
digits.insert(digits.begin(),1);
```

Result

```text
[1,0,0,0]
```

---

# 🎯 Why `digits.insert(digits.begin(),1)`?

Syntax

```cpp
vector.insert(position,value);
```

Here

```cpp
digits.begin()
```

means

```text
First position
```

So

```cpp
digits.insert(digits.begin(),1);
```

means

```text
Insert 1 at the beginning.
```

Example

Before

```text
[0,0,0]
```

After

```cpp
digits.insert(digits.begin(),1);
```

Result

```text
[1,0,0,0]
```

---

# ❌ Why Not Convert to Integer?

Many beginners think

```cpp
vector

↓

string

↓

stoi()

↓

+1

↓

vector
```

Example

```text
[1,2,9]

↓

129

↓

130

↓

[1,3,0]
```

Works for small numbers.

## ❌ Problem

Input

```text
[1,2,3,4,5,6,7,8,9,9,9,9,9]
```

Represents

```text
1234567899999
```

Now

```cpp
stoi(s);
```

fails because

```text
INT_MAX

=

2147483647
```

But

```text
1234567899999

>

2147483647
```

Runtime Error

```text
std::out_of_range
```

## Even `long long` Fails

Very large inputs like

```text
99999999999999999999999999
```

cannot fit in a `long long` either.

That's why LeetCode gives the number as a **vector of digits**.

---

## 📊 Time Complexity

The loop visits each digit at most once.

```text
O(N)
```

## 📦 Space Complexity

```text
O(1)
```

Extra space (excluding the returned vector).
