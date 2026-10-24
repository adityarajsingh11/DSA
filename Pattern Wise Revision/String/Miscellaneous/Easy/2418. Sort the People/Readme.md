
# 📝 LeetCode 2418 - Sort the People

### Leetcode Link

[LeetCode 2418 – Sort the People](https://leetcode.com/problems/sort-the-people/?utm_source=chatgpt.com)

### GFG Link

No direct GFG problem is needed for this exact question.

---

# 📌 Problem Statement

Given two arrays:

```text
names   → names of people
heights → heights of people
```

Both arrays have the **same length**.

We have to return the names sorted according to their heights in **descending order** — tallest person first.

### Example

```text
names   = ["Mary", "John", "Emma"]
heights = [180, 165, 170]
```

Relationship:

```text
Mary → 180
John → 165
Emma → 170
```

Sort heights descending:

```text
180 → Mary
170 → Emma
165 → John
```

Answer:

```text
["Mary", "Emma", "John"]
```

---

# ⭐ Core Concept

The most important thing is:

> **Name aur height ka relationship break nahi hona chahiye.**

Initially:

```text
Mary → 180
John → 165
Emma → 170
```

After sorting:

```text
Mary → 180
Emma → 170
John → 165
```

So we need to somehow **store height + corresponding name together**.

There are two approaches in your code:

### Method 1 - Vector of Pairs

```text
vector<pair<int,string>>
```

### Method 2 - Unordered Map (Hashing)

```text
unordered_map<int,string>
```

Both ultimately use:

```text
Height → Name
```

---

# 🥇 Approach 1: `vector<pair<int,string>>`

## Code

```cpp id="w9a8e3"
class Solution {
public:
    vector<string> sortPeople(vector<string>& names, vector<int>& heights) {
        
        vector<pair<int,string>> v;

        for(int i = 0; i < names.size(); i++) {
            v.push_back({heights[i], names[i]});
        }

        sort(v.rbegin(), v.rend());

        vector<string> ans;

        for(int i = 0; i < v.size(); i++) {
            ans.push_back(v[i].second);
        }

        return ans;
    }
};
```

---

# 🔍 Approach 1 Explanation

## Step 1: Create vector of pairs

```cpp id="o7xgjb"
vector<pair<int,string>> v;
```

Each pair will contain:

```text
(height, name)
```

For example:

```text
(180, "Mary")
(165, "John")
(170, "Emma")
```

---

## Step 2: Store Height + Name

```cpp id="xvqqz7"
for(int i = 0; i < names.size(); i++) {
    v.push_back({heights[i], names[i]});
}
```

Suppose:

```text
names:
["Mary", "John", "Emma"]

heights:
[180, 165, 170]
```

Loop:

### `i = 0`

```text
heights[0] = 180
names[0] = Mary
```

Store:

```text
(180, Mary)
```

### `i = 1`

```text
(165, John)
```

### `i = 2`

```text
(170, Emma)
```

So:

```text id="v1m0qn"
v = {
    (180, Mary),
    (165, John),
    (170, Emma)
}
```

---

## ⭐ Step 3: Sort in Descending Order

```cpp id="4cif8d"
sort(v.rbegin(), v.rend());
```

Normally:

```cpp
sort(v.begin(), v.end());
```

sorts ascending.

Example:

```text
165 John
170 Emma
180 Mary
```

But:

```cpp
sort(v.rbegin(), v.rend());
```

uses **reverse iterators**, so sorting becomes descending:

```text
180 Mary
170 Emma
165 John
```

---

## 🧠 Important Point About `pair`

C++ pair sorting first compares:

```text
first
```

then:

```text
second
```

Our pair is:

```cpp id="v5h1xj"
pair<int,string>
```

So it primarily sorts by:

```text
height
```

which is exactly what we want.

---

## Step 4: Create Answer

```cpp id="h3p8s2"
vector<string> ans;
```

Now we only need names.

---

## Step 5: Take `.second`

```cpp id="m2u4e7"
ans.push_back(v[i].second);
```

Remember:

```text
pair:

first  → height
second → name
```

So:

```text
(180, Mary)
   ↓
v[i].second
   ↓
Mary
```

Final:

```text
ans = ["Mary", "Emma", "John"]
```

---

## 🧪 Approach 1 Complete Dry Run

Input:

```text id="w4v6w8"
names   = ["Mary", "John", "Emma"]
heights = [180, 165, 170]
```

### Create pairs

| `i` | Height | Name | `v`          |
| --: | -----: | ---- | ------------ |
|   0 |    180 | Mary | `(180,Mary)` |
|   1 |    165 | John | `(165,John)` |
|   2 |    170 | Emma | `(170,Emma)` |

Before sorting:

```text
(180, Mary)
(165, John)
(170, Emma)
```

After:

```cpp
sort(v.rbegin(), v.rend());
```

```text
(180, Mary)
(170, Emma)
(165, John)
```

Extract `.second`:

```text
Mary
Emma
John
```

### Answer

```text
["Mary", "Emma", "John"]
```

---

# 🥈 Approach 2: `unordered_map`

Your second solution:

```cpp id="ly8r6x"
class Solution {
public:
    vector<string> sortPeople(vector<string>& names, vector<int>& heights) {
        
        unordered_map<int, string> mp;

        for(int i = 0; i < names.size(); i++) {
            mp[heights[i]] = names[i];
        }

        sort(heights.rbegin(), heights.rend());

        vector<string> ans;

        for(int i = 0; i < heights.size(); i++) {
            ans.push_back(mp[heights[i]]);
        }

        return ans;
    }
};
```

---

# 🔍 Approach 2 Explanation

Here we create:

```cpp id="4fl8xr"
unordered_map<int,string> mp;
```

Mapping:

```text
height → name
```

Example:

```text
180 → Mary
165 → John
170 → Emma
```

---

## Step 1: Create Mapping

```cpp id="gqf7cx"
for(int i = 0; i < names.size(); i++) {
    mp[heights[i]] = names[i];
}
```

### `i = 0`

```text
mp[180] = Mary
```

### `i = 1`

```text
mp[165] = John
```

### `i = 2`

```text
mp[170] = Emma
```

Now:

```text
mp:

180 → Mary
165 → John
170 → Emma
```

---

## ⭐ Step 2: Sort Heights

```cpp id="m2d8d1"
sort(heights.rbegin(), heights.rend());
```

Initially:

```text
[180, 165, 170]
```

After descending sort:

```text
[180, 170, 165]
```

---

## ⭐ Step 3: Find Name Using Height

Now:

```cpp id="r7bq0d"
mp[heights[i]]
```

### `i = 0`

```text
heights[0] = 180
```

Find:

```text
mp[180]
```

Gives:

```text
Mary
```

### `i = 1`

```text
heights[1] = 170
mp[170] = Emma
```

### `i = 2`

```text
heights[2] = 165
mp[165] = John
```

Final:

```text
["Mary", "Emma", "John"]
```

---

## 🧪 Approach 2 Complete Dry Run

Input:

```text
names   = ["Mary", "John", "Emma"]
heights = [180, 165, 170]
```

### Mapping creation

```text
i = 0
180 → Mary

i = 1
165 → John

i = 2
170 → Emma
```

Map:

```text
┌────────┬───────┐
│ Height │ Name  │
├────────┼───────┤
│ 180    │ Mary  │
│ 165    │ John  │
│ 170    │ Emma  │
└────────┴───────┘
```

### Sort heights

```text
Before:
[180, 165, 170]

After:
[180, 170, 165]
```

### Lookup

```text
180 → Mary
170 → Emma
165 → John
```

Answer:

```text
["Mary", "Emma", "John"]
```

---

# 🔥 Why Does Approach 2 Work?

Initially:

```text
names[i] ↔ heights[i]
```

We convert this relationship into:

```text
height → name
```

Then we can freely sort `heights`.

For example:

```text
Sorted heights:

180
170
165
```

And use the map:

```text
180 → Mary
170 → Emma
165 → John
```

So we reconstruct the answer.

---

# ⚔️ Comparison of Both Solutions

| Feature            | Pair Approach   | Map Approach       |
| ------------------ | --------------- | ------------------ |
| Data structure     | `vector<pair>`  | `unordered_map`    |
| Stores             | `(height,name)` | `height → name`    |
| Sort               | Pair vector     | Heights only       |
| Lookup             | Direct          | Hash lookup        |
| Easy to understand | ⭐⭐⭐⭐⭐           | ⭐⭐⭐⭐               |
| Time               | O(n log n)      | O(n log n) average |
| Space              | O(n)            | O(n)               |
| Recommended        | **Yes**         | Yes                |

---

# ⏱️ Time Complexity

## Approach 1

Creating pairs:

```text
O(n)
```

Sorting:

```text
O(n log n)
```

Creating answer:

```text
O(n)
```

Therefore:

> **Time = O(n log n)**

Space:

```text
v → O(n)
ans → O(n)
```

> **Space = O(n)**

---

## Approach 2

Creating map:

```text
O(n) average
```

Sorting heights:

```text
O(n log n)
```

Creating answer:

```text
O(n) average
```

Therefore:

> **Time = O(n log n)**

Space:

```text
map → O(n)
ans → O(n)
```

> **Space = O(n)**

---

# ⚠️ Important Condition for Approach 2

Your map solution assumes that **heights are unique**.

For this LeetCode problem, heights are guaranteed to be unique, so:

```cpp
mp[heights[i]] = names[i];
```

is safe.

But suppose:

```text
names   = ["A", "B"]
heights = [180, 180]
```

Then:

```text
mp[180] = A
mp[180] = B
```

`A` gets overwritten.

So map approach would not work correctly if duplicate heights were allowed.

The **pair approach** can handle duplicate heights much more naturally.

---

# 🧠 Which Solution Should You Learn?

### For DSA learning:

**Approach 1 — Pair**

```cpp
vector<pair<int,string>> v;
```

is better because the relationship stays together:

```text
(height, name)
```

You don't have to remember anything separately.

### For understanding HashMap:

Approach 2 is useful because it teaches:

```text
unordered_map<key, value>
```

and the pattern:

```text
sort keys → use map to retrieve values
```
