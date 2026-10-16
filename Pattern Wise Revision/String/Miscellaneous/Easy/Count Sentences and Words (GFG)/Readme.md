# 📝 GFG — Count Sentences and Words

##### [Counting Number of Sentences and Words](https://www.geeksforgeeks.org/problems/counting-number-of-sentences-and-words-in-text3226/1)

**Pattern:** String Traversal + Character Checking + State Tracking

# 🟢 Problem Statement

Given a string `text`, count:

1. The number of sentences.
2. The number of words.

Return the answer in a vector:

```cpp
{sentenceCount, wordCount}
```

**Important:** As seen in the failing test case, punctuation alone does not count as a sentence.

### Example 1

```text
Input: text = "Hello World."

Output: [1, 2]
```

Explanation:

* `"Hello"` → 1 word
* `"World"` → 1 word
* `"."` → Ends the sentence

Total: 1 sentence, 2 words.

### Example 2

```text
Input: text = "Hello! World?"

Output: [2, 2]
```

Explanation:

* `"Hello!"` → First sentence
* `"World?"` → Second sentence

Total: 2 sentences, 2 words.

### Example 3

```text
Input: text = "!!!"

Output: [0, 0]
```

Explanation: There are no words, so there are no sentences.

---

# 🧠 Approach: Single Pass + State Tracking

Hum string ko ek hi baar traverse karenge.

We maintain four variables:

| Variable        | Purpose                                                        |
| --------------- | -------------------------------------------------------------- |
| `wordCount`     | Total number of words                                          |
| `sentenceCount` | Total number of sentences                                      |
| `inWord`        | Whether we are currently inside a word                         |
| `hasWord`       | Whether the current sentence contains a word                   |
| `inPunctuation` | Whether the previous character was sentence-ending punctuation |

Sentence-ending punctuation includes `.`, `?`, and `!`.

### How do we count words?

A word consists of consecutive alphabetic characters.

For example:

```text
Hello World!
```

When we encounter letters, we set:

```cpp
inWord = true;
```

When a non-letter appears after a word, that word ends:

```cpp
if (inWord) {
    wordCount++;
    inWord = false;
}
```

**Key idea:** Count a word when it ends, rather than counting every letter.

### How do we count sentences?

When we encounter `.`, `?`, or `!`, we check whether the current sentence contains a word.

```cpp
if (!inPunctuation && hasWord) {
    sentenceCount++;
    hasWord = false;
}
```

* `hasWord` prevents punctuation-only text from being counted as a sentence.
* `inPunctuation` prevents consecutive punctuation marks from counting as multiple sentences.

For example:

```text
Hello!!!
```

This counts as one sentence, not three.

---

# 💻 Complete C++ Code

```cpp
class Solution {
public:
    vector<int> sentenceWord(string& text) {
        int n = text.size();

        int wordCount = 0;
        int sentenceCount = 0;

        bool inWord = false;
        bool inPunctuation = false;
        bool hasWord = false;

        for (int i = 0; i < n; i++) {
            char c = text[i];

            // Word counting
            if ((c >= 'a' && c <= 'z') ||
                (c >= 'A' && c <= 'Z')) {

                inWord = true;
                hasWord = true;
            }
            else {
                if (inWord) {
                    wordCount++;
                    inWord = false;
                }
            }

            // Sentence counting
            if (c == '.' || c == '?' || c == '!') {
                if (!inPunctuation && hasWord) {
                    sentenceCount++;
                    hasWord = false;
                }

                inPunctuation = true;
            }
            else {
                inPunctuation = false;
            }
        }

        // Count the last word if text ends with a letter
        if (inWord) {
            wordCount++;
        }

        // Count the final sentence if it has no ending punctuation
        if (hasWord) {
            sentenceCount++;
        }

        return {sentenceCount, wordCount};
    }
};
```

---

## ✍️ Dry Run

Consider:

```text
text = "Hello! World?"
```

Initially:

```text
wordCount = 0
sentenceCount = 0
inWord = false
hasWord = false
inPunctuation = false
```

| Character | Action                      | Word Count | Sentence Count |
| --------- | --------------------------- | ---------: | -------------: |
| `H`       | Start word                  |          0 |              0 |
| `e`       | Continue word               |          0 |              0 |
| `l`       | Continue word               |          0 |              0 |
| `l`       | Continue word               |          0 |              0 |
| `o`       | Continue word               |          0 |              0 |
| `!`       | End word and count sentence |          1 |              1 |
| Space     | No change                   |          1 |              1 |
| `W`       | Start word                  |          1 |              1 |
| `o`       | Continue word               |          1 |              1 |
| `r`       | Continue word               |          1 |              1 |
| `l`       | Continue word               |          1 |              1 |
| `d`       | Continue word               |          1 |              1 |
| `?`       | End word and count sentence |          2 |              2 |

The last word is counted when `?` is encountered, so `inWord` becomes `false`.

**Final output:**

```text
[2, 2]
```

---

## 🔍 Important Edge Cases

| Input             | Expected Output | Reason                            |
| ----------------- | --------------- | --------------------------------- |
| `"!!!"`           | `[0, 0]`        | No words                          |
| `"Hello!"`        | `[1, 1]`        | One word and one sentence         |
| `"Hello World."`  | `[1, 2]`        | Two words, one sentence           |
| `"Hello! World?"` | `[2, 2]`        | Two sentences                     |
| `"Hello World"`   | `[1, 2]`        | Final sentence has no punctuation |
| `""`              | `[0, 0]`        | Empty string                      |

---

# ⚠️ Common Mistakes

**1. Counting punctuation as a sentence unconditionally**

Incorrect:

```cpp
if (c == '.' || c == '?' || c == '!') {
    sentenceCount++;
}
```

This incorrectly counts `"!!!"` as a sentence.

**2. Forgetting the last word**

If the string ends with a letter, the loop will finish while `inWord` is still `true`.

Therefore, we need:

```cpp
if (inWord) {
    wordCount++;
}
```

**3. Forgetting the final sentence**

If the text does not end with punctuation, the last sentence must still be counted when it contains a word.

```cpp
if (hasWord) {
    sentenceCount++;
}
```

---

## 📈 Time and Space Complexity

Let `n` be the length of the string.

* **Time Complexity:** `O(n)` — each character is processed once.
* **Auxiliary Space:** `O(1)` — only a fixed number of variables are used.
