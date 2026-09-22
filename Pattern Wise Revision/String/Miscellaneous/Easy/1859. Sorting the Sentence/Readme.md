# 📝 LeetCode 1859 - Sorting the Sentence

### LeetCode Link

[1859. Sorting the Sentence](https://leetcode.com/problems/sorting-the-sentence/)

### GFG Link

No exact GFG practice question verified for the same problem.

---

# Problem Statement

A **sentence** is given where every word has a number attached at its end.

The number tells us the **correct position of that word** in the sentence.

We have to remove the numbers and arrange the words in the correct order.

### Example

```text
Input:
"Myself2 Me1 I4 and3"

Output:
"Me Myself and I"
```

Because:

```text
Myself2 → position 2
Me1     → position 1
I4      → position 4
and3    → position 3
```

Therefore:

```text
Position:  1    2       3     4
            ↓    ↓       ↓     ↓
          "Me" "Myself" "and" "I"
```

---

# Core Concept ⭐

### Pattern: **String Parsing + Position Mapping**

Har word ke last mein ek digit hai:

```text
word + position
```

Example:

```text
"Hello2"
```

Here:

```text
word = "Hello"
position = 2
```

So hum:

1. Sentence ko word-by-word read karenge.
2. Last character se position nikalenge.
3. Last digit remove karenge.
4. Word ko `ans[position]` mein store karenge.
5. Finally `1 → count` tak concatenate karenge.

---

# Code

```cpp
class Solution {
public:
    string sortSentence(string s) {

        int n = s.size();

        vector<string> ans(10); // max 9 positions
        string temp = "";

        int count = 0;
        int index = 0;

        while(index < n) {

            if(s[index] == ' ') {

                // Last character is position
                int pos = temp[temp.size() - 1] - '0';

                // Remove position digit
                temp.pop_back();

                // Store word at correct position
                ans[pos] = temp;

                temp.clear();

                count++;
                index++;
            }

            else {
                temp = temp + s[index];
                index++;
            }
        }

        // Handle last word
        if(!temp.empty()) {

            int pos = temp.back() - '0';

            temp.pop_back();

            ans[pos] = temp;

            count++;
        }

        // Build final sentence
        string result = "";

        for(int i = 1; i <= count; i++) {

            result = result + ans[i];
            result = result + ' ';
        }

        // Remove last extra space
        result.pop_back();

        return result;
    }
};
```

---

# Step 1: Why `temp`?

```cpp
string temp = "";
```

Hum ek-ek character read karenge aur current word ko `temp` mein store karenge.

Example:

```text
s = "Myself2 Me1 I4 and3"
```

Initially:

```text
temp = ""
```

Characters read:

```text
M → temp = "M"
y → temp = "My"
s → temp = "Mys"
...
f → temp = "Myself"
2 → temp = "Myself2"
```

Then space mil gaya.

```text
temp = "Myself2"
```

---

# Step 2: Last Digit Se Position Nikalna

Code:

```cpp
int pos = temp[temp.size() - 1] - '0';
```

Suppose:

```text
temp = "Myself2"
```

Last character:

```text
'2'
```

But `'2'` character hai.

Hume integer `2` chahiye.

Therefore:

```cpp
'2' - '0'
```

gives:

```text
2
```

So:

```cpp
pos = 2;
```

---

# Step 3: Digit Remove Karna

```cpp
temp.pop_back();
```

Before:

```text
"Myself2"
```

After:

```text
"Myself"
```

So now `temp` contains only the word.

---

# Step 4: Correct Position Par Store Karna

```cpp
ans[pos] = temp;
```

For:

```text
"Myself2"
```

we got:

```text
pos = 2
temp = "Myself"
```

Therefore:

```cpp
ans[2] = "Myself";
```

---

# Why Vector of Size 10?

```cpp
vector<string> ans(10);
```

Because positions are:

```text
1 2 3 4 ... 9
```

Maximum 9 words according to the problem constraints.

We don't use:

```text
ans[0]
```

We use:

```text
ans[1]
ans[2]
ans[3]
...
```

That's why:

```cpp
vector<string> ans(10);
```

---

# Step 5: Why `count`?

```cpp
int count = 0;
```

`count` keeps track of how many words are present.

Example:

```text
"Myself2 Me1 I4 and3"
```

There are:

```text
4 words
```

So finally:

```text
count = 4
```

Then:

```cpp
for(int i = 1; i <= count; i++)
```

will access:

```text
ans[1]
ans[2]
ans[3]
ans[4]
```

---

# Step 6: Why Last Word Is Separate?

This is a **very important part**.

Our main loop processes a word when it encounters:

```cpp
if(s[index] == ' ')
```

But last word ke baad **space nahi hota**.

Example:

```text
"Myself2 Me1 I4 and3"
                  ↑
                last
```

After `"and3"` there is no `' '`.

Therefore this part:

```cpp
if(!temp.empty()) {

    int pos = temp.back() - '0';

    temp.pop_back();

    ans[pos] = temp;

    count++;
}
```

handles the last word.

### Golden Rule

> **When parsing a string word-by-word using spaces, always remember to handle the last word separately if there is no trailing space.**

---

# Complete Dry Run ⭐

Input:

```text
"Myself2 Me1 I4 and3"
```

### Initial

```text
temp = ""
count = 0
```

---

### Word 1

```text
temp = "Myself2"
```

Space found.

Last character:

```text
'2'
```

Position:

```text
2
```

Remove digit:

```text
"Myself"
```

Store:

```text
ans[2] = "Myself"
```

Current vector:

```text
index:  0    1       2        3    4
        -    -     Myself      -    -
```

---

### Word 2

```text
temp = "Me1"
```

Position:

```text
'1' - '0' = 1
```

Remove `1`:

```text
"Me"
```

Store:

```cpp
ans[1] = "Me";
```

Vector:

```text
index:  0    1      2        3    4
        -   Me    Myself      -    -
```

---

### Word 3

```text
temp = "I4"
```

Position:

```text
4
```

Store:

```cpp
ans[4] = "I";
```

Vector:

```text
index:  0    1      2        3    4
        -   Me    Myself      -    I
```

---

### Word 4

```text
temp = "and3"
```

There is no space after it.

So last-word logic executes.

Position:

```text
3
```

Remove `3`:

```text
"and"
```

Store:

```cpp
ans[3] = "and";
```

Final:

```text
index:  0    1      2        3      4
        -   Me    Myself     and     I
```

---

# Building Final Answer

```cpp
string result = "";

for(int i = 1; i <= count; i++) {
    result = result + ans[i];
    result = result + ' ';
}
```

Iteration:

```text
i = 1 → "Me "
i = 2 → "Me Myself "
i = 3 → "Me Myself and "
i = 4 → "Me Myself and I "
```

Notice last mein extra space hai:

```text
"Me Myself and I "
                  ↑
```

So:

```cpp
result.pop_back();
```

removes the last space.

Final:

```text
"Me Myself and I"
```

---

# Important Concepts Used

## 1. Character → Integer

```cpp
temp.back() - '0'
```

Example:

```text
'1' - '0' → 1
'5' - '0' → 5
'9' - '0' → 9
```

---

## 2. `pop_back()`

```cpp
temp.pop_back();
```

Removes the last character.

Example:

```text
"Hello3"
```

becomes:

```text
"Hello"
```

---

## 3. `clear()`

```cpp
temp.clear();
```

Makes the string empty.

```text
"Hello" → ""
```

---

## 4. `back()`

```cpp
temp.back()
```

Returns the last character.

Example:

```text
temp = "Hello3"

temp.back() = '3'
```

---

# Why `ans[pos]`?

This is the main trick of the problem.

Instead of **sorting the words**, the number itself gives us the exact position.

```text
"Myself2"
        ↑
      position

Therefore:

ans[2] = "Myself"
```

Similarly:

```text
"Me1"  → ans[1] = "Me"
"I4"   → ans[4] = "I"
"and3" → ans[3] = "and"
```

So no actual `sort()` is required.

---

# Pattern Recognition 🧠

Whenever you see:

```text
word + number
```

and the number tells the position/order:

Think:

```text
Extract number
      ↓
Remove number
      ↓
Store at ans[number]
      ↓
Traverse ans
```

This is basically:

> **Parsing + Position Mapping**

---

# Complexity

Let `n` = length of the sentence.

### Time

```text
O(n)
```

We scan the sentence once and then traverse at most 9 positions.

### Space

```text
O(n)
```

because we store the words/result.

