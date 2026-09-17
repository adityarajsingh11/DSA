# 📝 LeetCode 151 - Reverse Words in a String

### LeetCode Link

[151. Reverse Words in a String](https://leetcode.com/problems/reverse-words-in-a-string/)

### GFG Link

[Reverse words in a given string](https://www.geeksforgeeks.org/problems/reverse-words-in-a-given-string5459/1)

---

# 📌 Problem Statement

You are given a string `s` containing words separated by spaces.

You have to **reverse the order of the words**.

### Important Conditions

* Remove extra spaces.
* No leading space.
* No trailing space.
* Only **reverse the words**, not the characters inside each word.

### Example

```text
Input:
"the sky is blue"

Output:
"blue is sky the"
```

---

# ⭐ Core Concept

The main idea of your solution is:

```text
Step 1 → Reverse the whole string
Step 2 → Extract each word
Step 3 → Reverse each individual word
Step 4 → Add words to answer
```

Why does this work?

Suppose:

```text
"the sky is blue"
```

### Step 1: Reverse the whole string

```text
"eulb si yks eht"
```

Now the **order of words is reversed**, but every word itself is also reversed.

```text
eulb → blue
si   → is
yks  → sky
eht  → the
```

### Step 2: Reverse every individual word

```text
"blue is sky the"
```

So we get the required answer.

---

# 🔥 Visual Understanding

Original:

```text
the | sky | is | blue
```

Reverse whole string:

```text
eulb | si | yks | eht
```

Reverse each word:

```text
blue | is | sky | the
```

Final:

```text
blue is sky the
```

---

# 💻 Full Code

```cpp
class Solution {
public:
    string reverseWords(string s) {

        int n = s.size();
        string ans = "";

        // Step 1: Reverse the whole string
        reverse(s.begin(), s.end());

        // Step 2: Take each word
        // Step 3: Reverse that word
        for(int i = 0; i < n; i++) {

            string word = "";

            while(i < n && s[i] != ' ') {
                word = word + s[i];
                i++;
            }

            // Reverse individual word
            reverse(word.begin(), word.end());

            // Add valid word to answer
            if(word.length() > 0) {
                ans = ans + " " + word;
            }
        }

        // Remove the first extra space
        return ans.substr(1);
    }
};
```

---

# 🔍 Code Explanation

## Step 1: Reverse the complete string

```cpp
reverse(s.begin(), s.end());
```

For:

```text
the sky is blue
```

we get:

```text
eulb si yks eht
```

Now the words are in the required **reverse order**.

---

# Step 2: Traverse the string

```cpp
for(int i = 0; i < n; i++)
```

We go character by character and find one complete word.

---

# Step 3: Store one word

```cpp
string word = "";
```

Then:

```cpp
while(i < n && s[i] != ' ') {
    word = word + s[i];
    i++;
}
```

This loop keeps adding characters until:

* string ends, or
* a space `' '` is found.

For:

```text
eulb si yks eht
```

First word:

```text
eulb
```

Then:

```cpp
reverse(word.begin(), word.end());
```

becomes:

```text
blue
```

---

# Step 4: Add word to answer

```cpp
if(word.length() > 0) {
    ans = ans + " " + word;
}
```

Why `word.length() > 0`?

Because the input can contain **multiple spaces**.

Example:

```text
"  the   sky  "
```

When we encounter spaces, `word` can remain empty.

We don't want to add empty words.

---

# 🧠 Why `ans = ans + " " + word`?

Suppose words are:

```text
blue
is
sky
the
```

We build:

```text
" blue"
" blue is"
" blue is sky"
" blue is sky the"
```

There is an extra space at the beginning.

That's why finally:

```cpp
return ans.substr(1);
```

removes the first character.

So:

```text
" blue is sky the"
   ↓
"blue is sky the"
```

---

# 🔄 Detailed Dry Run

Input:

```text
s = "the sky is blue"
```

### Initial

```text
s   = "the sky is blue"
ans = ""
```

### Step 1

```cpp
reverse(s.begin(), s.end());
```

Now:

```text
s = "eulb si yks eht"
```

---

### Step 2 — First word

```text
eulb
```

Reverse it:

```text
blue
```

Add:

```text
ans = " blue"
```

---

### Step 3 — Second word

```text
si
```

Reverse:

```text
is
```

Add:

```text
ans = " blue is"
```

---

### Step 4 — Third word

```text
yks
```

Reverse:

```text
sky
```

Add:

```text
ans = " blue is sky"
```

---

### Step 5 — Fourth word

```text
eht
```

Reverse:

```text
the
```

Add:

```text
ans = " blue is sky the"
```

---

### Step 6 — Remove first space

```cpp
ans.substr(1)
```

Result:

```text
"blue is sky the"
```

---

# 📌 Handling Extra Spaces

Input:

```text
"  hello   world  "
```

After reversing:

```text
"  dlrow   olleh  "
```

While extracting:

```text
dlrow → world
olleh → hello
```

Empty words caused by spaces are ignored because of:

```cpp
if(word.length() > 0)
```

Final:

```text
"world hello"
```

So your approach automatically handles:

```text
Leading spaces
Trailing spaces
Multiple spaces
```

---


# ⏱️ Complexity

Let `n = s.size()`.

### Time Complexity

```text
O(n)
```

We process the string and its characters a constant number of times.

### Space Complexity

```text
O(n)
```

Because we use:

```cpp
string ans
string word
```

to construct the result.

