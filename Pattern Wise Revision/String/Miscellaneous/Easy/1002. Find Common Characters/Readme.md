
# 📝 LeetCode 1002 - Find Common Characters

### Leetcode Link

[https://leetcode.com/problems/find-common-characters/](https://leetcode.com/problems/find-common-characters/)

### GFG Link

Exact same GFG problem nahi hai.

---

# Problem Statement

Humein strings ka ek array `words` diya gaya hai.

Humein wo **characters find karne hain jo har string mein present hain**.

Agar koi character multiple times har string mein present hai, to answer mein bhi multiple times add hoga.

### Example

```text
words = ["bella", "label", "roller"]
```

Common characters:

```text
bella  → e, l, l
label  → e, l, l
roller → e, l, l
```

So answer:

```text
["e", "l", "l"]
```

---

# Core Concept ⭐

Is question ka main concept hai:

> **Frequency Count + Minimum Frequency**

Har character `a` se `z` tak ki frequency count karenge.

For every character:

```text
common frequency = sabhi words mein minimum frequency
```

Example:

### Character `l`

```text
bella  → 2
label  → 2
roller → 2

minimum = 2
```

So answer mein:

```text
l
l
```

### Character `a`

```text
bella  → 1
label  → 1
roller → 0

minimum = 0
```

So `a` answer mein nahi aayega.

---

# Important Idea ⭐⭐

Hum `common` naam ka array rakhenge:

```cpp
vector<int> common(26, 0);
```

Ye represent karega:

```text
common[0] → a
common[1] → b
common[2] → c
...
common[25] → z
```

---

# Step 1: First Word ki Frequency

First word:

```text
"bella"
```

Frequency:

```text
a = 1
b = 1
e = 1
l = 2
```

Ye frequency `common` mein store kar denge.

```text
common:

a → 1
b → 1
e → 1
l → 2
```

---

# Step 2: Next Word ki Frequency

Next word:

```text
"label"
```

Uski frequency:

```text
a = 1
b = 1
e = 1
l = 2
```

Ab dono ki minimum frequency:

```text
a → min(1,1) = 1
b → min(1,1) = 1
e → min(1,1) = 1
l → min(2,2) = 2
```

---

# Step 3: Third Word

```text
"roller"
```

Frequency:

```text
e = 1
l = 2
o = 1
r = 2
```

Ab minimum:

```text
a → min(1,0) = 0
b → min(1,0) = 0
e → min(1,1) = 1
l → min(2,2) = 2
```

Final:

```text
e = 1
l = 2
```

Therefore:

```text
["e", "l", "l"]
```

---

# Code

```cpp
class Solution {
public:
    vector<string> commonChars(vector<string>& words) {

        vector<string> ans;

        // First word ki frequency
        vector<int> common(26, 0);

        for (int i = 0; i < words[0].size(); i++) {
            common[words[0][i] - 'a']++;
        }

        // Baaki words
        for (int i = 1; i < words.size(); i++) {

            vector<int> freq(26, 0);

            // Current word ki frequency
            for (int j = 0; j < words[i].size(); j++) {
                freq[words[i][j] - 'a']++;
            }

            // Minimum frequency
            for (int j = 0; j < 26; j++) {
                common[j] = min(common[j], freq[j]);
            }
        }

        // Answer banao
        for (int i = 0; i < 26; i++) {

            for (int j = 0; j < common[i]; j++) {
                ans.push_back(string(1, 'a' + i));
            }
        }

        return ans;
    }
};
```

---

# Code Explanation

## 1. `common` array

```cpp
vector<int> common(26, 0);
```

26 characters ke liye frequency store karega.

```text
index:
0 → a
1 → b
2 → c
...
25 → z
```

---

## 2. `words[0]` ki frequency

```cpp
for (int i = 0; i < words[0].size(); i++) {
    common[words[0][i] - 'a']++;
}
```

Suppose:

```text
words[0] = "bella"
```

For `'b'`:

```cpp
'b' - 'a' = 1
```

So:

```cpp
common[1]++;
```

For `'l'`:

```cpp
'l' - 'a' = 11
```

So:

```cpp
common[11]++;
```

`l` do baar hai, therefore:

```text
common[11] = 2
```

---

# 3. Remaining Words

```cpp
for (int i = 1; i < words.size(); i++)
```

First word already process ho chuka hai.

So `i = 1` se start karte hain.

```text
i = 1 → label
i = 2 → roller
```

---

# 4. `freq` Array

```cpp
vector<int> freq(26, 0);
```

Current word ki frequency store karega.

Example:

```text
current word = "roller"
```

Then:

```text
e → 1
l → 2
o → 1
r → 2
```

---

# 5. Minimum Frequency ⭐

```cpp
for (int j = 0; j < 26; j++) {
    common[j] = min(common[j], freq[j]);
}
```

Ye **sabse important line** hai.

Example:

```text
          common    freq
l            2       2

min(2,2) = 2
```

Another example:

```text
          common    freq
a            1       0

min(1,0) = 0
```

Matlab `a` sabhi strings mein common nahi hai.

---

# 6. Answer Banana

```cpp
for (int i = 0; i < 26; i++) {

    for (int j = 0; j < common[i]; j++) {
        ans.push_back(string(1, 'a' + i));
    }
}
```

Agar:

```text
common[l] = 2
```

to loop 2 times chalega:

```text
l
l
```

So answer mein `l` do baar aayega.

### `string(1, 'a' + i)` kya karta hai?

Agar:

```text
i = 0
```

then:

```cpp
'a' + 0 = 'a'
```

So:

```cpp
string(1, 'a')
```

means `"a"`.

Agar:

```text
i = 11
```

then:

```cpp
'a' + 11 = 'l'
```

So:

```cpp
string(1, 'l')
```

means `"l"`.

---

# 🔥 Complete Flow

```text
words
  ↓
First word ki frequency
  ↓
common[]
  ↓
Next word ki frequency
  ↓
freq[]
  ↓
common[j] = min(common[j], freq[j])
  ↓
Next word
  ↓
Again minimum
  ↓
Final common[]
  ↓
Answer
```

---

# Dry Run

Hum example lenge:

```cpp
words = ["bella", "label", "roller"]
```

Expected answer:

```text
["e", "l", "l"]
```

---

## 1. Starting

```cpp
vector<string> ans;
vector<int> common(26, 0);
```

`common` mein 26 characters (`a` to `z`) ki frequency store hogi.

Initially:

```text
a b c d e f g h i j k l m n o p q r s t u v w x y z
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
```

---

## 2. First Word `"bella"`

Code:

```cpp
for (int i = 0; i < words[0].size(); i++) {
    common[words[0][i] - 'a']++;
}
```

`words[0]` = `"bella"`

Characters:

```text
index:    0 1 2 3 4
          b e l l a
```

### i = 0

```cpp
words[0][0] = 'b'
```

```cpp
'b' - 'a' = 1
```

So:

```cpp
common[1]++;
```

Now `b = 1`.


### i = 1

```text
'e'
```

`e` ki frequency:

```text
e = 1
```


### i = 2

```text
'l'
```

```text
l = 1
```


### i = 3

Again:

```text
'l'
```

So:

```text
l = 2
```


### i = 4

```text
'a'
```

So:

```text
a = 1
```

### Ab `common`:

```text
a = 1
b = 1
e = 1
l = 2
baaki = 0
```

Important:

```text
common = frequency of FIRST word
```

---

## 3. Ab remaining words check karenge

Code:

```cpp
for (int i = 1; i < words.size(); i++)
```

Why `i = 1`?

Because first word already `common` mein store kar chuke hain.

So ab:

```text
i = 1 → "label"
i = 2 → "roller"
```

---

## 4. `"label"` ka frequency

```cpp
vector<int> freq(26, 0);
```

Initially:

```text
freq = all 0
```

Then:

```cpp
for (int j = 0; j < words[i].size(); j++) {
    freq[words[i][j] - 'a']++;
}
```

`words[1] = "label"`

```text
index:    0 1 2 3 4
          l a b e l
```

Frequency:

```text
a = 1
b = 1
e = 1
l = 2
```

So:

```text
common:
a = 1
b = 1
e = 1
l = 2

freq:
a = 1
b = 1
e = 1
l = 2
```

---

## 5. Ab ye important loop ⭐

```cpp
for (int j = 0; j < 26; j++) {
    common[j] = min(common[j], freq[j]);
}
```

Hum `a` se `z` tak compare karenge.

### `a`

```text
common[a] = 1
freq[a]   = 1

min(1,1) = 1
```

So:

```text
common[a] = 1
```

### `b`

```text
min(1,1) = 1
```


### `c`

```text
common[c] = 0
freq[c]   = 0

min(0,0) = 0
```

### `e`

```text
min(1,1) = 1
```

### `l`

```text
common[l] = 2
freq[l]   = 2

min(2,2) = 2
```

So abhi bhi:

```text
a = 1
b = 1
e = 1
l = 2
```

---

## 6. Ab `"roller"`

Next:

```cpp
i = 2
```

Current word:

```text
"roller"
```

Frequency:

```text
r = 2
o = 1
l = 2
e = 1
```

So `freq`:

```text
a = 0
b = 0
e = 1
l = 2
o = 1
r = 2
```

---

## 7. Again minimum frequency

```cpp
common[j] = min(common[j], freq[j]);
```

Let's only see important characters.

### `a`

```text
common[a] = 1
freq[a]   = 0

min(1,0) = 0
```

So:

```text
a = 0
```

`a` answer mein nahi aayega because `"roller"` mein `a` hai hi nahi.


### `b`

```text
common[b] = 1
freq[b]   = 0

min(1,0) = 0
```

So:

```text
b = 0
```


### `e`

```text
common[e] = 1
freq[e]   = 1

min(1,1) = 1
```

So:

```text
e = 1
```


### `l` ⭐

```text
common[l] = 2
freq[l]   = 2

min(2,2) = 2
```

So:

```text
l = 2
```

### `o`

```text
common[o] = 0
freq[o]   = 1

min(0,1) = 0
```

`o` common nahi hai because first word `"bella"` mein `o` nahi tha.


### `r`

```text
common[r] = 0
freq[r]   = 2

min(0,2) = 0
```

Again common nahi hai.

---

## 8. Final `common`

Ab final frequency:

```text
a = 0
b = 0
c = 0
d = 0
e = 1
f = 0
g = 0
h = 0
i = 0
j = 0
k = 0
l = 2
m = 0
...
z = 0
```

Matlab:

```text
e → 1 time
l → 2 times
```

---

## 9. Final Answer banana

Code:

```cpp
for (int i = 0; i < 26; i++) {

    for (int j = 0; j < common[i]; j++) {
        ans.push_back(string(1, 'a' + i));
    }
}
```

### `i` reaches `e`

```text
common[e] = 1
```

So inner loop:

```text
j = 0
0 < 1 → yes
```

Add:

```text
"e"
```

Answer:

```text
["e"]
```


### `i` reaches `l`

```text
common[l] = 2
```

Inner loop:

```text
j = 0 → add "l"
j = 1 → add "l"
j = 2 → stop
```

Answer:

```text
["e", "l", "l"]
```

---

# Complexity

Let total characters across all words = `N`.

### Time

```text
O(N + 26 × number_of_words)
```

Since alphabet fixed hai (`26`), practically:

```text
O(N)
```

### Space

```text
O(26)
```

excluding output.
