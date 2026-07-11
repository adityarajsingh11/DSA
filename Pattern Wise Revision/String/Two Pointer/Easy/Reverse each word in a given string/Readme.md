# 📘 GFG: Reverse Each Word in a Given String

## 🔗 Question Link

**Link:** [GFG - Reverse each word in a given string](https://www.geeksforgeeks.org/problems/reverse-each-word-in-a-given-string1001/1?utm_source=chatgpt.com)

---

# 📝 Problem Summary

You are given a string `s`.

You need to:

* Reverse **each word individually**.
* Keep the **order of words the same**.
* Remove **leading spaces**.
* Remove **trailing spaces**.
* Replace **multiple spaces** with a **single space**.

---

# 📌 Example

### Input

```text
" i like this program very much "
```

### Output

```text
"i ekil siht margorp yrev hcum"
```

---

# 🧠 Difference Between LeetCode 557 & GFG

| LeetCode 557       | GFG                                          |
| ------------------ | -------------------------------------------- |
| Single spaces only | Leading, trailing & multiple spaces possible |
| Reverse every word | Reverse every word                           |
| Reverse in-place   | Build a new cleaned string                   |

---

# 💡 Intuition

Traverse the string word by word.

For every word:

1. Skip extra spaces.
2. Find the current word.
3. Reverse the word.
4. Add it to the answer.
5. Add only one space between words.

---

# 📌 Algorithm

### Step 1

Skip leading and multiple spaces.

```cpp
while(start < n && s[start] == ' ')
    start++;
```

### Step 2

Find the end of the current word.

```cpp
end = start;

while(end < n && s[end] != ' ')
    end++;
```


### Step 3

Reverse the word.

```cpp
left = start;
right = end - 1;

while(left < right){

    swap(s[left], s[right]);

    left++;

    right--;
}
```


### Step 4

Before adding a new word

```cpp
if(!ans.empty())
    ans += " ";
```

This ensures:

* No leading space
* No trailing space
* Only one space between words


### Step 5

Copy the reversed word.

```cpp
for(int i=start;i<end;i++)
    ans += s[i];
```


### Step 6

Move to next word.

```cpp
start = end + 1;
```

Repeat.
---
Good catch! 👏 You're right. I missed the `ans += " "` step. Since your code uses:

```cpp
if (!ans.empty())
    ans += " ";
```

the dry run should include it.

---

# Dry Run

### Input

```text
s = " i like   this "
```

Initially

```text
start = 0

ans = ""
```


## Iteration 1

### Skip Spaces

```text
start : 0 → 1
```

### Find Word

```text
start = 1

end = 2

Word = "i"
```

### Reverse

```text
left = 1

right = 1

No swap
```

### Add Space

```cpp
if(!ans.empty())
```

```text
false
```

No space added.

### Copy Word

```text
ans = "i"
```

### Move

```text
start = end + 1

start = 3
```


## Iteration 2

### Find Word

```text
start = 3

end = 7

Word = "like"
```

### Reverse

```text
left = 3

right = 6

like

↓

ekil
```

### Add Space

```cpp
if(!ans.empty())
```

```text
true
```

```cpp
ans += " ";
```

```text
ans = "i "
```

### Copy Word

```text
ans = "i ekil"
```

### Move

```text
start = 8
```

## Iteration 3

### Skip Multiple Spaces

```text
start

8 → 9 → 10 → 11
```

### Find Word

```text
start = 11

end = 15

Word = "this"
```

### Reverse

```text
left = 11

right = 14

this

↓

siht
```

### Add Space

```cpp
if(!ans.empty())
```

```text
true
```

```cpp
ans += " ";
```

```text
ans = "i ekil "
```

### Copy Word

```text
ans = "i ekil siht"
```

### Move

```text
start = 16
```

Loop Ends.



## Final Answer

```text
i ekil siht
```
---

# 🎯 Why Skip Spaces?

The GFG question says the input may contain:

* Leading spaces
* Trailing spaces
* Multiple spaces between words

Example

```text
"   hello   world   "
```

Initially

```text
start = 0

s[start] = ' '
```

If we **don't skip spaces**, then

```cpp
end = start;
```

Now,

```text
start = 0

end = 0
```

Since `s[end]` is already a space, the loop

```cpp
while(end < n && s[end] != ' ')
```

doesn't execute.

So,

```text
Word = ""
```

(an empty word)

This is **wrong** because we want the word `"hello"`.


### Solution

First skip all spaces.

```cpp
while(start < n && s[start] == ' ')
    start++;
```

Now,

```text
start

0 → 1 → 2 → 3
```

Current character

```text
hello
^
start
```

Now we correctly find

```text
Word = "hello"
```

---

# 🎯 Why `right = end-1`?

After loop

```text
hello

     ↑

end
```

`end` points to

* Space
* OR End of string

Actual last character

```text
end-1
```

Hence

```cpp
right=end-1;
```

---

# 🎯 Why

```cpp
if(!ans.empty())
```

Meaning

```text
If answer already contains a word,
then add one space before the next word.
```

Example

First word

```text
ans=""
```

No space.

Second word

```text
ans="hello"
```

Add

```text
" "
```

Result

```text
hello world
```

---

## ⏱️ Time Complexity

Traversing string

```text
O(N)
```

Reversing words

```text
O(N)
```

Overall

```text
O(N)
```

## 📦 Space Complexity

```text
O(N)
```

Extra string

```cpp
ans
```

is used.
