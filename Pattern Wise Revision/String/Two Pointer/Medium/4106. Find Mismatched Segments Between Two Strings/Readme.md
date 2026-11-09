# 📝 LeetCode 4106 – Find Mismatched Segments Between Two Strings

### LeetCode Link
[4106. Find Mismatched Segments Between Two Strings](https://leetcode.com/problems/find-mismatched-segments-between-two-strings/)

---

# Problem Statement

You are given two strings `s1` and `s2` of equal length.

A **mismatched segment** is a continuous group of characters where the characters at corresponding positions in both strings are different.

Return a 2D array containing pairs of substrings representing each mismatched segment.

Each pair contains:
- First substring from `s1`.
- Corresponding substring from `s2`.

Return the segments in increasing order of their starting indices.

## Example

**Input:**
```cpp
s1 = "earth";
s2 = "empty";
```

**Output:**
```cpp
[["ar", "mp"], ["h", "y"]]
```

### Explanation

Compare both strings index by index:

```text
Index:  0   1   2   3   4
s1:     e   a   r   t   h
s2:     e   m   p   t   y
        ✓   ✗   ✗   ✓   ✗
```

- Index 0: `e == e` → Matching.
- Index 1: `a != m` → Mismatch.
- Index 2: `r != p` → Mismatch.
- Index 3: `t == t` → Matching.
- Index 4: `h != y` → Mismatch.

Therefore, we get two mismatched segments:

```text
Segment 1:
s1 = "ar"
s2 = "mp"

Segment 2:
s1 = "h"
s2 = "y"
```

---

# Approach: Two Pointers + String

### Core Concept ⭐

We need to find continuous groups of mismatched characters.

We will use:

| Variable | Purpose |
|---|---|
| `i` | Traverse both strings |
| `part1` | Store mismatched characters from `s1` |
| `part2` | Store mismatched characters from `s2` |
| `ans` | Store all mismatched segments |

### Logic

There are two cases:

**Case 1: Characters are equal**

```cpp
if (s1[i] == s2[i])
```

- Store the previous mismatched segment if it exists.
- Clear `part1` and `part2`.
- Move to the next index.

**Case 2: Characters are different**

```cpp
else
```

- Add the character from `s1` to `part1`.
- Add the character from `s2` to `part2`.
- Move to the next index.

**Important:** After the loop, check whether any mismatched segment is left. This handles cases where the last characters are different.

---

# C++ Code

```cpp
class Solution {
public:
    vector<vector<string>> findMismatchedSegments(string s1, string s2) {

        vector<vector<string>> ans;

        int i = 0;

        string part1 = "";
        string part2 = "";

        while (i < s1.size() && i < s2.size()) {

            // Case 1: Characters are matching
            if (s1[i] == s2[i]) {

                // Store previous mismatched segment
                if (!part1.empty()) {
                    ans.push_back({part1, part2});
                }

                // Clear for the next segment
                part1 = "";
                part2 = "";
            }

            // Case 2: Characters are different
            else {

                part1 += s1[i];
                part2 += s2[i];
            }

            i++;
        }

        // Store the last mismatched segment
        if (!part1.empty()) {
            ans.push_back({part1, part2});
        }

        return ans;
    }
};
```

---

# Dry Run

**Input:**
```cpp
s1 = "earth";
s2 = "empty";
```

Initially:

```cpp
i = 0;
part1 = "";
part2 = "";
ans = {};
```

### Iteration 1

```text
i = 0

s1[0] = 'e'
s2[0] = 'e'
```

Characters are equal.

```text
part1 = ""
part2 = ""
```

Move `i` to 1.

### Iteration 2

```text
i = 1

s1[1] = 'a'
s2[1] = 'm'
```

Characters are different.

Add them:

```cpp
part1 = "a";
part2 = "m";
```

### Iteration 3

```text
i = 2

s1[2] = 'r'
s2[2] = 'p'
```

Characters are different.

Add them:

```cpp
part1 = "ar";
part2 = "mp";
```

### Iteration 4

```text
i = 3

s1[3] = 't'
s2[3] = 't'
```

Characters are equal.

Store the previous segment:

```cpp
ans.push_back({"ar", "mp"});
```

Clear temporary strings:

```cpp
part1 = "";
part2 = "";
```

### Iteration 5

```text
i = 4

s1[4] = 'h'
s2[4] = 'y'
```

Characters are different.

Add them:

```cpp
part1 = "h";
part2 = "y";
```

### Loop Ends

Now `i = 5`, so the loop stops.

But `part1` and `part2` are not empty.

Therefore, store the last segment:

```cpp
ans.push_back({"h", "y"});
```

### Final Answer

```cpp
ans = {
    {"ar", "mp"},
    {"h", "y"}
};
```

---

# Important Concepts

### 1. `string.empty()`

Checks whether a string is empty.

```cpp
string s = "";

if (s.empty()) {
    cout << "String is empty";
}
```

### 2. String Concatenation

Use `+=` to add characters to a string.

```cpp
string s = "";

s += 'a';
s += 'b';

cout << s;  // ab
```

### 3. `vector<vector<string>>`

Used to store multiple pairs of strings.

```cpp
vector<vector<string>> ans;

ans.push_back({"ar", "mp"});
ans.push_back({"h", "y"});
```

Output:
```text
[["ar", "mp"], ["h", "y"]]
```

---

# Time and Space Complexity

Let `n` be the length of both strings.

| Complexity | Value | Explanation |
|---|---|---|
| Time | O(n) | Each character is visited once. |
| Auxiliary Space | O(n) | Temporary strings can store up to n characters. |
| Output Space | O(n) | Stores the mismatched substrings. |
