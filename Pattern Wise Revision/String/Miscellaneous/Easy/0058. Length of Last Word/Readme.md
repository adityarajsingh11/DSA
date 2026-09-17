# 📝 LeetCode 58 - Length of Last Word

### LeetCode Link

[58. Length of Last Word](https://leetcode.com/problems/length-of-last-word/)

### GFG Link

[Length of the Last Word](https://www.geeksforgeeks.org/problems/length-of-last-word/1)

---

# 📌 Problem Statement

Given a string `s` containing words separated by spaces, find the **length of the last word**.

A word is a sequence of non-space characters.

### Example

```text
Input:
"Hello World"

Output:
5
```

Because the last word is:

```text
World
```

and its length is `5`.

### Example with trailing spaces

```text
Input:
"   fly me   to   the moon  "

Output:
4
```

Last word:

```text
moon
```

Length:

```text
4
```

---

# ⭐ Core Concept

Your approach uses a simple trick:

```text
Original String
      ↓
Reverse whole string
      ↓
Spaces at the end become spaces at the beginning
      ↓
Skip those spaces
      ↓
First word = Original Last Word
      ↓
Count its characters
```

### Example

Original:

```text
"Hello World"
```

Reverse:

```text
"dlroW olleH"
```

Now the **first word** is:

```text
dlroW
```

This was the **last word** in the original string.

So its length is:

```text
5
```

---

# 💻 Full Code

```cpp
class Solution {
public:
    int lengthOfLastWord(string s) {

        int n = s.size();

        // Step 1: Reverse the string
        reverse(s.begin(), s.end());

        int index = 0;

        // Step 2: Skip spaces
        while(index < n && s[index] == ' ') {
            index++;
        }

        // Step 3: Count the first word
        string word = "";

        while(index < n && s[index] != ' ') {
            word += s[index];
            index++;
        }

        return word.length();
    }
};
```

---

# 🔍 Code Explanation

## Step 1: Reverse the string

```cpp
reverse(s.begin(), s.end());
```

Suppose:

```text
s = "Hello World"
```

After reverse:

```text
"dlroW olleH"
```

The original last word `World` has now become the **first word**.

---

# Step 2: Skip spaces

```cpp
while(index < n && s[index] == ' ') {
    index++;
}
```

This is important because the original string may have spaces at the end.

Example:

```text
"Hello World   "
```

After reverse:

```text
"   dlroW olleH"
```

So initially:

```text
index
  ↓
"   dlroW olleH"
```

We skip:

```text
space
space
space
```

until we reach:

```text
d
```

Now:

```text
index → d
```

---

# Step 3: Collect the first word

```cpp
while(index < n && s[index] != ' ') {
    word += s[index];
    index++;
}
```

For:

```text
"   dlroW olleH"
```

we collect:

```text
d
dl
dlr
dlro
dlroW
```

So:

```text
word = "dlroW"
```

Its length is:

```text
5
```

We don't actually care that the characters are reversed because **length remains the same**.

```text
"World"  → 5
"dlroW"  → 5
```

Therefore:

```cpp
return word.length();
```

returns `5`.

---

# 🔄 Detailed Dry Run

Input:

```text
s = "Hello World   "
```

### Initial

```text
n = 14
index = 0
```

### Step 1 — Reverse

```text
"   dlroW olleH"
```

### Step 2 — Skip spaces

```text
index = 0 → ' '
index = 1 → ' '
index = 2 → ' '
index = 3 → 'd'
```

Now:

```text
"   dlroW olleH"
      ↑
    index
```

### Step 3 — Read word

```text
d
dl
dlr
dlro
dlroW
```

Then next character is:

```text
' '
```

So loop stops.

```text
word = "dlroW"
```

Finally:

```text
word.length() = 5
```

### Output

```text
5
```

---

# 🧠 Why Do We Reverse the String?

This is the main trick in your solution.

Suppose:

```text
"Hello World"
```

Normally the last word is at the **right side**:

```text
Hello World
          ↑
       last word
```

After reversing:

```text
dlroW olleH
↑
last word is now first
```

So instead of moving from the end, we can simply:

```text
reverse
   ↓
skip spaces
   ↓
count first word
```

---

# 📌 Why `index < n`?

In both loops:

```cpp
index < n
```

prevents accessing outside the string.

For example, if the string contains only spaces:

```text
"     "
```

`index` will eventually become `n`.

Without:

```cpp
index < n
```

we could access:

```cpp
s[n]
```

which is outside the valid range.

---

# ⚠️ Important Observation

You don't actually need:

```cpp
string word = "";
```

because the problem only asks for the **length**.

You can directly count:

```cpp
int count = 0;

while(index < n && s[index] != ' ') {
    count++;
    index++;
}

return count;
```

### More efficient version

```cpp
class Solution {
public:
    int lengthOfLastWord(string s) {

        int n = s.size();

        reverse(s.begin(), s.end());

        int index = 0;

        // Skip spaces
        while(index < n && s[index] == ' ')
            index++;

        // Count the word
        int count = 0;

        while(index < n && s[index] != ' ') {
            count++;
            index++;
        }

        return count;
    }
};
```

This is preferable because we don't need to create the `word` string.

---

# 🔥 Even Simpler Approach

There is also a direct approach without reversing:

```cpp
class Solution {
public:
    int lengthOfLastWord(string s) {

        int i = s.size() - 1;

        // Skip trailing spaces
        while(i >= 0 && s[i] == ' ')
            i--;

        int count = 0;

        // Count last word
        while(i >= 0 && s[i] != ' ') {
            count++;
            i--;
        }

        return count;
    }
};
```

### Example

```text
"Hello World   "
             ↑
             i
```

Skip spaces:

```text
"Hello World"
          ↑
          i
```

Count:

```text
d → 1
l → 2
r → 3
o → 4
W → 5
```

Answer:

```text
5
```

This approach is more direct because we only need the last word.

---

# 📊 Complexity

For your solution:

### Time Complexity

```text
O(n)
```

We reverse the string and scan it.

### Space Complexity

```text
O(n)
```

because you create:

```cpp
string word
```

If you use the `count` version:

```text
O(1) auxiliary space
```

apart from the input string itself.

