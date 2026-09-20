# 📝 LeetCode 1832 - Check if the Sentence Is Pangram

### LeetCode Link

[1832. Check if the Sentence Is Pangram](https://leetcode.com/problems/check-if-the-sentence-is-pangram/)

### GFG Link

[Panagram Checking](https://www.geeksforgeeks.org/problems/pangram-checking-1587115620/1)

---

# Problem Statement

A **pangram** is a sentence that contains **every letter from `a` to `z` at least once**.

Given a string `sentence`, return `true` if it is a pangram, otherwise return `false`.

### Example

```text
sentence = "thequickbrownfoxjumpsoverthelazydog"
```

It contains:

```text
a b c d e f g h i j k l m
n o p q r s t u v w x y z
```

So:

```text
true ✅
```

---

# Core Concept ⭐

There are exactly **26 lowercase English letters**.

Create a boolean array:

```cpp
vector<bool> alpha(26, false);
```

Mapping:

```text
a → 0
b → 1
c → 2
...
z → 25
```

Using:

```cpp
sentence[i] - 'a'
```

we find the correct index.

---

# Code

```cpp
class Solution {
public:
    bool checkIfPangram(string sentence) {

        vector<bool> alpha(26, 0);

        for(int i = 0; i < sentence.size(); i++) {
            alpha[sentence[i] - 'a'] = true;
        }

        for(int i = 0; i < 26; i++) {
            if(alpha[i] == false)
                return false;
        }

        return true;
    }
};
```

---

# Dry Run

Suppose:

```text
sentence = "abc"
```

Initially:

```text
alpha:
a b c d e f ... z
0 0 0 0 0 0 ... 0
```

### `i = 0`

```text
sentence[0] = 'a'

'a' - 'a' = 0
```

```text
alpha[0] = true
```

### `i = 1`

```text
'b' - 'a' = 1
```

```text
alpha[1] = true
```

### `i = 2`

```text
'c' - 'a' = 2
```

```text
alpha[2] = true
```

But:

```text
d → false
e → false
...
z → false
```

Therefore:

```text
false ❌
```

---

# Why No `isalpha()`?

For **LeetCode 1832**, the input constraint says the sentence contains **lowercase English letters and spaces**, so:

```cpp
sentence[i] - 'a'
```

is safe.

If the input could contain uppercase letters or special characters, then we would need additional handling.

---

# Complexity

Let `n = sentence.length()`.

### Time

```text
O(n)
```

We traverse the sentence once and then check 26 letters.

More precisely:

```text
O(n + 26) = O(n)
```

### Space

```text
O(26) = O(1)
```

Because the array always has only 26 positions.

