# 📝 LeetCode 686 - Repeated String Match

**Similar Questions:** LeetCode 28, LeetCode 1408, LeetCode 459

#### Leetcode Link
[686. Repeated String Match — LeetCode](https://leetcode.com/problems/repeated-string-match/)

#### GFG Link

[Minimum Repeat to Make Substring](https://www.geeksforgeeks.org/problems/minimum-times-a-has-to-be-repeated-such-that-b-is-a-substring-of-it--170645/1)




---

# Problem Statement

Given two strings `a` and `b`, return the **minimum number of times `a` must be repeated** so that `b` becomes a substring of the repeated string.

If `b` cannot be a substring, return `-1`.

### Example 1

```text
Input: a = "abcd", b = "cdabcdab"

Output: 3
```

**Explanation:**

Repeat `a` three times:

```text
a = "abcd"

Repeat 1: "abcd"
Repeat 2: "abcdabcd"
Repeat 3: "abcdabcdabcd"
```

Now `b = "cdabcdab"` is present in the repeated string.

Therefore, the answer is `3`.

### Example 2

```text
Input: a = "a", b = "aa"

Output: 2
```

### Example 3

```text
Input: a = "abc", b = "wxyz"

Output: -1
```

`b` cannot be found even after repeating `a`.

---

# Approach: Repeated String + KMP

Tumhare code mein do main concepts use hue hain:

1. **Repeated String:** `a` ko repeat karke required length tak le jaana.
2. **KMP Algorithm:** Check karna ki `b`, repeated string ke andar present hai ya nahi.

### Step 1: Check `a == b`

```cpp
if(a == b)
    return 1;
```

Agar dono strings same hain, toh `a` ko sirf ek baar repeat karna padega.

### Step 2: Repeat `a`

```cpp
int repeat = 1;
string temp = a;

while(temp.size() < b.size()){
    temp += a;
    repeat++;
}
```

`temp` ko tab tak repeat karenge jab tak uski length `b` ki length se kam hai.

**Example:**

```text
a = "abcd"
b = "cdabcdab"

Initially:
temp = "abcd"
repeat = 1

After one more repetition:
temp = "abcdabcd"
repeat = 2
```

Now temp.size() == b.size(), so the condition temp.size() < b.size() becomes false and the loop stops.

### Step 3: KMP se search karo

```cpp
if(kmpmatch(temp, b) == 1)
    return repeat;
```

Agar `b`, `temp` ke andar mil gaya, toh current `repeat` answer hai.

Lekin ek important case hai: **`b` ka match repeat karne ke baad boundary cross kar sakta hai.**

Isliye:

```cpp
if(kmpmatch(temp + a, b) == 1)
    return repeat + 1;
```

Hum ek extra copy of `a` add karke dobara search karte hain.

Agar phir bhi `b` nahi mila, toh answer `-1` hai.

```cpp
return -1;
```

---

# Code

```cpp
class Solution {
public:

    // Build LPS array for the pattern
    void lpsfind(vector<int>& lps, string s) {
        int prefix = 0, suffix = 1;

        while (suffix < s.size()) {
            if (s[prefix] == s[suffix]) {
                lps[suffix] = prefix + 1;
                prefix++;
                suffix++;
            }
            else {
                if (prefix == 0) {
                    lps[suffix] = 0;
                    suffix++;
                }
                else {
                    prefix = lps[prefix - 1];
                }
            }
        }
    }

    // Return 1 if needle is found, otherwise 0
    int kmpmatch(string haystack, string needle) {

        vector<int> lps(needle.size(), 0);
        lpsfind(lps, needle);

        int first = 0, second = 0;

        while (first < haystack.size()) {

            if (haystack[first] == needle[second]) {
                first++;
                second++;
            }

            if (second == needle.size()) {
                return 1;
            }

            if (first < haystack.size() &&
                haystack[first] != needle[second]) {

                if (second == 0) {
                    first++;
                }
                else {
                    second = lps[second - 1];
                }
            }
        }

        return 0;
    }

    int repeatedStringMatch(string a, string b) {

        if (a == b)
            return 1;

        int repeat = 1;
        string temp = a;

        // Repeat a until temp's length is at least b's length
        while (temp.size() < b.size()) {
            temp += a;
            repeat++;
        }

        // Check in the current repeated string
        if (kmpmatch(temp, b) == 1)
            return repeat;

        // Check by adding one extra repetition
        if (kmpmatch(temp + a, b) == 1)
            return repeat + 1;

        return -1;
    }
};
```

---

# Code Explanation

### A. `lpsfind()`

```cpp
void lpsfind(vector<int>& lps, string s)
```

LPS ka full form hai **Longest Proper Prefix which is also a Suffix**.

Ye pattern ke liye LPS array banata hai, jisse KMP mismatch hone par unnecessary comparisons avoid karta hai.

Example:

```text
Pattern = "abab"

LPS = [0, 0, 1, 2]
```

Jab mismatch hota hai aur `prefix > 0` hota hai:

```cpp
prefix = lps[prefix - 1];
```

Pattern pointer ko peeche shift karte hain, lekin text pointer ko unnecessarily peeche nahi le jaate.

### B. `kmpmatch()`

```cpp
int kmpmatch(string haystack, string needle)
```

* `haystack` = jisme search karna hai.
* `needle` = jo string search karni hai.
* `first` = haystack ka pointer.
* `second` = needle ka pointer.

Jab characters match karte hain:

```cpp
first++;
second++;
```

Jab poora pattern match ho jaata hai:

```cpp
if (second == needle.size())
    return 1;
```

Mismatch hone par LPS ki help se `second` ko update karte hain.

**Important:** Is function mein `needle` empty nahi hona chahiye. LeetCode ke constraints mein `a` aur `b` non-empty hain.

### C. `repeatedStringMatch()`

Is function ka kaam hai minimum repetitions find karna.

```cpp
while (temp.size() < b.size())
```

Pehle `temp` ko `b` jitna ya usse bada banate hain.

Phir do cases check karte hain:

| Check                   | Meaning                                     |
| ----------------------- | ------------------------------------------- |
| `kmpmatch(temp, b)`     | Current repeated string mein `b` milta hai? |
| `kmpmatch(temp + a, b)` | Ek extra repetition ke baad `b` milta hai?  |
| Dono fail               | Return `-1`                                 |

---

# Dry Run

Consider:

```text
a = "abcd"
b = "cdabcdab"
```

### Step 1: Build `temp`

Initially:

```text
temp = "abcd"
repeat = 1
```

Length check:

```text
temp.size() = 4
b.size()    = 8
```

Since `4 < 8`, repeat `a`:

```text
temp = "abcdabcd"
repeat = 2
```

Now:

```text
temp.size() = 8
b.size()    = 8
```

Loop stops.

### Step 2: Search in `temp`

```text
temp = "abcdabcd"
b    = "cdabcdab"
```

`b` is not present in `temp`.

Therefore:

```cpp
kmpmatch(temp, b) == 0
```

### Step 3: Search in `temp + a`

Add one more copy:

```text
temp + a = "abcdabcdabcd"
```

Compare:

```text
haystack = "abcdabcdabcd"
needle   = "cdabcdab"
```

The pattern starts at index `2`:

```text
abcdabcdabcd
  cdabcdab
```

So `b` is found.

```cpp
return repeat + 1;
```

Here, `repeat = 2`.

**Final Answer: 2+1 = `3`**

---

# ❓ Why do we check `temp + a`?

Suppose:

```text
a = "abcd"
b = "dab"
```

Initially:

```text
temp = "abcd"
repeat = 1
```

`b = "dab"` is not present in `"abcd"` because the required substring crosses the boundary between two copies.

Add one more repetition:

```text
temp + a = "abcdabcd"
```

Now `"dab"` is present, starting at index `3`.

Therefore, answer is `2`.

**Key point:** The required substring can start at the end of one copy of `a` and finish in the next copy.

That is why checking only `temp` is insufficient.

---

## 7. 🔗 Similar LeetCode Questions


### 1. [LeetCode 28 — Find the Index of the First Occurrence in a String](https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/)

**Similarity: Very high — KMP**

* Ek string ke andar doosri string search karni hoti hai.
* LPS array aur KMP matching logic same hai.
* Tumhara `kmpmatch()` isi problem ke liye bhi use ho sakta hai, agar usse `0` ya `1` ke bajay starting index return karwao.

**Difference:** LC 28 mein first occurrence ka index return karna hota hai, jabki LC 686 mein minimum repetition count chahiye.

---

# 📈 Time and Space Complexity

Let:

* `N = a.size()`
* `M = b.size()`
* `R = number of repetitions`

### Time Complexity

`a` ko repeat karne mein total string length approximately `O(M + N)` hoti hai.

KMP search ka time `O(text length + pattern length)` hota hai.

Hum maximum do searches karte hain: `temp` aur `temp + a`.

**Overall Time Complexity: `O(M + N)`**

### Space Complexity

* `temp` string: `O(M + N)`
* LPS array: `O(M)`

**Overall Auxiliary Space: `O(M + N)`**, mainly due to the repeated string and LPS array.
