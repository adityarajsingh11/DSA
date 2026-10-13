# 📝 GFG — Min Chars to Add for Palindrome

#### GFG Link
[Min Chars to Add for Palindrome — GFG](https://www.geeksforgeeks.org/problems/minimum-characters-to-be-added-at-front-to-make-string-palindrome/1)

#### Leetcode Link

This Question is almost same as leetcode 214 Shortest Palindrome

[214. Shortest Palindrome](https://leetcode.com/problems/shortest-palindrome/)

---

# Problem Statement

Given a string `s`, find the **minimum number of characters to add at the beginning** of the string to make it a palindrome.

A palindrome is a string that reads the same forward and backward.

### Example 1

**Input:**

```text
s = "abc"
```

**Output:**

```text
2
```

**Explanation:**

The longest palindromic prefix is `"a"`.

Remaining characters:

```text
bc
```

Reverse them:

```text
cb
```

Add them at the beginning:

```text
cb + abc = cbabc
```

`"cbabc"` is a palindrome.

Therefore, the minimum number of characters to add is `2`.

### Example 2

**Input:**

```text
s = "aacecaaa"
```

**Output:**

```text
1
```

**Explanation:**

The longest palindromic prefix is:

```text
aacecaa
```

Its length is `7`.

Original string length:

```text
8
```

Therefore:

```text
Minimum characters = 8 - 7 = 1
```

Add `"a"` at the beginning:

```text
aaacecaaa
```

### Example 3

**Input:**

```text
s = "aba"
```

**Output:**

```text
0
```

**Explanation:**

`"aba"` is already a palindrome, so no characters need to be added.

---

# Core Concept

The main idea is to find the **longest prefix of the string that is already a palindrome**.

Why?

Because we can only add characters at the beginning.

The longer the palindromic prefix, the fewer characters we need to add.

### Example: `s = "abcd"`

```text
Original string = "abcd"

Longest palindromic prefix = "a"
Length = 1
```

The remaining part is:

```text
bcd
```

Reverse it:

```text
dcb
```

Add it to the beginning:

```text
dcb + abcd = dcbabcd
```

Therefore:

```text
Minimum characters = 4 - 1 = 3
```

**Key formula:**

$$
\boxed{\text{Minimum characters} = |s| - \text{Longest palindromic prefix length}}
$$

Ab question ye hai: **Longest palindromic prefix ki length efficiently kaise find karein?**

Iske liye hum KMP algorithm aur LPS array use karenge.

---

# Approach: KMP + LPS

### Step 1: Reverse the string

```cpp
string rev = s;
reverse(rev.begin(), rev.end());
```

Example:

```text
s   = "abcd"
rev = "dcba"
```

Reversed string ki help se hum original string ke prefix aur suffix ke beech matching find kar sakte hain.

### Step 2: Concatenate the strings

```cpp
s += '$';
s += rev;
```

Combined string:

```text
s = "abcd$dcba"
```

Here, `$` is a separator.

**Why `$`?**

Ye original string aur reversed string ke beech boundary banata hai. Isse LPS calculation ke waqt matching separator ko cross nahi kar sakti.

Problem ke lowercase-English-letter constraints mein `$` input ka part nahi hota.

### Step 3: Build the LPS array

```cpp
vector<int> lps(n, 0);
```

LPS means:

**Longest Proper Prefix which is also a Suffix.**

Hum combined string ka LPS array banayenge.

Is array ki **last value longest palindromic prefix ki length** batayegi.

### Step 4: Calculate the minimum characters

```cpp
return size - lps[s.size() - 1];
```

* `size` = original string ki length.
* `lps[s.size() - 1]` = longest palindromic prefix ki length.

Dono ka difference minimum characters ki required count hai.

---

# Code

```cpp
class Solution {
public:
    int minChar(string &s) {

        // Store the original string length
        int size = s.size();

        // Reverse the string
        string rev = s;
        reverse(rev.begin(), rev.end());

        // Combine original string, separator and reversed string
        s += '$';
        s += rev;

        int n = s.size();

        // Build the LPS array
        vector<int> lps(n, 0);

        int prefix = 0;
        int suffix = 1;

        while (suffix < n) {

            if (s[prefix] == s[suffix]) {
                lps[suffix] = prefix + 1;

                prefix++;
                suffix++;
            }
            else {
                if (prefix == 0) {
                    lps[suffix] = 0;
                    suffix++;
                }
                else {
                    prefix = lps[prefix - 1];
                }
            }
        }

        // Minimum characters to add
        return size - lps[n - 1];
    }
};
```

**Important:** This code modifies the input string `s` because it appends the separator and reversed string. If you want to preserve the original input, use a separate variable such as `concat` like **leetcode 214**

---

# Code Explanation

### A. Store the original length

```cpp
int size = s.size();
```

Suppose:

```text
s = "abcd"
```

Then:

```text
size = 4
```

Original length ko alag store karna important hai because aage hum `s` mein separator aur reversed string append karenge.

### B. Reverse the string

```cpp
string rev = s;
reverse(rev.begin(), rev.end());
```

Example:

```text
s   = "abcd"
rev = "dcba"
```

Hum original string ko preserve karne ke liye `rev` mein copy banate hain.

### C. Create the combined string

```cpp
s += '$';
s += rev;
```

Ab:

```text
s = "abcd$dcba"
```

Original length `size` abhi bhi `4` hai, lekin modified string ki length `9` hai.

### D. Initialize the LPS array

```cpp
int n = s.size();
vector<int> lps(n, 0);

int prefix = 0;
int suffix = 1;
```

* `n` = combined string ki length.
* `lps` = prefix-suffix matching ki lengths.
* `prefix` = currently matched prefix ki length.
* `suffix` = current index jiska LPS calculate karna hai.

### E. When characters match

```cpp
if (s[prefix] == s[suffix]) {
    lps[suffix] = prefix + 1;

    prefix++;
    suffix++;
}
```

Matching characters milne par LPS value increase hoti hai.

### F. When characters do not match

```cpp
if (prefix == 0) {
    lps[suffix] = 0;
    suffix++;
}
else {
    prefix = lps[prefix - 1];
}
```

Agar `prefix == 0`, toh matching prefix available nahi hai.

Otherwise, hum pehle calculated LPS ki help se shorter prefix check karte hain.

**Important:** Mismatch par `prefix > 0` hone par `suffix` ko increment nahi karte.

### G. Calculate the answer

```cpp
return size - lps[n - 1];
```

Suppose:

```text
Original length = 8
Last LPS value = 7
```

Then:

```text
Answer = 8 - 7 = 1
```

---

# Dry Run

Consider:

```text
s = "aacecaaa"
```

### Step 1: Store original length

```text
size = 8
```

### Step 2: Reverse the string

```text
Original = "aacecaaa"
Reverse  = "aaacecaa"
```

### Step 3: Concatenate

```text
concat = "aacecaaa$aaacecaa"
```

### Step 4: Calculate LPS

Correct LPS array:

```text
Index:   0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16
String:  a a c e c a a a $ a  a  a  c  e  c  a  a
LPS:     0 1 0 0 0 1 2 2 0 1  2  2  3  4  5  6  7
```

Last LPS value:

```text
lps[n - 1] = 7
```

### Step 5: Calculate the answer

```cpp
return size - lps[n - 1];
```

Substitute the values:

```text
Answer = 8 - 7
       = 1
```
Now, Here if I add "a" at starting then, string **s** Palindrome ban jayega 

---

# ⏱️ Time and Space Complexity

Let `n` be the original string length.

### Time Complexity: `O(n)`

* Reversing the string: `O(n)`
* Building the combined string: `O(n)`
* Constructing the LPS array: `O(n)`

Overall:

$$
\boxed{O(n)}
$$

### Auxiliary Space Complexity: `O(n)`

We store:

* The reversed string.
* The combined string.
* The LPS array.

Therefore, auxiliary space is:

$$
\boxed{O(n)}
$$
