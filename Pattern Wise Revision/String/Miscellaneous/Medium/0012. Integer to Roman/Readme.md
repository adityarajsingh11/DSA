# 📝 LeetCode 12 - Integer to Roman

### LeetCode Link

[12. Integer to Roman](https://leetcode.com/problems/integer-to-roman/)

### GFG Link

[Integer to Roman](https://www.geeksforgeeks.org/problems/convert-to-roman-no/1)

---

# Problem Statement

Given an integer `num`, convert it into its **Roman numeral** representation.

Roman numerals use these symbols:

| Value | Symbol |
| ----: | :----: |
|  1000 |    M   |
|   900 |   CM   |
|   500 |    D   |
|   400 |   CD   |
|   100 |    C   |
|    90 |   XC   |
|    50 |    L   |
|    40 |   XL   |
|    10 |    X   |
|     9 |   IX   |
|     5 |    V   |
|     4 |   IV   |
|     1 |    I   |

### Example

```text
Input: 3749

Output: "MMMDCCXLIX"
```

Because:

```text
3749
= 3000 + 700 + 40 + 9
= MMM  + DCC + XL + IX
= MMMDCCXLIX
```

---

# Core Concept ⭐

## Greedy Approach

We have values arranged from **largest to smallest**:

```text
1000 → 900 → 500 → 400 → 100 → 90 → 50 → 40 → 10 → 9 → 5 → 4 → 1
```

At every step:

> **Take the largest possible Roman value from `num`.**

For example:

```text
num = 58
```

Start from largest:

```text
58 >= 50
→ L
→ num = 58 - 50 = 8

8 >= 5
→ V
→ num = 8 - 5 = 3

3 >= 1
→ I
→ num = 2

2 >= 1
→ I
→ num = 1

1 >= 1
→ I
→ num = 0
```

Answer:

```text
LVIII
```

This is called the **Greedy Algorithm** because we always choose the largest possible value first.

---

# Code

```cpp
class Solution {
public:

    string intToRoman(int num) {

        // Roman symbols and their values
        vector<pair<int,string>> symbols = {
            {1000, "M"},
            {900,  "CM"},
            {500,  "D"},
            {400,  "CD"},
            {100,  "C"},
            {90,   "XC"},
            {50,   "L"},
            {40,   "XL"},
            {10,   "X"},
            {9,    "IX"},
            {5,    "V"},
            {4,    "IV"},
            {1,    "I"}
        };

        string ans = "";
        int n = symbols.size();

        for(int i = 0; i < n; i++){

            while(num >= symbols[i].first){

                ans += symbols[i].second;
                num -= symbols[i].first;
            }
        }

        return ans;
    }
};
```

---

# Code Explanation

## 1. Store Roman values

```cpp
vector<pair<int,string>> symbols = {
    {1000, "M"},
    {900, "CM"},
    ...
    {1, "I"}
};
```

Each pair contains:

```text
{value, Roman symbol}
```

For example:

```text
{900, "CM"}
```

means:

```text
900 → CM
```

### Why include `900`, `400`, `90`, `40`, `9`, `4`?

Because Roman numerals have special subtraction cases:

```text
4   → IV
9   → IX
40  → XL
90  → XC
400 → CD
900 → CM
```

If we only stored:

```text
1000 M
500  D
100  C
50   L
10   X
5    V
1    I
```

then `9` would incorrectly become:

```text
VIIII
```

instead of:

```text
IX
```


## 2. Answer string

```cpp
string ans = "";
```

This stores our final Roman numeral.


## 3. Traverse all values

```cpp
for(int i = 0; i < n; i++)
```

We go from:

```text
1000 → 900 → 500 → ... → 1
```

That is important because we want the **largest value first**.

---

# 4. Check if value can be used

```cpp
while(num >= symbols[i].first)
```

Suppose:

```text
num = 3749
```

At `1000`:

```text
3749 >= 1000 ✅
```

So add:

```cpp
ans += "M";
```

and subtract:

```cpp
num -= 1000;
```

Now:

```text
ans = "M"
num = 2749
```

The `while` loop continues because:

```text
2749 >= 1000
```

So another `M`.


## 5. Add symbol and subtract value

```cpp
ans += symbols[i].second;
num -= symbols[i].first;
```

For:

```text
{1000, "M"}
```

it means:

```cpp
ans += "M";
num -= 1000;
```

---

# 🔍 Detailed Dry Run

Let's take:

```text
num = 1994
```

### Step 1

```text
1994 >= 1000
```

Add `M`.

```text
ans = "M"
num = 994
```


### Step 2

900:

```text
994 >= 900
```

Add `CM`.

```text
ans = "MCM"
num = 94
```


### Step 3

500, 400, 100:

```text
94 < 500
94 < 400
94 < 100
```

Nothing happens.

### Step 4

90:

```text
94 >= 90
```

Add `XC`.

```text
ans = "MCMXC"
num = 4
```

### Step 5

4:

```text
4 >= 4
```

Add `IV`.

```text
ans = "MCMXCIV"
num = 0
```

Now:

```text
num = 0
```

Final answer:

```text
MCMXCIV
```

---

# 📊 Dry Run Table

For `1994`:

| Value | Symbol | num before | Action | num after | ans     |
| ----: | :----: | ---------: | ------ | --------: | :------ |
|  1000 |    M   |       1994 | Add M  |       994 | M       |
|   900 |   CM   |        994 | Add CM |        94 | MCM     |
|   100 |    C   |         94 | Skip   |        94 | MCM     |
|    90 |   XC   |         94 | Add XC |         4 | MCMXC   |
|     4 |   IV   |          4 | Add IV |         0 | MCMXCIV |

---

# ⭐ Why `while`, not `if`?

This is very important.

Suppose:

```text
num = 3000
```

For `1000 → M`:

```cpp
while(num >= 1000)
```

runs **3 times**:

```text
3000 → M → 2000
2000 → M → 1000
1000 → M → 0
```

So:

```text
MMM
```

If we used only `if`:

```cpp
if(num >= 1000)
```

we would add only one `M`.

That's why we use:

```cpp
while
```

---

# 🧠 Pattern Recognition

### Pattern: **Greedy Algorithm**

Whenever you see:

* Values arranged in descending order
* Choose the largest possible value
* Reduce the remaining amount
* Repeat until the target becomes `0`

Think:

> **Greedy + Simulation**

Here:

```text
Integer
   ↓
Choose largest Roman value
   ↓
Add symbol
   ↓
Subtract value
   ↓
Repeat
```

---

# ⏱️ Time Complexity

There are only **13 Roman symbol-value pairs**.

Each symbol can be used only a small number of times.

**Time:** `O(1)`

**Space:** `O(1)` auxiliary space
(`ans` itself is the output.)
