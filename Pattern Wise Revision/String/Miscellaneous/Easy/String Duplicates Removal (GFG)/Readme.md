# 📝 GFG - String Duplicates Removal

### GFG Link

[Remove duplicates from a string](https://www.geeksforgeeks.org/problems/remove-all-duplicates-from-a-given-string4321/1)

---

# 📌 Problem Statement

Given a string `s`, remove all **duplicate characters** and return a string containing only the **first occurrence** of every character.

### Example

```text
Input:
"banana"

Output:
"ban"
```

Why?

```text
b → first time → add
a → first time → add
n → first time → add
a → duplicate → skip
n → duplicate → skip
a → duplicate → skip
```

So:

```text
"banana"
   ↓
"ban"
```

---

# ⭐ Core Concept

There are two approaches in your code.

### Method 1 — Search inside `ans`

```text
Current character
      ↓
Search in ans
      ↓
Found? ── Yes → Skip
   │
   No
   ↓
Add to ans
```

### Method 2 — `visited[256]`

Instead of searching the complete `ans`, we maintain a boolean array:

```text
visited[character] = true
```

Meaning:

> This character has already appeared.

Method 2 is much better because checking whether a character was visited takes **O(1)** average/constant time.

---

# 1️⃣ Method 1 — Nested Loop

## Full Code

```cpp
class Solution {
public:
    string removeDuplicates(string &s) {

        string ans = "";

        for(int i = 0; i < s.size(); i++) {

            bool found = false;

            // Check if character already exists in ans
            for(int j = 0; j < ans.size(); j++) {

                if(ans[j] == s[i]) {
                    found = true;
                    break;
                }
            }

            // Character not found → add it
            if(found == false) {
                ans += s[i];
            }
        }

        return ans;
    }
};
```

---

# 🔍 Method 1 Explanation

Suppose:

```text
s = "banana"
```

Initially:

```text
ans = ""
```

### `i = 0`

```text
s[i] = 'b'
```

`ans` is empty, so `b` is not found.

```text
ans = "b"
```

---

### `i = 1`

```text
s[i] = 'a'
```

Search:

```text
ans = "b"
```

`a` is not present.

```text
ans = "ba"
```

---

### `i = 2`

```text
s[i] = 'n'
```

Search:

```text
b a
```

`n` not found.

```text
ans = "ban"
```

---

### `i = 3`

```text
s[i] = 'a'
```

Search:

```text
b a n
  ↑
```

`a` found.

So:

```text
found = true
```

Don't add it.

```text
ans = "ban"
```

---

### Remaining characters

```text
n → already exists → skip
a → already exists → skip
```

Final:

```text
"ban"
```

---

# ⏱️ Method 1 Complexity

For every character, you may search through `ans`.

### Time

```text
O(n²)
```

### Space

```text
O(n)
```

because of `ans`.

---

# 2️⃣ Method 2 — Visited Array ⭐

Your second solution:

```cpp
class Solution {
public:
    string removeDuplicates(string &s) {

        string ans = "";
        bool visited[256] = {false};

        for(int i = 0; i < s.size(); i++) {

            if(!visited[s[i]]) {

                ans += s[i];

                visited[s[i]] = true;
            }
        }

        return ans;
    }
};
```

This is the better approach.

---

# ⭐ Core Idea of `visited[256]`

We create:

```cpp
bool visited[256] = {false};
```

Initially every position contains:

```text
false
```

Meaning:

```text
Character has NOT appeared yet.
```

When we see a character:

```cpp
visited[s[i]] = true;
```

we mark it as visited.

---

# 🔍 Why 256?

ASCII characters are commonly represented using values from:

```text
0 → 255
```

So:

```cpp
visited[256]
```

gives us a slot for every possible unsigned 8-bit character value.

For example:

```text
'a' → ASCII 97
'b' → ASCII 98
'n' → ASCII 110
```

So:

```cpp
visited['a']
```

means:

```cpp
visited[97]
```

---

# 🔄 Detailed Dry Run

Input:

```text
s = "banana"
```

Initially:

```text
ans = ""
```

All:

```text
visited[x] = false
```

---

### Step 1

```text
s[i] = 'b'
```

```cpp
visited['b'] == false
```

So add:

```text
ans = "b"
```

Mark:

```cpp
visited['b'] = true;
```

---

### Step 2

```text
s[i] = 'a'
```

Not visited:

```text
visited['a'] = false
```

Add:

```text
ans = "ba"
```

Mark:

```text
visited['a'] = true
```

---

### Step 3

```text
s[i] = 'n'
```

Not visited.

```text
ans = "ban"
```

Mark `n` visited.

---

### Step 4

```text
s[i] = 'a'
```

Now:

```text
visited['a'] = true
```

Therefore:

```cpp
if(!visited[s[i]])
```

becomes:

```cpp
if(!true)
```

which is:

```text
false
```

So we **skip** `a`.

---

### Step 5

```text
'n'
```

Already visited → skip.

### Step 6

```text
'a'
```

Already visited → skip.

Final:

```text
ans = "ban"
```

---

# 📊 Dry Run Table

|  i | `s[i]` | Already visited? | `ans` |
| -: | :----: | :--------------: | :---- |
|  0 |    b   |         ❌        | `b`   |
|  1 |    a   |         ❌        | `ba`  |
|  2 |    n   |         ❌        | `ban` |
|  3 |    a   |         ✅        | `ban` |
|  4 |    n   |         ✅        | `ban` |
|  5 |    a   |         ✅        | `ban` |

Final answer:

```text
"ban"
```

---

# 🧠 Important Line

```cpp
if(!visited[s[i]])
```

Break it down:

```cpp
visited[s[i]]
```

asks:

> Has this character already appeared?

If:

```text
false
```

then:

```text
!false = true
```

So we enter the condition and add the character.

Then:

```cpp
visited[s[i]] = true;
```

marks it as seen.

---

# ⚖️ Method 1 vs Method 2

| Feature           | Method 1        | Method 2       |
| ----------------- | --------------- | -------------- |
| Technique         | Search in `ans` | Visited array  |
| Nested loop       | Yes             | No             |
| Time              | `O(n²)`         | `O(n)`         |
| Extra tracking    | No              | `visited[256]` |
| Beginner friendly | ✅               | ⭐              |
| Preferred         | ❌               | ✅              |


---

# ⏱️ Complexity — Method 2

Let `n = s.size()`.

### Time Complexity

```text
O(n)
```

Each character is processed once.

### Space Complexity

```text
O(1)
```

because `visited[256]` has a **fixed size**, independent of `n`.

`ans` itself takes `O(n)` space for the output, but auxiliary space is `O(1)`.
