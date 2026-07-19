# 📘 LeetCode 917: Reverse Only Letters

## 🔗 Question Link

**Link:** [LeetCode 917 - Reverse Only Letters](https://leetcode.com/problems/reverse-only-letters/?utm_source=chatgpt.com)

---

# 📝 Problem Summary

Given a string `s`.

Reverse **only the letters** in the string.

All **non-letter characters** (`-`, `1`, `@`, `#`, etc.) should remain at their original positions.

---

# Examples

### Example 1

```text
Input:
s = "ab-cd"

Output:
"dc-ba"
```

Explanation

```text
Original

a b - c d

Reverse only letters

d c - b a
```

### Example 2

```text
Input:
s = "a-bC-dEf-ghIj"

Output:
"j-Ih-gfE-dCba"
```

### Example 3

```text
Input:
s = "Test1ng-Leet=code-Q!"

Output:
"Qedo1ct-eeLg=ntse-T!"
```


---

# Main Idea

Reverse **only letters**.

Skip every non-letter character.

Example

```text
a - b c

↑     ↑
```

Swap

```text
c - b a
```

Notice

```text
-
```

remains at the same position.

---

# Intuition

Use two pointers.

```text
Left Pointer (i)

↓

a-bC-dEf-ghIj

             ↑

Right Pointer (j)
```


Move pointers according to these rules.

### Case 1

Left is NOT a letter.

```text
1

-

@

#
```

Move

```cpp
i++;
```


### Case 2

Right is NOT a letter.

Move

```cpp
j--;
```


### Case 3

Both are letters.

Swap

```cpp
swap(s[i], s[j]);

i++;

j--;
```

Repeat until

```cpp
i >= j
```

---

# Important Function

Use

```cpp
isalpha(character)
```

Example

```cpp
isalpha('A')   // true

isalpha('z')   // true

isalpha('-')   // false

isalpha('1')   // false

isalpha('@')   // false
```

---

# 📌 Algorithm

### Step 1

Take two pointers.

```cpp
i = 0;

j = n-1;
```


### Step 2

Traverse while

```cpp
i <= j
```


### Step 3

If left is not a letter

```cpp
i++;
```


### Step 4

If right is not a letter

```cpp
j--;
```


### Step 5

Otherwise

```cpp
swap(s[i], s[j]);

i++;

j--;
```

---

# Dry Run

## Input

```text
Index : 0 1 2 3 4
String: a b - c d
```

Initially

```text
i = 0

j = 4
```


## Step 1

```text
i → a

j → d
```

Both are letters.

Swap

```text
d b - c a
```

Update

```text
i = 1

j = 3
```


## Step 2

```text
i → b

j → c
```

Both letters.

Swap

```text
d c - b a
```

Update

```text
i = 2

j = 2
```

Loop ends.

Answer

```text
dc-ba
```

---

# Dry Run 2

Input

```text
a-bC-dEf-ghIj
```

Initially

```text
i → a

j → j
```

Swap

```text
j-bC-dEf-ghIa
```


Move

```text
i++

j--
```


Now

```text
i → -

Not a letter
```

Move

```text
i++
```


Now

```text
i → b

j → I
```

Swap

Continue until

```text
j-Ih-gfE-dCba
```

---

#  Pointer Movement

```text
Left not letter
        ↓
i++

----------------

Right not letter
        ↓
j--

----------------

Both letters
        ↓
Swap

i++
j--
```

---
## Time Complexity

```text
O(N)
```

Each pointer visits every character at most once.


## Space Complexity

```text
O(1)
```

No extra space is used.
