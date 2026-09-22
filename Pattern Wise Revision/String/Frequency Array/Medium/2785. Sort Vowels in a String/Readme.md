# 📝 LeetCode 2785 - Sort Vowels in a String

### LeetCode Link

[2785. Sort Vowels in a String](https://leetcode.com/problems/sort-vowels-in-a-string/)

### GFG Link

No exact GFG practice equivalent verified for this problem.

---

# Problem Statement

Given a string `s`, **sort only the vowels** in the string according to their ASCII values.

The positions of consonants must remain unchanged.

### Important

Vowels are:

```text
a, e, i, o, u
A, E, I, O, U
```

Uppercase and lowercase vowels are treated separately according to their **ASCII order**.

ASCII order:

```text
A < E < I < O < U < a < e < i < o < u
```

---

# Example

```text
Input:
s = "lEetcOde"
```

Vowels:

```text
E, e, O, e
```

Sorted according to ASCII:

```text
E, O, e, e
```

Consonants remain at the same positions.

Output:

```text
"lEOtcede"
```

---

# Core Concept ⭐

### Pattern:

**Frequency Array + Mark Vowel Positions + Reconstruct**

We use:

```cpp
vector<int> lower(26, 0);
vector<int> upper(26, 0);
```

Why two arrays?

Because:

```text
'A' != 'a'
```

and uppercase letters come before lowercase letters in ASCII.

So we separately count:

```text
Uppercase:
A E I O U

Lowercase:
a e i o u
```

---

# Step 1: Find and Count Vowels

```cpp
for(int i = 0; i < n; i++) {

    if(s[i] == 'a' || s[i] == 'e' ||
       s[i] == 'i' || s[i] == 'o' ||
       s[i] == 'u') {

        lower[s[i] - 'a']++;
        s[i] = '#';
    }

    else if(s[i] == 'A' || s[i] == 'E' ||
            s[i] == 'I' || s[i] == 'O' ||
            s[i] == 'U') {

        upper[s[i] - 'A']++;
        s[i] = '#';
    }
}
```

### Why `#`?

We need to remember:

> "Yahan pehle vowel tha, baad mein sorted vowel put karna hai."

Example:

```text
s = "lEetcOde"

l E e t c O d e
  # e   c # d e
```

After marking:

```text
"l#etc#de"
```

---

# Step 2: Store Uppercase Vowels

```cpp
for(int i = 0; i < 26; i++) {

    char ch = 'A' + i;

    while(upper[i]) {
        vowel += ch;
        upper[i]--;
    }
}
```

Suppose:

```text
upper:
E → 1
O → 1
```

Then:

```text
vowel = "EO"
```

Because we traverse from:

```text
A → B → C → ... → Z
```

---

# Step 3: Store Lowercase Vowels

```cpp
for(int i = 0; i < 26; i++) {

    char ch = 'a' + i;

    while(lower[i]) {
        vowel += ch;
        lower[i]--;
    }
}
```

Suppose:

```text
lower:
e → 2
```

Then:

```text
vowel = "EOee"
```

So all vowels are now sorted.

---

# Step 4: Put Sorted Vowels Back

This is the **most important part**.

```cpp
int first = 0;
int second = 0;

while(first < n && second < vowel.size()) {

    if(s[first] == '#') {
        s[first] = vowel[second];
        second++;
    }

    first++;
}
```

### Meaning of pointers

```text
first
  ↓
Original string

second
  ↓
Sorted vowel string
```

Example:

```text
s      = "l#etc#de"
vowel  = "EOee"
```

We traverse `s`.

```text
l → normal → only first++
```

Then:

```text
# → replace with E
```

Then:

```text
e → normal
t → normal
c → normal
# → replace with O
```

And so on.

Final:

```text
"lEOtcede"
```

---

# ⚠️ Important Point in Your Code

Tumhare pasted code mein ye part hai:

```cpp
while(first < n && second < vowel.size()){
    if(s[first] == '#')
    {
        s[first] = vowel[second];
    }

    second++;
    first++;
}
```

**Ye incorrect hai.**

`second++` ko `if` ke andar hona chahiye:

```cpp
while(first < n && second < vowel.size()) {

    if(s[first] == '#') {
        s[first] = vowel[second];
        second++;
    }

    first++;
}
```

### Why?

`second` ka matlab hai:

> sorted vowel string ka current index.

Consonant par `second` ko move nahi karna chahiye.

Example:

```text
s = "l#etc#de"
vowel = "EOee"
```

`l` consonant hai:

```text
first++
```

but:

```text
second
```

same rahega.

---

# Code

```cpp
class Solution {
public:
    string sortVowels(string s) {

        int n = s.size();

        vector<int> lower(26, 0);
        vector<int> upper(26, 0);

        // Count vowels and mark their positions
        for(int i = 0; i < n; i++) {

            if(s[i] == 'a' || s[i] == 'e' ||
               s[i] == 'i' || s[i] == 'o' ||
               s[i] == 'u') {

                lower[s[i] - 'a']++;
                s[i] = '#';
            }

            else if(s[i] == 'A' || s[i] == 'E' ||
                    s[i] == 'I' || s[i] == 'O' ||
                    s[i] == 'U') {

                upper[s[i] - 'A']++;
                s[i] = '#';
            }
        }

        string vowel;

        // Uppercase vowels first
        for(int i = 0; i < 26; i++) {

            char ch = 'A' + i;

            while(upper[i]) {
                vowel += ch;
                upper[i]--;
            }
        }

        // Lowercase vowels
        for(int i = 0; i < 26; i++) {

            char ch = 'a' + i;

            while(lower[i]) {
                vowel += ch;
                lower[i]--;
            }
        }

        // Put sorted vowels back
        int first = 0;
        int second = 0;

        while(first < n && second < vowel.size()) {

            if(s[first] == '#') {
                s[first] = vowel[second];
                second++;
            }

            first++;
        }

        return s;
    }
};
```

---

# Detailed Dry Run ⭐

Take:

```text
s = "lEetcOde"
```

### Original

```text
index:
0 1 2 3 4 5 6 7

l E e t c O d e
```

Vowels:

```text
E, e, O, e
```

---

## Step 1: Count

Uppercase:

```text
E → 1
O → 1
```

Lowercase:

```text
e → 2
```

Mark them:

```text
l # # t c # d #
```

---

## Step 2: Build `vowel`

Uppercase:

```text
E
O
```

So:

```text
"EO"
```

Lowercase:

```text
e
e
```

Final:

```text
vowel = "EOee"
```

---

## Step 3: Replace `#`

```text
s = l # # t c # d #
```

### `first = 0`

```text
l
```

Not `#`.

```text
first = 1
second = 0
```

### `first = 1`

```text
#
```

Replace:

```text
# → E
```

```text
second = 1
```

### `first = 2`

```text
#
```

Replace:

```text
# → O
```

```text
second = 2
```

### `first = 3`

```text
t
```

Nothing.

### `first = 4`

```text
c
```

Nothing.

### `first = 5`

```text
#
```

Replace:

```text
# → e
```

### `first = 6`

```text
d
```

Nothing.

### `first = 7`

```text
#
```

Replace:

```text
# → e
```

Final:

```text
l E O t c e d e
```

Output:

```text
"lEOtc ede"
```

i.e.

```text
"lEOtc ede"
```

Wait—combining the characters correctly:

```text
l E O t c e d e
```

= **`"lEOtcede"`**

---

# Why Two Frequency Arrays?

Because ASCII ordering matters.

```text
'A' = 65
'E' = 69
'O' = 79

'a' = 97
'e' = 101
'o' = 111
```

Therefore:

```text
A E I O U a e i o u
```

So we process:

```cpp
upper
```

first, then:

```cpp
lower
```

---

# Why Frequency Array Instead of Sorting?

There are only **26 possible letters**.

We can count:

```text
A-Z → 26
a-z → 26
```

Then reconstruct in increasing order.

This is essentially a **Counting Sort** idea.

---

# Complexity

Let `n = s.size()`.

### Time

```text
O(n + 26 + 26)
= O(n)
```

### Space

```text
O(n)
```

because `vowel` can contain all vowels.

The frequency arrays themselves are:

```text
O(26 + 26) = O(1)
```
