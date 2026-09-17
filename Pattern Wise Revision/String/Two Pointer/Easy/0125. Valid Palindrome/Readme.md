# 📝 LeetCode 125 - Valid Palindrome

### LeetCode Link

[125. Valid Palindrome](https://leetcode.com/problems/valid-palindrome/)

### GFG Link

[Palindrome String](https://www.geeksforgeeks.org/problems/palindrome-string0817/1)

---

# 📌 Problem Statement

Given a string `s`, determine whether it is a **palindrome** after:

1. Converting uppercase letters to lowercase.
2. Ignoring all characters that are **not alphanumeric**.

### Alphanumeric means:

```text
a-z
A-Z
0-9
```

### Example 1

```text
Input:
"A man, a plan, a canal: Panama"

Output:
true
```

After removing spaces and special characters and converting to lowercase:

```text
"amanaplanacanalpanama"
```

It reads the same from both directions.

### Example 2

```text
Input:
"race a car"

Output:
false
```

Clean string:

```text
"raceacar"
```

Reverse:

```text
"racaecar"
```

Not the same → `false`.

---

# ⭐ Core Concept — Two Pointers

We use two pointers:

```text
start →                         ← end
 A   m   a   n   ,   a   n   a
```

* `start` moves from **left → right**
* `end` moves from **right → left**
* Ignore non-alphanumeric characters.
* Convert both characters to lowercase.
* Compare them.

Basic pattern:

```text
start                         end
  ↓                            ↓
 [ characters to compare ]
  ↓                            ↓
skip unwanted characters
  ↓                            ↓
compare
  ↓                            ↓
start++                  end--
```

---

# 💻 Full Code

```cpp
class Solution {
public:
    bool isPalindrome(string s) {

        int n = s.size();

        int start = 0;
        int end = n - 1;

        while(start < end) {

            // Skip non-alphanumeric characters
            while(start < end && !isalnum(s[start]))
                start++;

            while(start < end && !isalnum(s[end]))
                end--;

            // Compare in lowercase
            if(tolower(s[start]) != tolower(s[end]))
                return false;

            start++;
            end--;
        }

        return true;
    }
};
```

---

# 🔍 Code Explanation

## 1. Initialize two pointers

```cpp
int start = 0;
int end = n - 1;
```

For:

```text
"race a car"
```

```text
index:  0 1 2 3 4 5 6 7 8 9
        r a c e   a   c a r
        ↑                       ↑
      start                    end
```

---

# 2. Skip non-alphanumeric characters

```cpp
while(start < end && !isalnum(s[start]))
    start++;
```

`isalnum()` checks whether a character is a letter or digit.

Example:

```text
' '  → false
','  → false
':'  → false
'a'  → true
'7'  → true
```

So if:

```text
"abc, ,xyz"
```

pointer encounters `,` or space, it skips them.

---

## Why `start < end` is also checked?

```cpp
while(start < end && !isalnum(s[start]))
```

Suppose all remaining characters are special characters.

We don't want `start` to move beyond `end`.

So:

```cpp
start < end
```

keeps the pointers within the comparison range.

Same logic applies to `end`.

---

# 3. Skip non-alphanumeric from right

```cpp
while(start < end && !isalnum(s[end]))
    end--;
```

Example:

```text
"a b c !"
```

`end` will skip:

```text
!
```

and move to:

```text
c
```

---

# 4. Convert to lowercase and compare

```cpp
if(tolower(s[start]) != tolower(s[end]))
    return false;
```

Why `tolower()`?

Because uppercase and lowercase should be treated as the same.

For example:

```text
'A' == 'a'
```

for this problem.

So:

```cpp
tolower('A') → 'a'
tolower('a') → 'a'
```

Therefore they match.

---

# 5. Move both pointers

```cpp
start++;
end--;
```

After comparing:

```text
start →                     ← end
```

we move toward the center.

---

# 🔄 Detailed Dry Run

Input:

```text
"A man, a plan, a canal: Panama"
```

We conceptually compare:

```text
A
↓
P
```

After lowercase:

```text
a == a
```

Move inward.

Next:

```text
m == m
```

Next:

```text
a == a
```

Next:

```text
n == n
```

Special characters/spaces are skipped:

```text
" , "
" "
":"
```

Eventually all valid characters match.

Therefore:

```text
return true;
```

---

# 🧠 Important Example

Consider:

```text
"race a car"
```

Pointers initially:

```text
r                         r
↑                         ↑
start                     end
```

Match:

```text
r == r
```

Move inward.

```text
a                       a
↑                       ↑
```

Match.

Then:

```text
c                   c
```

Match.

Then:

```text
e             a
↑             ↑
```

Now:

```text
e != a
```

Therefore:

```cpp
return false;
```

---

# ⭐ Why We Don't Create a New Clean String?

A simple approach could be:

```text
Original String
      ↓
Remove special characters
      ↓
Convert to lowercase
      ↓
Create clean string
      ↓
Check palindrome
```

But this requires extra space.

Your approach directly works on the original string using **two pointers**.

```text
Original String
      ↓
Two Pointers
      ↓
Skip unwanted characters
      ↓
Compare
```

So auxiliary space is `O(1)`.

---

# 🧩 Important STL Functions

### `isalnum()`

Checks whether character is a letter or digit.

```cpp
isalnum('A')  // true
isalnum('5')  // true
isalnum(' ')  // false
isalnum('@')  // false
```

### `tolower()`

Converts character to lowercase.

```cpp
tolower('A')  // 'a'
tolower('Z')  // 'z'
tolower('b')  // 'b'
```

---

# ⚠️ Important Edge Cases

### 1. Empty string

```text
""
```

Result:

```text
true
```

---

### 2. Only spaces/special characters

```text
", , ,"
```

There are no meaningful characters to compare.

Result:

```text
true
```

---

### 3. Single character

```text
"a"
```

`start == end`, so loop doesn't need to run.

Result:

```text
true
```

---

### 4. Numbers

Numbers are alphanumeric too.

```text
"1221"
```

Result:

```text
true
```

---

# ⏱️ Complexity

### Time Complexity

```text
O(n)
```

Each character is processed at most a constant number of times.

### Space Complexity

```text
O(1)
```

We don't create another string or array.
