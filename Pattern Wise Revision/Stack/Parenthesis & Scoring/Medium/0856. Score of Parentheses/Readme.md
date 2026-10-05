# 📝 LeetCode 856 - Score of Parentheses

### LeetCode Link

[856. Score of Parentheses](https://leetcode.com/problems/score-of-parentheses/)

### GFG Link

[Score of Parentheses](https://www.geeksforgeeks.org/problems/score-of-parentheses-string/1)


---

# Problem Statement

Given a balanced parentheses string `s`, calculate its **score** according to these rules:

```text
() = 1
AB = A + B ,  where A and B are balanced parentheses strings.
(A) = 2 × A , where A is a balanced parentheses string.
```

### Examples

```text
"()"       → 1

"(())"     → 2

"()()"     → 1 + 1 = 2

"(()())"   → 2 × (1 + 1) = 4
```

---

# Core Concept ⭐

### Stack + Nested Parentheses

We use a **stack** to store the score of every currently open `(`.

Initially:

```cpp
st.push(0);
```

The `0` at the bottom represents the score of the **outermost level**.

### Main Rules

When we see:

```text
(
```

Start a new level:

```cpp
st.push(0);
```

When we see:

```text
)
```

Take the score inside the current parentheses:

```cpp
int inside = st.top();
st.pop();
```

Then:

### Case 1: `inside == 0`

This means we found:

```text
()
```

So:

```text
score = 1
```

### Case 2: `inside != 0`

This means we have:

```text
(A)
```

So:

```text
score = 2 × inside
```

Finally, add this score to the parent level:

```cpp
st.top() += score;
```

---

# Full Code

```cpp
class Solution {
public:
    int scoreOfParentheses(string s) {
        stack<int> st;
        st.push(0);

        for(char ch : s) {

            if(ch == '(') {
                st.push(0);
            }
            else {
                int inside = st.top();
                st.pop();

                int score;

                if(inside == 0)
                    score = 1;
                else
                    score = 2 * inside;

                st.top() += score;
            }
        }

        return st.top();
    }
};
```

---

# Code Explanation

## 1. Create Stack

```cpp
stack<int> st;
st.push(0);
```

Initially:

```text
st = [0]
```

This `0` stores the score of the outermost level.


## 2. Traverse String

```cpp
for(char ch : s)
```

We process every parenthesis one by one.


## 3. When `(` comes

```cpp
if(ch == '(') {
    st.push(0);
}
```

New parentheses group start hua, so uska initial score `0`.

Example:

```text
s = "(())"

Initial:
[0]

'(':
[0, 0]

'(':
[0, 0, 0]
```

## 4. When `)` comes

```cpp
int inside = st.top();
st.pop();
```

Current parentheses ke andar ka score nikalte hain.

For example:

```text
(())
```

Inner `()` ka score:

```text
1
```

So outer `)` ke time:

```text
inside = 1
```

## 5. Direct `()` Case

```cpp
if(inside == 0)
    score = 1;
```

Agar inside score `0` hai, iska matlab:

```text
()
```

So:

```text
score = 1
```

## 6. Nested `(A)` Case

```cpp
else
    score = 2 * inside;
```

Agar inside mein already score hai:

```text
(A)
```

then:

```text
score = 2 × A
```

Example:

```text
(()) 

inner () = 1

outer:
2 × 1 = 2
```

## 7. Parent Level mein Add

```cpp
st.top() += score;
```

Current group ka score complete ho gaya, so usko parent group ke score mein add kar dete hain.

---

#  Dry Run

Take:

```text
s = "(()())"
```

Indexes:

```text
Index:   0 1 2 3 4 5
String:  ( ( ) ( ) )
```

Initial:

```text
st = [0]
```


### `i = 0`

```text
ch = '('
```

Push `0`:

```text
st = [0, 0]
```


### `i = 1`

```text
ch = '('
```

Push `0`:

```text
st = [0, 0, 0]
```

### `i = 2`

```text
ch = ')'
```

Take top:

```text
inside = 0
```

Pop:

```text
st = [0, 0]
```

`inside == 0`, so:

```text
score = 1
```

Add to parent:

```text
st.top() += 1
```

Now:

```text
st = [0, 1]
```

So first `()` has score:

```text
1
```

### `i = 3`

```text
ch = '('
```

Push `0`:

```text
st = [0, 1, 0]
```


### `i = 4`

```text
ch = ')'
```

Take top:

```text
inside = 0
```

Pop:

```text
st = [0, 1]
```

Since:

```text
inside == 0
```

Therefore:

```text
score = 1
```

Add to parent:

```text
st = [0, 2]
```

Now inside outer parentheses:

```text
1 + 1 = 2
```

### `i = 5`

```text
ch = ')'
```

Take top:

```text
inside = 2
```

Pop:

```text
st = [0]
```

Now `inside != 0`, so this is:

```text
(A)
```

Therefore:

```text
score = 2 * inside
      = 2 * 2
      = 4
```

Add to parent:

```text
st.top() += 4
```

```text
st = [4]
```


## Final Answer

```cpp
return st.top();
```

```text
Answer = 4
```

### Complete flow:

```text
(()())

( → [0,0]
( → [0,0,0]

) → inside = 0
   → score = 1
   → [0,1]

( → [0,1,0]

) → inside = 0
   → score = 1
   → [0,2]

) → inside = 2
   → score = 2 × 2 = 4
   → [4]
```

Therefore:

```text
(()())
  ↓
2 × (1 + 1)
  ↓
4
```

---

# Why `st.top() += score`?

Suppose:

```text
(()())
```

Inside outer parentheses:

```text
() + ()
```

First `()` gives:

```text
1
```

Second `()` gives:

```text
1
```

So parent ke andar total:

```text
1 + 1 = 2
```

That's exactly what this does:

```cpp
st.top() += score;
```

It allows multiple independent groups to **add their scores at the same level**.

---

# ⏱️ Time Complexity

We traverse the string once.

```text
Time: O(n)
```

### Space Complexity

In the worst case, parentheses are completely nested:

```text
((((((()))))))
```

So stack can contain `n` elements.

```text
Space: O(n)
```
