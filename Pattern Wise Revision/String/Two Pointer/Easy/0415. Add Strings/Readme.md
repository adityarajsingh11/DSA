# 📝 LeetCode 415 - Add Strings

### LeetCode Link

[415. Add Strings](https://leetcode.com/problems/add-strings/)

### GFG Link

[Sum Two Large Numbers](https://www.geeksforgeeks.org/problems/sum-of-numbers-or-number1219/1)  

In GFG: Leading Zero Concept Added 

---

# Problem Statement

Given two non-negative integers represented as **strings**, return their sum as a string.

You **cannot directly convert** the strings into integers because the numbers can be very large.

### Example

```text
num1 = "123"
num2 = "456"

Output = "579"
```

Normal addition:

```text
    1 2 3
  + 4 5 6
  -------
    5 7 9
```

---

# Core Concept ⭐

### Pattern: **String Addition + Carry+Two-Pointer**

Since numbers are stored as strings, we perform addition exactly like normal school addition:

```text
Right → Left
```

For every digit:

```text
sum = digit1 + digit2 + carry
```

Then:

```text
digit = sum % 10
carry = sum / 10
```

Finally, reverse the answer because we build it from right to left.

---

# Complete Code

```cpp
class Solution {
public:

    string addstring(string num1, string num2) {

        // Yaha num1 larger number hi h 

        int index1 = num1.size() - 1;
        int index2 = num2.size() - 1;

        int carry = 0;
        int sum;
        string ans = "";

        // Add while both numbers have digits
        while(index2 >= 0) {

            sum = (num1[index1] - '0')
                + (num2[index2] - '0')
                + carry;

            carry = sum / 10;

            char c = '0' + sum % 10;

            ans += c;

            index1--;
            index2--;
        }

        // Remaining digits of larger number
        while(index1 >= 0) {

            sum = num1[index1] - '0' + carry;

            carry = sum / 10;

            char c = '0' + sum % 10;

            ans += c;

            index1--;
        }

        // Remaining carry
        if(carry) {
            ans += '1';
        }

        // We built answer from right to left
        reverse(ans.begin(), ans.end());

        return ans;
    }


    string addStrings(string num1, string num2) {

        // Make num1 the larger string
        if(num1.size() > num2.size())
            return addstring(num1, num2);
        else
            return addstring(num2, num1);
    }
};
```

---

# Why Can't We Use `stoi()`?

Suppose:

```text
num1 = "123456789123456789123456789"
```

This can be much larger than the range of normal integer data types.

So instead of:

```cpp
stoi(num1)
```

we manually add the digits.

---

# Step 1: Make Larger Number `num1`

In your code:

```cpp
if(num1.size() > num2.size())
    return addstring(num1, num2);
else
    return addstring(num2, num1);
```

This makes sure:

```text
num1 = longer number
num2 = shorter number
```

For example:

```text
num1 = "12345"
num2 = "678"
```

Then:

```text
num1 → 12345
num2 →   678
```

This makes handling the remaining digits easy.

---

# Step 2: Start From Right

```cpp
int index1 = num1.size() - 1;
int index2 = num2.size() - 1;
```

Example:

```text
num1 = "12345"
num2 = "678"

         index1
            ↓
1  2  3  4  5
          

       6  7  8
             ↑
           index2
```

Actually:

```text
index1 = 4
index2 = 2
```

Because indexing starts from `0`.

---

# Step 3: Add Digits

Main formula:

```cpp
sum = (num1[index1] - '0')
    + (num2[index2] - '0')
    + carry;
```

Why `- '0'`?

Because:

```text
'5'
```

is a character.

We need:

```text
5
```

So:

```cpp
'5' - '0' = 5
```

---

# Step 4: Calculate Carry

Suppose:

```text
8 + 7 = 15
```

Then:

```cpp
carry = sum / 10;
```

So:

```text
15 / 10 = 1
```

Carry:

```text
1
```

Digit to store:

```cpp
sum % 10
```

```text
15 % 10 = 5
```

So:

```text
digit = 5
carry = 1
```

---

# Step 5: Convert Digit Back to Character

You use:

```cpp
char c = '0' + sum % 10;
```

Example:

```text
sum % 10 = 5
```

Then:

```text
'0' + 5 = '5'
```

So we can append it to the string:

```cpp
ans += c;
```

---

# Dry Run ⭐

Let's take:

```text
num1 = "123"
num2 = "789"
```

Normal addition:

```text
    1 2 3
  + 7 8 9
  -------
    9 1 2
```

Initially:

```text
index1 = 2
index2 = 2
carry = 0
ans = ""
```


### Step 1

```text
num1[2] = 3
num2[2] = 9
```

```text
sum = 3 + 9 + 0
    = 12
```

Digit:

```text
12 % 10 = 2
```

Carry:

```text
12 / 10 = 1
```

So:

```text
ans = "2"
carry = 1
```

Move:

```text
index1--
index2--
```



### Step 2

```text
num1[1] = 2
num2[1] = 8
```

```text
sum = 2 + 8 + 1
    = 11
```

Digit:

```text
11 % 10 = 1
```

Carry:

```text
11 / 10 = 1
```

Now:

```text
ans = "21"
carry = 1
```

### Step 3

```text
num1[0] = 1
num2[0] = 7
```

```text
sum = 1 + 7 + 1
    = 9
```

Digit:

```text
9 % 10 = 9
```

Carry:

```text
9 / 10 = 0
```

Now:

```text
ans = "219"
```

Notice answer is currently:

```text
"219"
```
Reverse it 

but correct answer is:

```text
"912"
```

Why?

Because we started from the **right side**.


## Step 6: Reverse

```cpp
reverse(ans.begin(), ans.end());
```

Before:

```text
219
```

After:

```text
912
```

Final answer:

```text
"912"
```

---

# Why Second `while` Loop?

This is very important.

Suppose:

```text
num1 = "12345"
num2 = "67"
```

Addition:

```text
  12345
+    67
-------
  12412
```

After processing `67`, `num2` is finished.

But `num1` still has:

```text
123
```

Therefore:

```cpp
while(index1 >= 0)
```

handles the remaining digits of the larger number.

---

# Why Third `if`?

```cpp
if(carry) {
    ans += '1';
}
```

Example:

```text
999
+  1
----
1000
```

After processing all digits:

```text
carry = 1
```

There is no digit left in either string.

So we need to manually add:

```text
'1'
```

---

# Important Formula 🧠

For every digit:

```text
sum = digit1 + digit2 + carry

digit = sum % 10

carry = sum / 10
```

This is the **heart of the problem**.

---

# Why `ans` Is Built Backwards?

We process:

```text
right → left
```

because carry flows from right to left.

Example:

```text
  123
+ 456
-----
```

First:

```text
3 + 6
```

then:

```text
2 + 5
```

then:

```text
1 + 4
```

So answer gets stored as:

```text
9 → 79 → 579
```

Actually during code:

```text
ans = "9"
ans = "97"
ans = "975"
```

Therefore we reverse it at the end.

---

# Complexity

* **Time:** `O(max(n, m))`
* **Space:** `O(max(n, m))`

Where `n` and `m` are the lengths of `num1` and `num2`.
