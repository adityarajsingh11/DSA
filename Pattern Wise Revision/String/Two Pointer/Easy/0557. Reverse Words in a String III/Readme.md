# 📘 LeetCode 557: Reverse Words in a String III

## 🔗 Question Link

**Problem:** LeetCode 557 - Reverse Words in a String III

**Link:** [LeetCode 557 - Reverse Words in a String III](https://leetcode.com/problems/reverse-words-in-a-string-iii/?utm_source=chatgpt.com)

---

# 📝 Problem Summary

Given a string `s`, reverse **each word individually**.

* ✅ Reverse characters inside every word.
* ✅ Keep the order of words the same.
* ✅ Spaces remain at the same positions.

---

#  Example 1

```text
Input

s = "Let's take LeetCode contest"
```

Output

```text
"s'teL ekat edoCteeL tsetnoc"
```

Notice

```text
Let's

↓

s'teL
```

Word order does **not** change.

---

#  Example 2

```text
Input

s = "God Ding"
```

Output

```text
"doG gniD"
```

---

# 💡 Intuition

We traverse the string word by word.

For every word:

1. Find where the word starts.
2. Find where the word ends (space or end of string).
3. Reverse that word.
4. Move to the next word.

---

# 📌 Algorithm

### Step 1

Start from

```cpp
start = 0;
```


### Step 2

Find the end of the current word.

```cpp
while(end < n && s[end] != ' ')
    end++;
```

### Step 3

Reverse the current word using two pointers.

```cpp
left = start;

right = end - 1;
```

### Step 4

Move to the next word.

```cpp
start = end + 1;
```

Repeat until the string ends.

---

#  Complete Dry Run

## Input

```text
s = "God Ding"
```

Indexes

```text
G o d   D i n g
0 1 2 3 4 5 6 7
```

Initially

```text
start = 0
```


## Iteration 1

Current Word

```text
God
```

### Find End

```text
start = 0

end moves

0 → 1 → 2 → 3(space)
```

Now

```text
start = 0

end = 3
```

Current word

```text
0 → 2

God
```


### Reverse

```text
left = 0

right = 2
```

Swap

```text
G ↔ d
```

String

```text
doG Ding
```

Pointers

```text
left = 1

right = 1
```

Stop.


### Move to Next Word

```cpp
start = end + 1

start = 4
```


## Iteration 2

Current Word

```text
Ding
```

### Find End

```text
end

4 → 5 → 6 → 7 → 8(end)
```

Now

```text
start = 4

end = 8
```

Current Word

```text
Ding
```

### Reverse

```text
left = 4

right = 7
```

Swap

```text
D ↔ g
```

String

```text
doG ginD
```

Pointers

```text
left = 5

right = 6
```

Swap

```text
i ↔ n
```

Final String

```text
doG gniD
```


### Move

```cpp
start = 9
```

Loop Ends.

---

# 🎯 Why `end-1`?

Suppose

```text
God
```

After loop

```text
end = 3
```

But

```text
index 3

=

space
```

Actual last character is

```text
index 2
```

So

```cpp
right = end - 1;
```

---

# Why `start = end + 1`?

Example

```text
God Ding

   ↑
 Space
```

After finishing one word,

move **after the space**.

```cpp
start = end + 1;
```

---

# 🎯 Why Two Pointers?

To reverse a word efficiently.

Example

```text
God

↓

left      right

G  o  d
```

Swap

```text
d  o  G
```

Time

```text
O(length of word)
```

---

## ⏱️ Time Complexity

Each character is visited once.

```text
O(N)
```

## 📦 Space Complexity

```text
O(1)
```

No extra string is created.
