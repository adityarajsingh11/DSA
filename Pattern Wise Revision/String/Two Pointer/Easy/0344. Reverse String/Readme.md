# 📝 LeetCode 344 - Reverse String

### LeetCode Link

[344. Reverse String](https://leetcode.com/problems/reverse-string/)

### GFG Link

[Reverse a String](https://www.geeksforgeeks.org/problems/reverse-a-string/1)

---

# Problem Statement

You are given a string represented as a `vector<char>`.

You have to **reverse the string in-place**.

### Example

```text
Input:
s = ['h', 'e', 'l', 'l', 'o']

Output:
['o', 'l', 'l', 'e', 'h']
```

---

# ⭐ Core Concept — Two Pointers

We use two pointers:

```text
start →                         ← end
['h', 'e', 'l', 'l', 'o']
```

* `start` points to the first character.
* `end` points to the last character.
* Swap both.
* Move `start` forward.
* Move `end` backward.

```text
Step 1:

start →                  ← end
        h   e   l   l   o
            ↓                       
          swap(h,o)

        o   e   l   l   h
            ↑       ↑
        start       end
```

Continue until the pointers meet/cross.

---

# Full Code

```cpp
class Solution {
public:
    void reverseString(vector<char>& s) {

        int n = s.size();

        int start = 0;
        int end = n - 1;

        while(start <= end) {

            swap(s[start], s[end]);

            start++;
            end--;
        }
    }
};
```

---

# 🔍 Code Explanation

### 1. Find size

```cpp
int n = s.size();
```

For:

```text
['h','e','l','l','o']
```

`n = 5`

---

### 2. Initialize two pointers

```cpp
int start = 0;
int end = n - 1;
```

```text
index:  0   1   2   3   4
        h   e   l   l   o
        ↑               ↑
      start            end
```

---

### 3. Swap

```cpp
swap(s[start], s[end]);
```

```text
h e l l o
↓       ↓
o e l l h
```

---

### 4. Move pointers

```cpp
start++;
end--;
```

Now:

```text
o e l l h
  ↑   ↑
start end
```

Again swap.

---

# 🔄 Dry Run

Input:

```text
h e l l o
```

| Step    | start | end | Array       |
| ------- | ----: | --: | ----------- |
| Initial |     0 |   4 | `h e l l o` |
| Swap    |     0 |   4 | `o e l l h` |
| Move    |     1 |   3 | `o e l l h` |
| Swap    |     1 |   3 | `o l l e h` |
| Move    |     2 |   2 | `o l l e h` |
| Swap    |     2 |   2 | `o l l e h` |
| Move    |     3 |   1 | Stop        |

Final:

```text
o l l e h
```

### Why `start <= end`?

When:

```text
start == end
```

there is only one middle character.

Swapping it with itself doesn't change anything.

You can also use:

```cpp
while(start < end)
```

which is slightly cleaner because we don't need to swap the middle element.

---

# ⏱️ Complexity

### Time Complexity

```text
O(n)
```

We visit approximately half of the characters, but asymptotically it is `O(n)`.

### Space Complexity

```text
O(1)
```

Because reversal is done **in-place** using only two pointers.

