

# 📝 Leetcode 1668 - Maximum Repeating Substring

### Leetcode Link

[https://leetcode.com/problems/maximum-repeating-substring/](https://leetcode.com/problems/maximum-repeating-substring/)

### GFG Link

Exact same problem ka GFG version commonly available nahi hai.

---

# Problem Statement

Humein do strings di gayi hain:

```text
sequence = "ababc"
word     = "ab"
```

Humein maximum `k` find karna hai jiske liye:

```text
word repeated k times
```

`sequence` ke andar **substring** ke form mein present ho.

### Example

```text
sequence = "ababc"
word     = "ab"
```

Try karo:

```text
"ab"       → ✅ present
"abab"     → ✅ present
"ababab"   → ❌ not present
```

Therefore:

```text
answer = 2
```

Because `"ab"` maximum **2 times continuously** repeat ho raha hai.

---

# Core Concept ⭐

Is question ka main idea hai:

> **`word` ko repeatedly concatenate karo aur check karo ki resulting string `sequence` ke andar hai ya nahi.**

Flow:

```text
word
 ↓
"ab"
 ↓ + word
"abab"
 ↓ + word
"ababab"
 ↓
STOP
```

Jab tak repeated string milti rahegi:

```text
count++
```

Jab pehli baar nahi milegi:

```text
break;
```

---

# Approach

Hum 2 variables use karenge:

```cpp
string repeated = "";
int count = 0;
```

### `repeated`

Ye `word` ka repeated version store karega.

Example:

```text
"" 
 ↓
"ab"
 ↓
"abab"
 ↓
"ababab"
```

### `count`

Ye batayega ki `word` kitni baar successfully repeat hua.

```text
"ab"       → count = 1
"abab"     → count = 2
"ababab"   → fail
```

---

# Code

```cpp
class Solution {
public:
    int maxRepeating(string sequence, string word) {

        string repeated = "";
        int count = 0;

        while (true) {

            repeated += word;

            if (sequence.find(repeated) == string::npos)
                break;

            count++;
        }

        return count;
    }
};
```

---

# Code Explanation

## 1. `repeated` initialize karna

```cpp
string repeated = "";
```

Starting mein koi repeated string nahi hai.

```text
repeated = ""
```

---

## 2. `count` initialize karna

```cpp
int count = 0;
```

Abhi tak `word` ek baar bhi successfully nahi mila.

```text
count = 0
```

---

# 3. Infinite Loop

```cpp
while (true)
```

Hum repeatedly `word` ko add karna chahte hain.

Isliye loop ko manually `break` karenge.

```text
while(true)
    ↓
word add karo
    ↓
check karo
    ↓
mila? → count++
nahi mila? → break
```

---

# 4. `word` ko add karna

```cpp
repeated += word;
```

Suppose:

```text
word = "ab"
```

First iteration:

```text
repeated = "" + "ab"
         = "ab"
```

Second iteration:

```text
repeated = "ab" + "ab"
         = "abab"
```

Third:

```text
repeated = "abab" + "ab"
         = "ababab"
```

---

# 5. `find()` ⭐

Sabse important line:

```cpp
sequence.find(repeated)
```

Iska simple meaning:

> **Kya `repeated` string, `sequence` ke andar present hai?**

Example:

```text
sequence = "ababc"
repeated = "abab"
```

```cpp
sequence.find(repeated)
```

check karega:

```text
"abab" → "ababc" ke andar hai? ✅
```

---

# 6. `string::npos` kya hai?

Ye beginner ke liye important hai.

```cpp
string::npos
```

ka simple meaning:

> **String nahi mili / Not Found**

So:

```cpp
sequence.find(repeated) == string::npos
```

ka matlab:

> **`repeated` sequence ke andar nahi mila.**

### Example

```text
sequence = "ababc"
repeated = "abab"
```

```cpp
sequence.find(repeated)
```

→ found ✅

Therefore:

```cpp
sequence.find(repeated) == string::npos
```

→ `false`

---

Agar:

```text
repeated = "ababab"
```

to:

```cpp
sequence.find(repeated)
```

→ not found ❌

Therefore:

```cpp
sequence.find(repeated) == string::npos
```

→ `true`

So:

```cpp
break;
```

---

## 7. Count Increase

Agar repeated string mil gayi:

```cpp
count++;
```

Example:

```text
"ab" → found
```

then:

```text
count = 1
```

Next:

```text
"abab" → found
```

then:

```text
count = 2
```

---

# 🔥 Complete Dry Run

Let's take:

```text
sequence = "ababc"
word     = "ab"
```

Initial:

```text
repeated = ""
count = 0
```

---

### Iteration 1

```cpp
repeated += word;
```

```text
repeated = "" + "ab"
         = "ab"
```

Now check:

```cpp
sequence.find("ab")
```

```text
sequence = a b a b c
           ↑ ↑
           a b
```

Found ✅

So:

```cpp
count++;
```

```text
count = 1
```

Current state:

```text
repeated = "ab"
count = 1
```

---

### Iteration 2

Again:

```cpp
repeated += word;
```

```text
repeated = "ab" + "ab"
         = "abab"
```

Check:

```cpp
sequence.find("abab")
```

```text
sequence = a b a b c
           └─────┘
            abab
```

Found ✅

So:

```text
count = 2
```

Current state:

```text
repeated = "abab"
count = 2
```

---

### Iteration 3

Again:

```cpp
repeated += word;
```

```text
repeated = "abab" + "ab"
         = "ababab"
```

Check:

```cpp
sequence.find("ababab")
```

Sequence:

```text
ababc
```

But:

```text
ababab
```

length = 6

while:

```text
ababc
```

length = 5

So impossible to exist.

```text
"ababab" → ❌
```

Therefore:

```cpp
sequence.find(repeated) == string::npos
```

becomes `true`.

So:

```cpp
break;
```

Loop ends.

---

### Final

```cpp
return count;
```

```text
count = 2
```

### Answer:

```text
2
```

---

# Dry Run Table

| Iteration | `repeated` | Found in sequence? | `count` |
| --------- | ---------- | ------------------ | ------: |
| Start     | `""`       | —                  |       0 |
| 1         | `"ab"`     | ✅                  |       1 |
| 2         | `"abab"`   | ✅                  |       2 |
| 3         | `"ababab"` | ❌                  |       2 |

Final:

```text
Answer = 2
```

---

# Another Example

```text
sequence = "aaabaaa"
word = "aa"
```

### Step 1

```text
repeated = "aa"
```

Found:

```text
aaa...
└─┘
```

✅

```text
count = 1
```

### Step 2

```text
repeated = "aaaa"
```

Is `"aaaa"` present?

```text
aaabaaa
```

❌ No.

So stop.

```text
answer = 1
```

---

# Why Are We Adding `word` Every Time?

This is the most important logic.

Suppose:

```text
word = "ab"
```

We need to check:

```text
k = 1 → "ab"
k = 2 → "abab"
k = 3 → "ababab"
k = 4 → "abababab"
...
```

Instead of manually creating these strings, we do:

```cpp
repeated += word;
```

Every iteration automatically creates the next possibility.

---

# Why `break`?

Suppose:

```text
"ab"       → found
"abab"     → found
"ababab"   → NOT found
```

Agar `"ababab"` nahi mila, then `"abababab"` bhi nahi mil sakta.

Because agar a longer repeated string sequence mein exist karegi, to uska shorter prefix bhi exist karega.

Therefore first failure par:

```cpp
break;
```

karna safe hai.

---

# Important C++ Concept ⭐

### `find()` returns what?

`find()` substring ki position return karta hai.

Example:

```cpp
string s = "hello";

s.find("ell");
```

`"ell"` index `1` se start ho raha hai:

```text
h e l l o
0 1 2 3 4
  ↑
```

So:

```text
find("ell") → 1
```

Agar string nahi mili:

```cpp
s.find("xyz")
```

then:

```text
string::npos
```

return hota hai.

### Easy way to remember:

```text
find() → position if found
find() → npos if NOT found
```


---

# Complexity


### ⏱️ Time Complexity: `O(n²)`

* `repeated` keeps increasing: `"word"`, `"wordword"`, `"wordwordword"`...
* Each time, `sequence.find(repeated)` searches inside `sequence`.
* In the worst case, we may perform around `O(n)` such checks, and each search can take up to `O(n)`.

So overall:

**`O(n × n) = O(n²)`**

### 💾 Space Complexity: `O(n)`

* `repeated` keeps growing.
* It can grow up to the size of `sequence`.

So extra space:

**`O(n)`**


