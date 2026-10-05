# 📝 GFG - Encode and Decode Strings



### GFG Link

[Encode and Decode Strings](https://www.geeksforgeeks.org/problems/encode-and-decode-strings/1)



---

# Problem Statement

Given a list of strings, we need to implement two functions:

### 1. Encode

Convert multiple strings into **one single string**.

### 2. Decode

Convert that single encoded string back into the **original list of strings**.

For example:

```text
Input:
["hello", "world", "abc"]

Encode:
"hello@world@abc@"

Decode:
["hello", "world", "abc"]
```

Here `@` is used as a **separator / word-end marker**.

---

# Core Concept ⭐

## String Encoding + Delimiter Based Decoding

We use a special character:

```text
@
```

as a **delimiter**.

It tells us:

> "Current word is finished. Start the next word."

### Example

```text
["cat", "dog", "apple"]
```

After encoding:

```text
cat@dog@apple@
```

Diagram:

```text
cat  @  dog  @  apple  @
 ↑      ↑       ↑
word   word    word
end    end     end
```

---

# 1️⃣ Encode

Code:

```cpp
string encode(vector<string>& strs) {
    string res = "";

    for (int i = 0; i < strs.size(); i++) {

        for (int j = 0; j < strs[i].size(); j++) {
            res += strs[i][j];
        }

        res += '@';
    }

    return res;
}
```

## How it works

Suppose:

```text
strs = ["cat", "dog"]
```

### First word

```text
strs[0] = "cat"
```

Characters are added one by one:

```text
res = ""

c → res = "c"
a → res = "ca"
t → res = "cat"
```

Then:

```cpp
res += '@';
```

So:

```text
res = "cat@"
```

### Second word

```text
dog
```

Characters:

```text
d → "cat@d"
o → "cat@do"
g → "cat@dog"
```

Then `@`:

```text
cat@dog@
```

Final encoded string:

```text
"cat@dog@"
```

---

# 2️⃣ Decode

Code:

```cpp
vector<string> decode(string& s) {

    vector<string> res;
    string word = "";

    for (int i = 0; i < s.size(); i++) {

        if (s[i] == '@') {
            res.push_back(word);
            word = "";
        }
        else {
            word += s[i];
        }
    }

    return res;
}
```

### Main idea

We scan the encoded string character by character.

```text
Normal character → add to current word

@ → word completed
    push into vector
    reset word
```

---

# 🔍 Decode Example

Encoded string:

```text
cat@dog@apple@
```

Start:

```text
word = ""
res = []
```

### Character `c`

```text
c != @
```

So:

```text
word += 'c'
```

```text
word = "c"
```

### Character `a`

```text
word = "ca"
```

### Character `t`

```text
word = "cat"
```

### Character `@`

Now word is complete:

```cpp
res.push_back(word);
```

So:

```text
res = ["cat"]
```

Then:

```cpp
word = "";
```


## Continue

```text
d → word = "d"
o → word = "do"
g → word = "dog"
```

Then:

```text
@ → push "dog"
```

```text
res = ["cat", "dog"]
```

Finally:

```text
apple@
```

gives:

```text
res = ["cat", "dog", "apple"]
```

---

# 🧠 Full Dry Run

Input:

```text
["hello", "world", "DSA"]
```

## Encode

```text
Word 1:
hello
↓
hello@

Word 2:
world
↓
hello@world@

Word 3:
DSA
↓
hello@world@DSA@
```

Encoded string:

```text
hello@world@DSA@
```

## Decode

| Character | Action       | `word`    | `res`                     |
| --------- | ------------ | --------- | ------------------------- |
| h         | add          | `"h"`     | `[]`                      |
| e         | add          | `"he"`    | `[]`                      |
| l         | add          | `"hel"`   | `[]`                      |
| l         | add          | `"hell"`  | `[]`                      |
| o         | add          | `"hello"` | `[]`                      |
| @         | push + reset | `""`      | `["hello"]`               |
| w         | add          | `"w"`     | `["hello"]`               |
| o         | add          | `"wo"`    | `["hello"]`               |
| r         | add          | `"wor"`   | `["hello"]`               |
| l         | add          | `"worl"`  | `["hello"]`               |
| d         | add          | `"world"` | `["hello"]`               |
| @         | push + reset | `""`      | `["hello","world"]`       |
| D         | add          | `"D"`     | `["hello","world"]`       |
| S         | add          | `"DS"`    | `["hello","world"]`       |
| A         | add          | `"DSA"`   | `["hello","world"]`       |
| @         | push + reset | `""`      | `["hello","world","DSA"]` |

Final:

```text
["hello", "world", "DSA"]
```

---

# 🔥 Why `word = ""` after `@`?

This is very important:

```cpp
res.push_back(word);
word = "";
```

Suppose:

```text
cat@dog@
```

After `cat@`:

```text
res = ["cat"]
word = ""
```

Now `dog` ke characters **new word** mein add hone chahiye.

If we don't reset:

```text
word = "cat"
```

then:

```text
d → "catd"
o → "catdo"
g → "catdog"
```

which is wrong.

So:

```cpp
word = "";
```

means:

> **Next word ke liye fresh string start karo.**

---

# ⚠️ Important Limitation

This approach assumes `@` **original strings ke andar nahi aata**.

Example:

```text
["cat@dog", "hello"]
```

Encoding:

```text
cat@dog@hello@
```

Decode karne par:

```text
["cat", "dog", "hello"]
```

Original:

```text
["cat@dog", "hello"]
```

nahi milega.

So delimiter approach tabhi safe hai jab `@` input strings ka valid character na ho.

---

# ⏱️ Time Complexity

Let **N = total number of characters** in all strings.

### Encode

```text
O(N)
```

Har character ko ek baar process karte hain.

### Decode

```text
O(N)
```

Encoded string ke har character ko ek baar scan karte hain.

### Overall

```text
Time = O(N)
Space = O(N)
```

Space mein encoded string + decoded result ko consider kar sakte hain.

---

# 🎯 Pattern Recognition

Whenever you see:

```text
Multiple strings
        ↓
Single string
        ↓
Again multiple strings
```

Think:

### **Encoding / Decoding + Delimiter**

Common idea:

```text
"word1#word2#word3"
```

where `#` is a separator.

