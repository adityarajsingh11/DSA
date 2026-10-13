# 📝 LeetCode 647 — Palindromic Substrings

#### Leetcode Link
[647. Palindromic Substrings — LeetCode](https://leetcode.com/problems/palindromic-substrings/)


#### GFG Link

[Palindrome Substrings Count — GeeksforGeeks](https://www.geeksforgeeks.org/problems/count-palindrome-sub-strings-of-a-string0652/1)

---

# Problem Statement

Given a string `s`, return the total number of palindromic substrings in it.

A **palindrome** is a string that reads the same forward and backward.

A **substring** is a contiguous sequence of characters within a string.

### Example 1

**Input:**

```text
s = "abc"
```

**Output:**

```text
3
```

**Explanation:**

The palindromic substrings are:

```text
"a", "b", "c"
```

Each single character is a palindrome, so the answer is `3`.

### Example 2

**Input:**

```text
s = "aaa"
```

**Output:**

```text
6
```

**Explanation:**

The palindromic substrings are:

```cpp
"a"     // index 0
"a"     // index 1
"a"     // index 2
"aa"    // indices 0-1
"aa"    // indices 1-2
"aaa"   // indices 0-2
```

Therefore, the answer is `6`.

**Important:** Identical substrings at different positions count separately.

---

# 🧠 Core Concept: Expand Around Center

A palindrome is symmetric around its center.

For example:

```text
s = "aba"

      a
     / \
    a   a

"aba" reads the same forward and backward.
```

Instead of generating every substring and checking whether it is a palindrome, we can choose a center and expand outward.

### Two types of palindromes

**Type 1: Odd-length palindrome**

Example: `"aba"`

```text
a b a
  ↑
Center = b
```

The center is a single character.

**Type 2: Even-length palindrome**

Example: `"abba"`

```text
a b b a
  ↑ ↑
 Center is between the two b's
```

The center lies between two characters.

**Key observation:** Every palindrome has either a single-character center or a center between two characters.

For a string of length `n`, there are `2*n - 1` possible centers.

For example, if `n = 3`:

```text
String:  a   b   a

Centers:
        a   b   a       → 3 character centers
          ↑   ↑         → 2 gaps between characters

Total = 3 + 2 = 5 centers
```

We check all these centers and count every palindrome found.

---

# Approach

We will use your exact approach.

### Step 1: Initialize variables

```cpp
int n = s.size();
int count = 0;
```

* `n` stores the string length.
* `count` stores the total number of palindromic substrings.

### Step 2: Consider every possible center

```cpp
for(int center = 0; center < 2 * n - 1; center++)
```

There are `2*n - 1` possible centers because we need to consider both odd-length and even-length palindromes.

### Step 3: Calculate `left` and `right`

```cpp
int left = center / 2;
int right = left + center % 2;
```

These two lines are the most important part of your code.

* `left` represents the left pointer.
* `right` represents the right pointer.

They determine whether the center is odd or even.

| `center` | `left` | `right` | `Length Type` |
| -------: | -----: | ------: | ---- |
|        0 |      0 |       0 | Odd length ka h |
|        1 |      0 |       1 | Even |
|        2 |      1 |       1 | Odd  |
|        3 |      1 |       2 | Even |
|        4 |      2 |       2 | Odd  |

When `center` is even, both pointers start at the same character.

When `center` is odd, the pointers start at adjacent characters.

### Step 4: Expand outward

```cpp
while (left >= 0 && right < n && s[left] == s[right])
```

Continue expanding while:

1. `left >= 0`: The left pointer stays inside the string.
2. `right < n`: The right pointer stays inside the string.
3. `s[left] == s[right]`: The characters match.

Whenever all three conditions hold, we have found a palindrome.

### Step 5: Count and expand

```cpp
count++;
left--;
right++;
```

* Increase `count` because a palindrome has been found.
* Move `left` one position backward.
* Move `right` one position forward.

### Step 6: Return the answer

```cpp
return count;
```

---

# Code

```cpp
class Solution {
public:
    int countSubstrings(string s) {

        int n = s.size();
        int count = 0;

        // Check every possible center
        for (int center = 0; center < 2 * n - 1; center++) {

            int left = center / 2;
            int right = left + center % 2;

            // Expand while characters match
            while (left >= 0 && right < n && s[left] == s[right]) {

                count++;

                left--;
                right++;
            }
        }

        return count;
    }
};
```

---

# Code Explanation

### A. Why `2 * n - 1`?

```cpp
for (int center = 0; center < 2 * n - 1; center++)
```

We need to consider two types of centers.

For a string of length `3`:

```text
String: a b a
```

There are three character centers:

```text
a   b   a
↑   ↑   ↑
```

And two centers between adjacent characters:

```text
a   b   a
  ↑   ↑
```

Therefore:

$$
\text{Total centers} = n + (n-1) = 2n-1
$$

### B. How do the pointers work?

```cpp
int left = center / 2;
int right = left + center % 2;
```

Let's calculate these for different values.

**When `center = 2`:**

```text
left = 2 / 2 = 1
right = 1 + 2 % 2 = 1
```

Both pointers point to the same character.

**When `center = 3`:**

```text
left = 3 / 2 = 1
right = 1 + 3 % 2 = 2
```

The pointers start at adjacent characters.

This single formula handles both types of centers.

### C. Why increment `count` inside the loop?

```cpp
count++;
```

Every successful expansion produces one palindrome.

For example, with `"aaa"`, considering the center at index `1`:

```text
First expansion:  "a"    → count++
Second expansion: "aaa"  → count++
```

The same center can produce multiple palindromes of different lengths.

### D. Why move both pointers?

```cpp
left--;
right++;
```

After counting a palindrome, we check whether it can be expanded into a larger palindrome.

For example:

```text
a b a
↑   ↑
```

After matching the outer characters, move outward again. If the next characters match and remain in bounds, another palindrome is found.

---

# Dry Run

Consider:

```text
s = "aaa"
n = 3
```

Initially:

```text
count = 0
```

The number of centers is:

```text
2 * 3 - 1 = 5
```

Therefore, `center` ranges from `0` to `4`.

### Center 0 — Odd-length palindrome

```cpp
left = 0 / 2 = 0;
right = 0 + 0 % 2 = 0;
```

Pointers:

```text
a a a
↑
L,R
```

* `s[0] == s[0]` → palindrome `"a"` → `count = 1`
* Move pointers: `left = -1`, `right = 1`
* `left < 0` → stop.

### Center 1 — Even-length palindrome

```cpp
left = 1 / 2 = 0;
right = 0 + 1 % 2 = 1;
```

Pointers:

```text
a a a
↑ ↑
L R
```

* `s[0] == s[1]` → palindrome `"aa"` → `count = 2`
* Move pointers: `left = -1`, `right = 2`
* `left < 0` → stop.

### Center 2 — Odd-length palindrome

```cpp
left = 2 / 2 = 1;
right = 1 + 2 % 2 = 1;
```

Pointers:

```text
a a a
  ↑
 L,R
```

* `s[1] == s[1]` → palindrome `"a"` → `count = 3`
* Expand: `left = 0`, `right = 2`
* `s[0] == s[2]` → palindrome `"aaa"` → `count = 4`
* Expand: `left = -1`, `right = 3`
* Out of bounds → stop.

### Center 3 — Even-length palindrome

```cpp
left = 3 / 2 = 1;
right = 1 + 3 % 2 = 2;
```

Pointers:

```text
a a a
  ↑ ↑
  L R
```

* `s[1] == s[2]` → palindrome `"aa"` → `count = 5`
* Expand: `left = 0`, `right = 3`
* `right >= n` → stop.

### Center 4 — Odd-length palindrome

```cpp
left = 4 / 2 = 2;
right = 2 + 4 % 2 = 2;
```

Pointers:

```text
a a a
    ↑
   L,R
```

* `s[2] == s[2]` → palindrome `"a"` → `count = 6`
* Expand: `left = 1`, `right = 3`
* `right >= n` → stop.

### Dry Run Summary

| Center | Palindromes found | Count after center |
| -----: | ----------------- | -----------------: |
|      0 | `"a"`             |                  1 |
|      1 | `"aa"`            |                  2 |
|      2 | `"a"`, `"aaa"`    |                  4 |
|      3 | `"aa"`            |                  5 |
|      4 | `"a"`             |                  6 |

**Final output:**

```text
6
```

---

# Time and Space Complexity

Let `n` be the length of the string.

### Time Complexity: **O(n²)**

There are `2*n - 1` possible centers.

In the worst case, each center expands up to `O(n)` positions.

Therefore:

$$
O(n)\times O(n)=\boxed{O(n^2)}
$$

For example, in `"aaaaa"`, many centers can expand across several matching characters.

### Auxiliary Space Complexity: **O(1)**

We only use a few variables:

* `n`
* `count`
* `center`
* `left`
* `right`

No additional array or DP table is required.

Therefore, auxiliary space complexity is **O(1)**.
