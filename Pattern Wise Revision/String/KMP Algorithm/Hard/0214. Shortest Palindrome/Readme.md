# 📝 LeetCode 214 — Shortest Palindrome


#### Leetcode Link
[214. Shortest Palindrome](https://leetcode.com/problems/shortest-palindrome/)

#### GFG Link

This is almost same as this GFG 

[Min Chars to Add for Palindrome — GFG](https://www.geeksforgeeks.org/problems/minimum-characters-to-be-added-at-front-to-make-string-palindrome/1)


---

# Problem Statement

You are given a string `s`. You can add characters only to the **beginning** of the string.

Return the shortest palindrome that can be formed this way.

### Example 1

**Input:**

```text
s = "aacecaaa"
```

**Output:**

```text
"aaacecaaa"
```

**Explanation:**

The longest palindromic prefix is:

```text
"aacecaa"
```

The remaining character is:

```text
"a"
```

We add the remaining character in reverse order to the beginning.

Result:

```text
"a" + "aacecaaa"
= "aaacecaaa"
```

### Example 2

**Input:**

```text
s = "abcd"
```

**Output:**

```text
"dcbabcd"
```

**Explanation:**

The longest palindromic prefix is `"a"`.

The remaining part is `"bcd"`. Reverse it to get `"dcb"`.

Add it to the beginning:

```text
"dcb" + "abcd"
= "dcbabcd"
```

The resulting string is a palindrome.

---

# Core Concept

We need to find the **longest prefix of `s` that is already a palindrome**.

Why?

Because we only add characters to the beginning. If the longest palindromic prefix has length `L`, we need to add the remaining `n - L` characters in reverse order.

### Example

```text
s = "abcd"
```

The longest palindromic prefix is:

```text
"a"
```

The remaining part is:

```text
bcd
```

Reverse it:

```text
dcb
```

Add it to the front:

```text
dcb + abcd = dcbabcd
```

**Key observation:** The longer the palindromic prefix, the fewer characters we need to add.

Therefore, our task is to find the length of the longest palindromic prefix efficiently.

---

# Approach: KMP + LPS

We can use the **KMP (Knuth-Morris-Pratt) algorithm** and its LPS array to solve this problem in linear time.

### Step 1: Reverse the string

```cpp
string rev = s;
reverse(rev.begin(), rev.end());
```

Example:

```text
s   = "aacecaaa"
rev = "aaacecaa"
```

### Step 2: Create a combined string

```cpp
string concat = s + '$' + rev;
```

Here, `$` is a separator that prevents matching from continuing across the boundary between `s` and `rev`.

For example:

```text
s      = "aacecaaa"
rev    = "aaacecaa"

concat = "aacecaaa$aaacecaa"
```

### Step 3: Build the LPS array

```cpp
vector<int> lps(n, 0);
```

The LPS array stores the length of the longest proper prefix that is also a suffix for each prefix of `concat`.

After building the array:

```cpp
lps[n - 1]
```

gives the length of the longest palindromic prefix of `s`.

### Step 4: Calculate how many characters to add

```cpp
int addLen = s.size() - lps[n - 1];
```

If the original string has length `8` and the longest palindromic prefix has length `7`:

```text
addLen = 8 - 7 = 1
```

We need to add one character.

### Step 5: Extract characters from the reversed string

```cpp
string add = rev.substr(0, addLen);
```

The first `addLen` characters of `rev` are exactly the characters that must be added to the beginning.

### Step 6: Return the result

```cpp
return add + s;
```

---

# Code

```cpp
class Solution {
public:
    string shortestPalindrome(string s) {

        if (s.empty())
            return "";

        // Reverse the string
        string rev = s;
        reverse(rev.begin(), rev.end());

        // Combine original string, separator, and reversed string
        string concat = s + '$' + rev;

        int n = concat.size();
        vector<int> lps(n, 0);

        int prefix = 0, suffix = 1;

        // Build the LPS array
        while (suffix < n) {

            if (concat[prefix] == concat[suffix]) {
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

        // Length of the longest palindromic prefix
        int addLen = s.size() - lps[n - 1];

        // Characters to add at the beginning
        string add = rev.substr(0, addLen);

        return add + s;
    }
};
```

---

# Code Explanation

### A. Handle an empty string

```cpp
if (s.empty())
    return "";
```

If the string is empty, no characters need to be added.

### B. Reverse the string

```cpp
string rev = s;
reverse(rev.begin(), rev.end());
```

For example:

```text
s   = "abcd"
rev = "dcba"
```

We need the reversed string to identify the longest prefix that matches a suffix.

### C. Build the combined string

```cpp
string concat = s + '$' + rev;
```

Suppose:

```text
s   = "aacecaaa"
rev = "aaacecaa"
```

The combined string becomes:

```text
aacecaaa$aaacecaa
```

The original string appears before the separator, and the reversed string appears after it.

The separator is important because it prevents a prefix match from crossing the boundary between the two strings.

**Note:** `$` must not occur in the input string. Under LeetCode 214's lowercase-English-letter constraints, this condition is satisfied.

### D. Build the LPS array

```cpp
int prefix = 0, suffix = 1;

while (suffix < n) {
    if (concat[prefix] == concat[suffix]) {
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
```

This is the standard KMP LPS construction.

**When characters match:**

```cpp
lps[suffix] = prefix + 1;
prefix++;
suffix++;
```

The matching prefix becomes one character longer.

**When characters mismatch and `prefix == 0`:**

```cpp
lps[suffix] = 0;
suffix++;
```

There is no shorter non-empty prefix to try.

**When characters mismatch and `prefix > 0`:**

```cpp
prefix = lps[prefix - 1];
```

We use previously calculated LPS information to try a shorter prefix without moving `suffix`.

### E. Find the longest palindromic prefix length

```cpp
int addLen = s.size() - lps[n - 1];
```

The final LPS value gives the length of the longest palindromic prefix.

Therefore:

$$
\text{Characters to add} = |s| - \text{LPS}_{\text{last}}
$$

### F. Extract the characters to add

```cpp
string add = rev.substr(0, addLen);
```

The required characters are taken from the beginning of the reversed string.

### G. Construct the shortest palindrome

```cpp
return add + s;
```

The required characters are added to the front of the original string.

---

# Dry Run

Consider:

```text
s = "aacecaaa"
```

### Step 1: Reverse the string

```text
Original: "aacecaaa"
Reverse:  "aaacecaa"
```

### Step 2: Construct the combined string

```text
concat = "aacecaaa$aaacecaa"
```

### Step 3: Build the LPS array

The complete LPS array is:

```cpp
Index:   0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16
String:  a a c e c a a a $ a  a  a  c  e  c  a  a
LPS:     0 1 0 0 0 1 2 2 0 1  2  2  3  4  5  6  7
```

The last LPS value is:

```text
lps[n - 1] = 7
```

### Step 4: Calculate characters to add

```cpp
int addLen = s.size() - lps[n - 1];
```

Using the correct longest palindromic prefix length:

```text
addLen = 8 - 7
       = 1
```

### Step 5: Extract the character

```cpp
string add = rev.substr(0, 1);
```

Since:

```text
rev = "aaacecaa"
```

We get:

```text
add = "a"
```

### Step 6: Construct the result

```cpp
return add + s;
```

```text
"a" + "aacecaaa"
= "aaacecaaa"
```

**Output:**

```text
"aaacecaaa"
```

---

# Another Dry Run: `s = "abcd"`

### Step 1: Reverse the string

```text
s   = "abcd"
rev = "dcba"
```

### Step 2: Concatenate

```text
concat = "abcd$dcba"
```

### Step 3: Find the final LPS value

There is no longer common prefix and suffix across the complete combined string.

```text
lps[n - 1] = 1  // longest Prefix as Suffix = a
```

The longest palindromic prefix is `"a"`.

### Step 4: Calculate the number of characters to add

```text
addLen = 4 - 1 = 3
```

### Step 5: Extract characters

```cpp
string add = rev.substr(0, 3);
```

Therefore:

```text
add = "dcb"
```

### Step 6: Return the result

```text
"dcb" + "abcd" = "dcbabcd"
```

---

# ⏱️ Time and Space Complexity

Let `n` be the length of the input string.

### Time Complexity: **O(n)**

* Reversing the string: `O(n)`
* Building the combined string: `O(n)`
* Building the LPS array: `O(n)`
* Extracting and concatenating the result: `O(n)`

Overall:

$$
O(n) + O(n) + O(n) = \boxed{O(n)}
$$

### Auxiliary Space Complexity: **O(n)**

We create:

* The reversed string.
* The combined string.
* The LPS array.

Each requires linear space.

Therefore, auxiliary space complexity is **O(n)**.


---

### 🎯 Interview mein yaad rakhne wali baat

**Reverse karne ka logic problem ki requirement se aata hai:** characters sirf beginning mein add karne hain. Isliye jo suffix palindrome ka part nahi ban sakta, uske characters ko reverse karke beginning mein add karte hain.

Aur `s + '$' + rev` ka use KMP/LPS se longest palindromic prefix ki length efficiently find karne ke liye hota hai.