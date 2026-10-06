# 📝 LeetCode 38 — Count and Say

### LeetCode Link

[38. Count and Say](https://leetcode.com/problems/count-and-say/)

### GFG Link

[Decode the Pattern](https://www.geeksforgeeks.org/problems/decode-the-pattern1138/1)



---

# Problem Statement

The **Count and Say** sequence is generated recursively.

```text
countAndSay(1) = "1"
```

For every next value, we **read the previous string** and describe its consecutive groups.

For example:

```text
"21"
```

means:

```text
One 2 → "12"
One 1 → "11"
```

Therefore:

```text
"21" → "1211"
```

For `n = 4`:

```text
1
↓
11
↓
21
↓
1211
```

Answer:

```text
"1211"
```

---

# Core Concept ⭐

## Pattern Used:

### **Run-Length Encoding (RLE) + String Simulation**

The main idea is:

> **Count consecutive same characters and store `count + character`.**

For example:

```text
"111221"
```

Break it into groups:

```text
111 | 22 | 1
```

Now describe each group:

```text
111 → three 1s → "31"
22  → two 2s   → "22"
1   → one 1    → "11"
```

Therefore:

```text
"111221" → "312211"
```

---

# ⭐ Most Important Concept: `j`

The entire solution becomes easy if you understand what `j` is doing.

```cpp
int j = 0;
```

`j` is our **pointer/index**.

It tells us:

> **Which character/group should I process next?**

For:

```text
ans = "112233"
```

Initially:

```text
j = 0
```

```text
index:  0  1  2  3  4  5
        ↓
ans:    1  1  2  2  3  3
        ↑
        j
```

The inner loop moves `j` across the **entire current group**.

```text
11 → j becomes 2
22 → j becomes 4
33 → j becomes 6
```

So we don't process the same character again.

---

# Code

```cpp
class Solution {
public:
    string countAndSay(int n) {

        string ans = "1";

        for(int i = 2; i <= n; i++) {

            string temp = "";

            int j = 0;

            while(j < ans.size()) {

                int count = 0;

                char ch = ans[j];

                // Count consecutive same characters
                while(j < ans.size() && ans[j] == ch) {
                    count++;
                    j++;
                }

                // Store count + character
                temp += to_string(count);
                temp += ch;
            }

            ans = temp;
        }

        return ans;
    }
};
```

---

# 🔍 Code Explanation

## 1. Start with `"1"`

```cpp
string ans = "1";
```

Because:

```text
countAndSay(1) = "1"
```

We will keep changing `ans` until we reach `n`.


## 2. Generate strings from 2 to n

```cpp
for(int i = 2; i <= n; i++)
```

Suppose:

```text
n = 4
```

Then:

```text
i = 2
i = 3
i = 4
```

So we generate:

```text
1 → 11 → 21 → 1211
```


## 3. Create a new string

```cpp
string temp = "";
```

`temp` stores the **next Count-and-Say string**.

For example:

```text
ans = "21"
temp = ""
```

After processing:

```text
temp = "1211"
```

Then:

```cpp
ans = temp;
```


## 4. Start from the beginning

```cpp
int j = 0;
```

`j` points to the current character.


## 5. Process the complete string

```cpp
while(j < ans.size())
```

This means:

> Jab tak string ke characters baaki hain, groups process karte raho.



## 6. Reset count for every group

```cpp
int count = 0;
```

For every new group, counting starts from `0`.

Example:

```text
"11122"

First group → 111
count starts at 0

Second group → 22
count again starts at 0
```


## 7. Store current character

```cpp
char ch = ans[j];
```

Suppose:

```text
ans = "11122"
j = 0
```

Then:

```text
ch = '1'
```

Now our job is:

> Count how many consecutive `'1'` characters are present.


## 8. Count consecutive characters ⭐⭐⭐

```cpp
while(j < ans.size() && ans[j] == ch) {
    count++;
    j++;
}
```

This is the **heart of the solution**.

It does two things:

```text
1. count the same character
2. move j forward
```

### Example:

```text
ans = "11122"
```

Initially:

```text
j = 0
ch = '1'
count = 0
```

### First iteration

```text
ans[0] == '1'
```

So:

```text
count = 1
j = 1
```

### Second iteration

```text
ans[1] == '1'
```

So:

```text
count = 2
j = 2
```

### Third iteration

```text
ans[2] == '1'
```

So:

```text
count = 3
j = 3
```

### Fourth check

```text
ans[3] = '2'
ch     = '1'
```

Not equal.

So inner loop stops.

We have successfully processed:

```text
111
```

and found:

```text
count = 3
ch = '1'
```



## 9. Add `count + character`

```cpp
temp += to_string(count);
temp += ch;
```

We found:

```text
3 ones
```

So:

```text
"31"
```

is added.

Example:

```text
temp = "31"
```

Then next group is processed.

---

#  Dry Run

Let's use:

```text
n = 5
```

Sequence:

```text
1
11
21
1211
111221
```


## i = 2

Current:

```text
ans = "1"
```

```text
j = 0
ch = '1'
```

Inner loop:

```text
1 → count = 1
```

So:

```text
temp = "11"
```

Then:

```text
ans = "11"
```



## i = 3

Current:

```text
ans = "11"
```

### First group

```text
j = 0
ch = '1'
```

Inner loop:

```text
ans[0] = 1 → count = 1 → j = 1
ans[1] = 1 → count = 2 → j = 2
```

Now:

```text
j = 2
```

String finished.

So:

```text
count = 2
ch = '1'
```

Add:

```text
temp = "21"
```

Then:

```text
ans = "21"
```

## i = 4 ⭐

Current:

```text
ans = "21"
```

### Group 1

```text
j = 0
ch = '2'
```

Inner loop:

```text
ans[0] = '2'
```

Count:

```text
count = 1
j = 1
```

Now `ans[1] = '1'`, which is different.

So:

```text
1 two
```

Add:

```text
temp = "12"
```

### Group 2

Important:

```text
j = 1
```

We **don't reset j to 0**.

Now:

```text
ch = ans[1]
ch = '1'
```

Count:

```text
count = 1
j = 2
```

Add:

```text
temp = "12" + "11"
```

Therefore:

```text
temp = "1211"
```

Then:

```text
ans = "1211"
```

## i = 5

Current:

```text
ans = "1211"
```

Break into groups:

```text
1 | 2 | 11
```

### Group 1

```text
1 → one 1 → "11"
```

### Group 2

```text
2 → one 2 → "12"
```

### Group 3

```text
11 → two 1s → "21"
```

Combine:

```text
"11" + "12" + "21"
```

Result:

```text
"111221"
```

---

# 📊 Complete Sequence

| `n` | `ans`      | Read as                 |
| --: | ---------- | ----------------------- |
|   1 | `"1"`      | One 1                   |
|   2 | `"11"`     | Two 1s                  |
|   3 | `"21"`     | One 2, One 1            |
|   4 | `"1211"`   | One 2, One 1, One 1     |
|   5 | `"111221"` | Three 1s, Two 2s, One 1 |

---

# 🧠 The Most Important Logic

Remember this structure:

```cpp
char ch = ans[j];

while(j < ans.size() && ans[j] == ch) {
    count++;
    j++;
}

temp += to_string(count);
temp += ch;
```

Think of it as:

```text
        Current character
               ↓
             ch = 1
               ↓
       ┌─────────────────┐
       │ Same character? │
       └────────┬────────┘
                ↓
              YES
                ↓
            count++
            j++
                ↓
       Check next character
                ↓
             Different
                ↓
        count + character
                ↓
            temp
```

---

# ⭐ Why Two `while` Loops?

This is an important interview concept.

### Outer loop

```cpp
while(j < ans.size())
```

**Purpose:**
Find/process every group.

### Inner loop

```cpp
while(j < ans.size() && ans[j] == ch)
```

**Purpose:**
Count the characters inside the current group.

Example:

```text
111 | 22 | 1
 ↑      ↑    ↑
Group  Group Group
```

Outer loop → handles `111`, `22`, `1`.

Inner loop → counts each group.

---

# 🚨 Important: Consecutive Count

We are **NOT** counting total frequency.

For example:

```text
ans = "1211"
```

There are three `1`s overall.

But we **cannot** say:

```text
"31"
```

Because Count and Say uses **consecutive groups**:

```text
1 | 2 | 11
```

So:

```text
1  → one 1  → 11
2  → one 2  → 12
11 → two 1s → 21
```

Final:

```text
111221
```

This is the key difference between **frequency counting** and **Run-Length Encoding**.

---

# 🔥 Pattern Recognition

### Pattern: Run-Length Encoding + String Simulation

When you see:

> Count consecutive/repeated elements and store `count + element`

Think:

```text
RLE
```

Template:

```cpp
int j = 0;

while(j < s.size()) {

    char ch = s[j];
    int count = 0;

    while(j < s.size() && s[j] == ch) {
        count++;
        j++;
    }

    // count + ch
}
```

This exact **grouping template** is useful beyond Count and Say.

---

# ⏱️ Complexity

Let `L` be the length of the generated strings.

* **Time:** `O(n × L)` approximately
* **Space:** `O(L)`

The exact string length grows with every iteration, so `L` is not simply the original input size.
