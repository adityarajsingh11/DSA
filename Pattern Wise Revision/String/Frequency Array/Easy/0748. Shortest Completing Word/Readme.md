
# 📝 LeetCode 748 - Shortest Completing Word

### Leetcode Link

[https://leetcode.com/problems/shortest-completing-word/](https://leetcode.com/problems/shortest-completing-word/)

---

# Problem Statement

Humein:

* ek `licensePlate` string di gayi hai
* kuch `words` diye gaye hain

Humein **shortest word** find karna hai jo `licensePlate` ke **saare letters ko required frequency ke saath contain karta ho**.

### Important ⭐

`licensePlate` mein:

* letters important hain
* numbers ignore karne hain
* spaces ignore karne hain
* uppercase/lowercase same maana jayega

Example:

```text
licensePlate = "1s3 PSt"

letters = s, p, s, t
```

Required frequency:

```text
s → 2
p → 1
t → 1
```

---

# Example

```text
licensePlate = "1s3 PSt"
words = ["step", "steps", "stripe", "stepple"]
```

Check:

```text
step
→ s = 1
→ p = 1
→ t = 1
→ e = 1

But required s = 2
❌ Not complete
```

```text
steps
→ s = 2
→ p = 1
→ t = 1
→ e = 1

✅ Complete
```

```text
stripe
→ s = 1
→ p = 1
→ t = 1
❌ s required 2
```

So answer:

```text
"steps"
```

---

# Core Concept ⭐

Is question ka main concept hai:

> **Frequency Array + Minimum/Requirement Checking + Shortest Word**

Hum `licensePlate` ke letters ki frequency store karenge:

```cpp
int required[26] = {0};
```

For example:

```text
licensePlate = "1s3 PSt"
```

After ignoring numbers/spaces and converting uppercase:

```text
s → 2
p → 1
t → 1
```

So:

```text
required:

a  b  c  d  e  f  g  h  i  j  k  l  m
0  0  0  0  0  0  0  0  0  0  0  0  0

n  o  p  q  r  s  t  u  v  w  x  y  z
0  0  1  0  0  2  1  0  0  0  0  0  0
```

Then har word ki frequency count karenge.

---

# Code

```cpp
class Solution {
public:
    string shortestCompletingWord(string licensePlate, vector<string>& words) {

        int required[26] = {0};

        // License plate ki frequency
        for(int i = 0; i < licensePlate.size(); i++) {

            char ch = licensePlate[i];

            if(isalpha(ch)) {
                ch = tolower(ch);
                required[ch - 'a']++;
            }
        }

        string ans = "";

        // Har word ko check karo
        for(int i = 0; i < words.size(); i++) {

            int freq[26] = {0};

            // Current word ki frequency
            for(int j = 0; j < words[i].size(); j++) {
                freq[words[i][j] - 'a']++;
            }

            bool complete = true;

            // Required frequency check
            for(int j = 0; j < 26; j++) {

                if(freq[j] < required[j]) {
                    complete = false;
                    break;
                }
            }

            // Shortest word update
            if(complete) {

                if(ans == "" || words[i].size() < ans.size()) {
                    ans = words[i];
                }
            }
        }

        return ans;
    }
};
```

---

# Code Explanation

## 1. Required frequency array

```cpp
int required[26] = {0};
```

Ye license plate ke letters ki frequency store karega.

```text
required[0]  → a
required[1]  → b
required[2]  → c
...
required[25] → z
```

---

## 2. License Plate Traverse

```cpp
for(int i = 0; i < licensePlate.size(); i++)
```

License plate ka har character check karenge.

```text
"1s3 PSt"
 ↑
```

---

## 3. `isalpha()`

```cpp
if(isalpha(ch))
```

Ye check karta hai:

> Kya character alphabet hai?

Example:

```text
's' → true
'P' → true
'3' → false
' ' → false
```

Numbers aur spaces ignore ho jayenge.

---

## 4. `tolower()`

```cpp
ch = tolower(ch);
```

Uppercase ko lowercase mein convert karta hai.

```text
P → p
S → s
T → t
```

So:

```text
"1s3 PSt"
```

becomes effectively:

```text
s p s t
```

---

## 5. Frequency Store

```cpp
required[ch - 'a']++;
```

For example:

```text
ch = 's'
```

Then:

```text
's' - 'a' = 18
```

So:

```cpp
required[18]++;
```

---

# 🔥 Detailed Dry Run

Let's take:

```text
licensePlate = "1s3 PSt"

words = ["step", "steps", "stripe", "stepple"]
```

---

## Part 1 — License Plate Frequency

Characters:

```text
Index:

0  → '1'
1  → 's'
2  → '3'
3  → ' '
4  → 'P'
5  → 'S'
6  → 't'
```

### i = 0

```text
ch = '1'
```

```cpp
isalpha('1')
```

returns `false`.

So ignore.

### i = 1

```text
ch = 's'
```

Alphabet hai.

```text
tolower('s') = 's'
```

Then:

```text
's' - 'a' = 18
```

So:

```text
required[18] = 1
```

Meaning:

```text
s → 1
```


### i = 2

```text
ch = '3'
```

Number hai.

Ignore.


### i = 3

```text
ch = ' '
```

Space hai.

Ignore.


### i = 4

```text
ch = 'P'
```

Alphabet hai.

Convert:

```text
P → p
```

Then:

```text
'p' - 'a' = 15
```

So:

```text
required[15] = 1
```

Meaning:

```text
p → 1
```


### i = 5

```text
ch = 'S'
```

Convert:

```text
S → s
```

Now:

```text
required[s]++
```

Already `s = 1`, so:

```text
s = 2
```


### i = 6

```text
ch = 't'
```

So:

```text
t = 1
```


## Final Required Frequency

```text
a → 0
b → 0
...
p → 1
...
s → 2
t → 1
...
z → 0
```

In simple form:

```text
p = 1
s = 2
t = 1
```

This is what every completing word must have.

---

# Part 2 — Words Check

Now:

```cpp
for(int i = 0; i < words.size(); i++)
```

We check:

```text
i = 0 → "step"
i = 1 → "steps"
i = 2 → "stripe"
i = 3 → "stepple"
```

---

## Word 1: `"step"`

```text
s t e p
```

Frequency:

```text
s = 1
t = 1
e = 1
p = 1
```

Required:

```text
s = 2
t = 1
p = 1
```

Now check:

```cpp
if(freq[j] < required[j])
```

For `s`:

```text
freq[s] = 1
required[s] = 2

1 < 2 → TRUE
```

Therefore:

```cpp
complete = false;
break;
```

So `"step"` ❌ reject.

---

## Word 2: `"steps"`

Characters:

```text
s t e p s
```

Frequency:

```text
s = 2
t = 1
e = 1
p = 1
```

Required:

```text
s = 2
t = 1
p = 1
```

Check:

```text
s:
2 >= 2 ✅

p:
1 >= 1 ✅

t:
1 >= 1 ✅
```

All required frequencies satisfy ho gayi.

So:

```cpp
complete = true;
```

Now:

```cpp
if(ans == "" || words[i].size() < ans.size())
```

Currently:

```text
ans = ""
```

So:

```cpp
ans = "steps";
```

---

## Word 3: `"stripe"`

Characters:

```text
s t r i p e
```

Frequency:

```text
s = 1
t = 1
p = 1
```

Required:

```text
s = 2
t = 1
p = 1
```

Again `s` problem:

```text
freq[s] = 1
required[s] = 2

1 < 2 → TRUE
```

So:

```text
"stripe" ❌
```

---

## Word 4: `"stepple"`

Frequency:

```text
s = 1
t = 1
e = 2
p = 2
l = 1
```

Required:

```text
s = 2
t = 1
p = 1
```

Check `s`:

```text
1 < 2
```

So:

```text
"stepple" ❌
```

---

## Final Answer

Only:

```text
"steps"
```

completed the license plate.

Therefore:

```text
answer = "steps"
```

---

# ⭐ Another Important Example

Suppose:

```text
licensePlate = "1s3 456"
```

Only required letter:

```text
s = 1
```

Words:

```text
["looks", "pest", "stew", "show"]
```

Check:

```text
looks → s present ✅
pest  → s present ✅
stew  → s present ✅
show  → s present ✅
```

Now shortest word choose karna hai:

```text
looks → 5
pest  → 4
stew  → 4
show  → 4
```

First shortest `"pest"` milta hai.

Then `"stew"` same length hai:

```cpp
words[i].size() < ans.size()
```

`4 < 4` is false.

So answer remains:

```text
"pest"
```

This also follows the problem's requirement to return the first shortest completing word when lengths tie.

---

# Why `ans == ""`?

```cpp
if(ans == "" || words[i].size() < ans.size())
```

Initially koi answer nahi mila:

```text
ans = ""
```

So first completing word automatically answer ban jayega.

After that, only **shorter** completing word replace karega.

---

# Why `freq[j] < required[j]`? ⭐

This is the most important condition.

Suppose:

```text
required[s] = 2
```

Means license plate needs:

```text
s s
```

A word:

```text
"step"
```

has:

```text
freq[s] = 1
```

So:

```text
1 < 2
```

Therefore it is not completing.

But:

```text
"steps"
```

has:

```text
freq[s] = 2
```

So:

```text
2 < 2 → false
```

It satisfies the requirement.


---

### Complexity

Let `N` = total number of characters in all words.

```text
Time  = O(L + N + 26 × number_of_words)
Space = O(26)
```

Since alphabet fixed hai, practically:

```text
Time  ≈ O(L + N)
Space = O(1)
```
