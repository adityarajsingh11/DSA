# 📝 LeetCode 43 - Multiply Strings

### LeetCode Link

[43. Multiply Strings](https://leetcode.com/problems/multiply-strings/)

### GFG Link

[Multiply two strings](https://www.geeksforgeeks.org/problems/multiply-two-strings/1)

---

# Problem Statement

You are given two numbers as **strings**.

Return their multiplication result as a string.

### Important

We should **not directly convert the complete strings into integers**, because the numbers can be very large.

Example:

```text
num1 = "123"
num2 = "456"

Output = "56088"
```

We perform multiplication similar to **pen-and-paper multiplication**.

---

# Core Concept ⭐

The main idea is:

```text
String Number
     ↓
Digit × Digit
     ↓
Store result in array
     ↓
Handle carry
     ↓
Convert array → String
```

The important formula is:

```cpp
mul = digit1 * digit2
sum = mul + result[position]
```

Then:

```cpp
result[position] = sum % 10;   // digit
result[previous] += sum / 10;  // carry
```

---

# Why `vector<int> result(n + m)`?

Suppose:

```text
num1 = "123"   → 3 digits
num2 = "45"    → 2 digits
```

Maximum multiplication result can have:

```text
3 + 2 = 5 digits
```

Example:

```text
999 × 99 = 98901
```

So we create:

```cpp
vector<int> result(n + m, 0);
```

---

# Pen-Paper Multiplication Idea

For:

```text
   123
 ×  45
 -----
```

We multiply every digit of `123` with every digit of `45`.

Conceptually:

```text
3 × 5
3 × 4

2 × 5
2 × 4

1 × 5
1 × 4
```

Our array stores these products at the correct positions.

---

# Index Formula ⭐

This is the most important line:

```cpp
int sum = mul + result[i + j + 1];
```

And:

```cpp
result[i + j + 1] = sum % 10;
result[i + j] += sum / 10;
```

For digits at:

```text
num1[i]
num2[j]
```

their result position is:

```text
i + j + 1
```

and carry goes to:

```text
i + j
```

### Example

```text
num1 = "12"
num2 = "34"
```

Indices:

```text
num1:  1  2
       0  1

num2:  3  4
       0  1
```

For:

```text
2 × 4
```

```text
i = 1
j = 1

i + j + 1 = 3
i + j     = 2
```

So:

```text
result[3] → current digit
result[2] → carry
```

---

# Full Code

```cpp
class Solution {
public:
    string multiply(string num1, string num2) {

        // Handle sign
        bool neg = false;

        if (num1[0] == '-') {
            neg = !neg;
            num1 = num1.substr(1);
        }

        if (num2[0] == '-') {
            neg = !neg;
            num2 = num2.substr(1);
        }

        // Remove leading zeros
        while (num1.size() > 1 && num1[0] == '0')
            num1.erase(0, 1);

        while (num2.size() > 1 && num2[0] == '0')
            num2.erase(0, 1);

        // If any number is zero
        if (num1 == "0" || num2 == "0")
            return "0";

        int n = num1.size();
        int m = num2.size();

        vector<int> result(n + m, 0);

        // Multiply each digit
        for (int i = n - 1; i >= 0; i--) {

            for (int j = m - 1; j >= 0; j--) {

                int mul = (num1[i] - '0') *
                          (num2[j] - '0');

                int sum = mul + result[i + j + 1];

                // Current digit
                result[i + j + 1] = sum % 10;

                // Carry
                result[i + j] += sum / 10;
            }
        }

        // Convert result array to string
        string ans = "";
        bool leadingZero = true;

        for (int i = 0; i < result.size(); i++) {

            if (leadingZero && result[i] == 0) {
                continue;
            }
            else {
                leadingZero = false;
                ans.push_back(result[i] + '0');
            }
        }

        // If result is zero
        if (ans.empty())
            ans = "0";

        // Add negative sign
        if (neg)
            ans = "-" + ans;

        return ans;
    }
};
```

---

# Step-by-Step Explanation

## 1. Handle Negative Sign

```cpp
bool neg = false;
```

Initially number is positive.

If `num1` is negative:

```cpp
if (num1[0] == '-') {
    neg = !neg;
    num1 = num1.substr(1);
}
```

We remove `-` from the string.

Same for `num2`.

### Sign Rule

```text
+ × + = +
+ × - = -
- × + = -
- × - = +
```

That's why:

```cpp
neg = !neg;
```

is used for every negative number.

---

# 2. Remove Leading Zeros

```cpp
while (num1.size() > 1 && num1[0] == '0')
    num1.erase(0, 1);
```

Example:

```text
"000123"
```

becomes:

```text
"123"
```

But:

```text
"0"
```

should remain `"0"`.

That's why:

```cpp
num1.size() > 1
```

is checked.

---

# 3. Handle Zero

```cpp
if (num1 == "0" || num2 == "0")
    return "0";
```

Because:

```text
0 × anything = 0
```

No multiplication is required.

---

# 4. Create Result Array

```cpp
int n = num1.size();
int m = num2.size();

vector<int> result(n + m, 0);
```

Example:

```text
123 × 45
```

```text
n = 3
m = 2

result size = 5
```

Initially:

```text
result = [0, 0, 0, 0, 0]
```

---

# 5. Multiply Every Digit

```cpp
for (int i = n - 1; i >= 0; i--) {

    for (int j = m - 1; j >= 0; j--) {
```

We start from the **rightmost digit**, just like normal multiplication.

For:

```text
123 × 45
```

First:

```text
3 × 5
```

Then:

```text
3 × 4
2 × 5
2 × 4
...
```

---

# 6. Convert Character to Integer

```cpp
num1[i] - '0'
```

Example:

```cpp
num1[i] = '7'
```

Then:

```cpp
'7' - '0' = 7
```

So:

```cpp
int mul = (num1[i] - '0') *
          (num2[j] - '0');
```

calculates actual digit multiplication.

---

# 7. Add Existing Value

```cpp
int sum = mul + result[i + j + 1];
```

Why add `result[i+j+1]`?

Because another multiplication may have already contributed to the same position.

So we must combine:

```text
new multiplication
       +
previous value
       =
    sum
```

---

# 8. Store Digit and Carry ⭐

```cpp
result[i + j + 1] = sum % 10;
result[i + j] += sum / 10;
```

Suppose:

```text
sum = 27
```

Then:

```text
27 % 10 = 7
27 / 10 = 2
```

So:

```text
current digit = 7
carry = 2
```

Exactly like normal multiplication.

---

# Dry Run

Let's take:

```text
num1 = "12"
num2 = "34"
```

Expected:

```text
12 × 34 = 408
```

Result array:

```text
[0, 0, 0, 0]
```

because:

```text
n + m = 2 + 2 = 4
```

### Step 1

```text
i = 1 → num1[i] = 2
j = 1 → num2[j] = 4
```

```text
mul = 2 × 4 = 8
```

Position:

```text
i+j+1 = 3
```

So:

```text
result[3] = 8
```

Array:

```text
[0, 0, 0, 8]
```



### Step 2

```text
i = 1
j = 0

2 × 3 = 6
```

Position:

```text
i+j+1 = 2
```

```text
result[2] = 6
```

Array:

```text
[0, 0, 6, 8]
```


### Step 3

```text
i = 0
j = 1

1 × 4 = 4
```

Position:

```text
i+j+1 = 2
```

Therefore result[2] already contains 6.

From Previous value:

```text
result[2] = 6
```

So:

```text
sum = 4 + 6
    = 10
```

Therefore:

```text
result[2] = 10 % 10 = 0
result[1] += 10 / 10 = 1  // carry wala aage next m add karenge
```

Array:

```text
[0, 1, 0, 8]
```


### Step 4

```text
i = 0
j = 0

1 × 3 = 3
```

Position:

```text
i+j+1 = 1
```

Existing:

```text
result[1] = 1
```

Therefore:

```text
sum = 3 + 1
    = 4
```

Store:

```text
result[1] = 4
```

Final:

```text
[0, 4, 0, 8]
```

Remove leading zero:

```text
408
```

Therefore:

```text
12 × 34 = 408
```

---

# Why Do We Skip Leading Zeros?

After multiplication, result may look like:

```text
[0, 0, 4, 0, 8]
```

We don't want:

```text
00408
```

We want:

```text
408
```

So:

```cpp
bool leadingZero = true;
```

and:

```cpp
if (leadingZero && result[i] == 0)
    continue;
```

skips starting zeros.

Once we find a non-zero digit:

```cpp
leadingZero = false;
```

and then every digit is added.


---

# Important Interview Points ⭐

### Why not `stoi()` / `stoll()`?

Because numbers can be much larger than the range supported by built-in integer types.

For example:

```text
"123456789123456789123456789..."
```

So we perform arithmetic manually.

---

### Why `n + m` size?

If:

```text
n = digits in num1
m = digits in num2
```

maximum result length is:

```text
n + m
```

Example:

```text
99 × 99 = 9801
```

```text
2 + 2 = 4 digits
```

---

### Why `i + j + 1`?

Because:

```text
i + j + 1 → current digit position
i + j     → carry position
```

This is the **most important index formula** in this solution.

---

# Time Complexity ⏱️

Let:

```text
n = length of num1
m = length of num2
```

Digit multiplication:

```text
O(n × m)
```

So:

**Time Complexity: `O(n × m)`**

For equal-length strings:

**`O(n²)`**

### Space Complexity

Result array:

```text
O(n + m)
```

Answer string also takes:

```text
O(n + m)
```

So:

**Space Complexity: `O(n + m)`**


