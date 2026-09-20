# 📝 LeetCode 49 - Group Anagrams

### LeetCode Link

[49. Group Anagrams](https://leetcode.com/problems/group-anagrams/)

### GFG Link - Not Available



---

# Problem Statement

Given an array of strings, group all strings that are **anagrams** of each other.

Two strings are anagrams if they contain the **same characters with the same frequency**, but their order can be different.

### Example

```text
Input:
["eat", "tea", "tan", "ate", "nat", "bat"]

Output:
[
    ["eat", "tea", "ate"],
    ["tan", "nat"],
    ["bat"]
]
```

Because:

```text
eat → a e t
tea → a e t
ate → a e t
```

So they belong to the same group.

---

# Core Concept ⭐

The main idea is:

> **Convert every anagram into the same key.**

The easiest method is to **sort each string**.

```text
eat → aet
tea → aet
ate → aet

tan → ant
nat → ant

bat → abt
```

Now strings having the same sorted form are anagrams.


---

# Code

```cpp
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {

        unordered_map<string, vector<string>> mp;

        for(int i = 0; i < strs.size(); i++) {

            string key = strs[i];

            // Sort string to create common key
            sort(key.begin(), key.end());

            // Put original string into its group
            mp[key].push_back(strs[i]);
        }

        vector<vector<string>> ans;

        for(auto it : mp) {
            ans.push_back(it.second);
        }

        return ans;
    }
};
```

---

# Concept-by-Concept Explanation

### 1. Create HashMap

```cpp
unordered_map<string, vector<string>> mp;
```

Here:

```text
key   → sorted string
value → all anagrams
```

For example:

```text
"aet" → ["eat", "tea", "ate"]
"ant" → ["tan", "nat"]
"abt" → ["bat"]
```

---

### 2. Take every string

```cpp
string key = strs[i];
```

Suppose:

```text
strs[i] = "tea"
```

We copy it into `key`.

---

### 3. Sort the key

```cpp
sort(key.begin(), key.end());
```

```text
tea
 ↓
aet
```

Now `"aet"` becomes the key.

---

### 4. Store original string

```cpp
mp[key].push_back(strs[i]);
```

Important:

We store the **original string**, not the sorted string.

```text
key = "aet"

mp["aet"] = ["eat", "tea", "ate"]
```

---

# Dry Run

Input:

```text
["eat", "tea", "tan", "ate", "nat", "bat"]
```

| String | Sorted Key | HashMap                 |
| ------ | ---------- | ----------------------- |
| `eat`  | `aet`      | `aet → [eat]`           |
| `tea`  | `aet`      | `aet → [eat, tea]`      |
| `tan`  | `ant`      | `ant → [tan]`           |
| `ate`  | `aet`      | `aet → [eat, tea, ate]` |
| `nat`  | `ant`      | `ant → [tan, nat]`      |
| `bat`  | `abt`      | `abt → [bat]`           |

Final:

```text
aet → [eat, tea, ate]
ant → [tan, nat]
abt → [bat]
```

Therefore:

```text
[
    ["eat", "tea", "ate"],
    ["tan", "nat"],
    ["bat"]
]
```

---

# Why Sorting Works? 🧠

Anagrams contain exactly the same characters.

For example:

```text
eat
tea
ate
```

All contain:

```text
a → 1
e → 1
t → 1
```

After sorting:

```text
eat → aet
tea → aet
ate → aet
```

Therefore, the sorted string can act as a **unique identity/key** for the anagram group.

---

# Complexity

Let:

* `N` = number of strings
* `K` = maximum length of a string

Sorting each string takes:

```text
O(K log K)
```

For `N` strings:

```text
Time = O(N × K log K)
```

Space:

```text
O(N × K)
```

because we store the groups.
