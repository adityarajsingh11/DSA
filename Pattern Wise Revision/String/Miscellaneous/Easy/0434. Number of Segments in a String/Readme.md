# 📘 LeetCode 434: Number of Segments in a String

## 🔗 Question Link

**Link:** [LeetCode 434 - Number of Segments in a String](https://leetcode.com/problems/number-of-segments-in-a-string/?utm_source=chatgpt.com)

---

# 📝 Problem Summary

Given a string `s`, return the **number of segments (words)**.

A **segment** is a continuous sequence of **non-space characters**.

The string may contain:

* Leading spaces
* Trailing spaces
* Multiple spaces

---

# Example 1

```text
Input

s = "Hello, my name is John"
```

Words

```text
Hello,

my

name

is

John
```

Output

```text
5
```

---

#  Example 2

```text
Input

s = " Hello   World "
```

Words

```text
Hello

World
```

Output

```text
2
```

---

# 💡 Intuition

Don't count spaces.

Instead, count **where a new word starts**.

A new word starts when:

* Current character is **not** a space.
* Previous character is a space **or** current character is the first character.

---

# 📌 Algorithm

### Step 1

Traverse the string.

```cpp
for(int i=0;i<s.size();i++)
```

### Step 2

Check whether the current character is the start of a new word.

```cpp
if(s[i] != ' ' && (i == 0 || s[i-1] == ' '))
```


### Step 3

If yes,

```cpp
count++;
```


### Step 4

Return count.


# 🎯 Why This Condition?

```cpp
s[i] != ' ' && (i == 0 || s[i-1] == ' ')
```

It means

```text
Current character is a letter

AND

It is either

• First character of the string

OR

• Previous character is a space
```

So,

```text
Current character is the beginning of a new word.
```

---
# Dry Run

### Input

```text id="5idtfj"
s = " Hello   World "
```

### Index

```text id="09dwzx"
Index : 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15

Char  : _ H e l l o _ _ _ W  o  r  l  d  _
```

(`_` = space)

Initially

```text id="vtulxq"
count = 0
```



## i = 0

```text id="7lhqrr"
s[0] = ' '
```

Condition

```cpp id="d49q7t"
s[i] != ' '
```

False ❌

```text id="z8vclb"
count = 0
```


## i = 1

```text id="ywlvj4"
s[1] = 'H'

Previous = ' '
```

Condition

```cpp id="lq6ik5"
'H' != ' '

AND

Previous is space
```

True ✅

```text id="74h5i5"
count = 1
```


## i = 2

```text id="xygdsy"
s[2] = 'e'

Previous = 'H'
```

Previous is **not** a space.

No new word.

```text id="6lnyjm"
count = 1
```


## i = 3, 4, 5

Characters

```text id="xpvjlwm"
l

l

o
```

Previous character is not a space.

```text id="3rv8lk"
count = 1
```


## i = 6, 7, 8

Spaces

Condition fails.

```text id="5v8hry"
count = 1
```


## i = 9

```text id="h6sgzx"
s[9] = 'W'

Previous = ' '
```

Condition

```cpp id="vl5mvb"
'W' != ' '

AND

Previous is space
```

True ✅

```text id="8b5s6v"
count = 2
```

## i = 10,11,12,13

Characters

```text id="jlwmzr"
o

r

l

d
```

Previous is not a space.

```text id="4mbufb"
count = 2
```


## i = 14

Space

Condition fails.

```text id="06s6b9"
count = 2
```

## Final Answer

```text id="mkjlwm"
count = 2
```

---

##  Time Complexity

```text
O(N)
```

One traversal of the string.


##  Space Complexity

```text
O(1)
```

No extra space used.
