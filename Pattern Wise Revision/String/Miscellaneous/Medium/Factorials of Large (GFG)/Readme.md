# 📝 GFG - Factorials of Large Numbers

### GFG Link

[Factorials of Large Numbers](https://www.geeksforgeeks.org/problems/factorials-of-large-numbers2508/1)

---

# Problem Statement

Given an integer `n`, find `n!` and return its digits in a `vector<int>`.

The problem is called **Factorials of Large Numbers** because factorial values become extremely large.

For example:

```text
5! = 120
```

Output:

```text
[1, 2, 0]
```

For large `n`, the answer cannot fit inside normal `int` or `long long`.

So we perform multiplication **digit by digit**, similar to large-number multiplication.

---

# Core Concept ⭐

We store the factorial digits in **reverse order**.

Example:

```text
120
```

is stored as:

```text
[0, 2, 1]
```

Why?

Because when multiplying by the next number, we start from the **least significant digit** (rightmost digit), which is conveniently at index `0`.

Flow:

```text
1
↓
1 × 2
↓
2 × 3
↓
6 × 4
↓
24 × 5
↓
120
```

But internally:

```text
[1]
 ↓
[2]
 ↓
[6]
 ↓
[4, 2]       → 24
 ↓
[0, 2, 1]   → 120
```

At the end:

```cpp
reverse(ans.begin(), ans.end());
```

converts it back to normal order.

---

# Full Code

```cpp
class Solution {
public:
    vector<int> factorial(int n) {

        vector<int> ans(1, 1);

        while(n > 1) {

            int carry = 0;
            int result;
            int size = ans.size();

            for(int i = 0; i < size; i++) {

                result = ans[i] * n + carry;

                carry = result / 10;

                ans[i] = result % 10;
            }

            while(carry) {

                ans.push_back(carry % 10);

                carry = carry / 10;
            }

            n--;
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }
};
```

---

## Step 1: Initialize Answer

```cpp
vector<int> ans(1, 1);
```

This creates:

```text
ans = [1]
```

Because:

```text
1! = 1
```

Now we will multiply this answer by:

```text
n, n-1, n-2, ..., 2
```



## Step 2: Why `while(n > 1)`?

```cpp
while(n > 1)
```

Suppose:

```text
n = 5
```

We need:

```text
5! = 5 × 4 × 3 × 2 × 1
```

But we already start with:

```text
ans = 1
```

So we only need:

```text
1 × 5 × 4 × 3 × 2
```

Therefore:

```text
n = 5 → multiply
n = 4 → multiply
n = 3 → multiply
n = 2 → multiply
n = 1 → stop
```


## Step 3: Carry

```cpp
int carry = 0;
```

We multiply every stored digit by `n`.

Just like normal multiplication, whenever the result is greater than `9`, we keep:

```text
last digit → current position
remaining → carry
```



## Step 4: Multiply Every Digit

```cpp
for(int i = 0; i < size; i++)
```

Remember:

```text
ans = [0, 2, 1]
```

represents:

```text
120
```

So index `0` is the **rightmost digit**.

```text
Index:  0  1  2
        ↓  ↓  ↓
ans =  [0, 2, 1]
        ↑
      units
```

This makes multiplication easier because we process from the least significant digit.



## Step 5: Calculate Result

```cpp
result = ans[i] * n + carry;
```

This is the main formula.

Then:

```cpp
carry = result / 10;
```

gets the carry.

And:

```cpp
ans[i] = result % 10;
```

stores the current digit.

### Example

Suppose:

```text
ans[i] = 8
n = 7
carry = 0
```

Then:

```text
result = 8 × 7 + 0
       = 56
```

So:

```text
digit = 56 % 10 = 6
carry = 56 / 10 = 5
```

Therefore:

```text
ans[i] = 6
carry = 5
```

## Step 6: Handle Remaining Carry ⭐

After processing all existing digits:

```cpp
while(carry)
```

Why do we need this?

Because there can still be carry left after the last digit.

Example:

```text
ans = [8]
n = 7
```

Multiplication:

```text
8 × 7 = 56
```

We store:

```text
ans[0] = 6
carry = 5
```

But `5` still needs to be stored.

```cpp
ans.push_back(carry % 10);
carry = carry / 10;
```

So:

```text
[6]
 ↓
[6,5]
```

which represents:

```text
56
```

---

# Dry Run

Let's calculate:

```text
5!
```

Expected:

```text
120
```

## Initial

```text
ans = [1]
n = 5
```

## Step 1: Multiply by 5

```text
1 × 5 = 5
```

```text
result = 5
carry = 0
ans[0] = 5
```

Array:

```text
[5]
```

Represents:

```text
5
```

Then:

```text
n--
```

So:

```text
n = 4
```

## Step 2: Multiply by 4

Current:

```text
ans = [5]
```

Calculate:

```text
5 × 4 + 0 = 20
```

Therefore:

```text
result = 20
```

Current digit:

```text
20 % 10 = 0
```

Carry:

```text
20 / 10 = 2
```

Array becomes:

```text
[0]
```

Carry is still:

```text
2
```

So:

```cpp
ans.push_back(2);
```

Array:

```text
[0, 2]
```

This represents:

```text
20
```

Then:

```text
n = 3
```


## Step 3: Multiply by 3

Current:

```text
ans = [0, 2]
```

Remember:

```text
[0, 2] = 20
```

### i = 0

```text
ans[0] = 0
```

```text
result = 0 × 3 + 0
       = 0
```

So:

```text
ans[0] = 0
carry = 0
```

### i = 1

```text
ans[1] = 2
```

```text
result = 2 × 3 + 0
       = 6
```

So:

```text
ans[1] = 6
carry = 0
```

Array:

```text
[0, 6]
```

Represents:

```text
60
```

Then:

```text
n = 2
```


## Step 4: Multiply by 2

Current:

```text
ans = [0, 6]
```

### i = 0

```text
0 × 2 = 0
```

```text
ans[0] = 0
carry = 0
```

### i = 1

```text
6 × 2 = 12
```

So:

```text
ans[1] = 2
carry = 1
```

Current:

```text
[0, 2]
```

But carry remains `1`.

So:

```cpp
ans.push_back(1);
```

Now:

```text
[0, 2, 1]
```

This represents:

```text
120
```

---

# Final Step

Currently:

```text
ans = [0, 2, 1]
```

But the required output is:

```text
[1, 2, 0]
```

So:

```cpp
reverse(ans.begin(), ans.end());
```

gives:

```text
[1, 2, 0]
```

---

# Complete Dry Run Table

For `n = 5`:

| Multiplication | Internal `ans` | Represents |
| -------------- | -------------- | ---------: |
| Initial        | `[1]`          |          1 |
| × 5            | `[5]`          |          5 |
| × 4            | `[0,2]`        |         20 |
| × 3            | `[0,6]`        |         60 |
| × 2            | `[0,2,1]`      |        120 |
| Reverse        | `[1,2,0]`      |        120 |

---

# Why Store Digits in Reverse? ⭐

Suppose we stored:

```text
[1, 2, 0]
```

For multiplication, we need to start from:

```text
0 → 2 → 1
```

That means we would have to traverse from the end every time.

Instead, we directly store:

```text
[0, 2, 1]
```

Now:

```text
index 0 = units digit
index 1 = tens digit
index 2 = hundreds digit
```

So multiplication becomes simple:

```cpp
for(int i = 0; i < ans.size(); i++)
```

### Pattern

> **Store large number in reverse so index `0` is the least significant digit.**

This is the same idea used in **Add Strings** and **Multiply Strings**.

---

# Why `size = ans.size()`?

```cpp
int size = ans.size();
```

We save the original number of digits before the loop.

```cpp
for(int i = 0; i < size; i++)
```

During this loop, we don't process newly added carry digits.

After all existing digits are processed:

```cpp
while(carry)
```

we add the remaining carry separately.

---

# Time Complexity ⏱️

For each multiplication, we process all digits currently present.

If `D` is the number of digits in `n!`, the total work is roughly:

**`O(n × D)`**

Since the number of digits in `n!` is approximately `O(n log n)`:

**Overall ≈ `O(n² log n)`**

### Space Complexity

The answer stores `D` digits:

**`O(D)`**

where `D` is the number of digits in `n!`.
