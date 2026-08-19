# 🔢 LeetCode 697 — Degree of an Array

### 🔗 Question Link

**LeetCode:** [697. Degree of an Array](https://leetcode.com/problems/degree-of-an-array/?utm_source=chatgpt.com)

---

# Problem Statement

Given an integer array `nums`, find the **smallest possible length of a contiguous subarray** that has the **same degree** as the entire array.

### What is Degree?

Array ka **degree = maximum frequency of any element**.

Example:

```text
nums = [1, 2, 2, 3, 1, 4, 2]

Frequency:

1 → 2 times
2 → 3 times  ← maximum
3 → 1 time
4 → 1 time
```

Therefore:

```text
Degree = 3
```

Now we need the **shortest subarray whose degree is also 3**.

For `2`:

```text
[2, 2, 3, 1, 4, 2]
 ↑                 ↑
 first             last
```

Length:

```text
last - first + 1
= 6 - 1 + 1
= 6
```

Answer:

```text
6
```

---

# Core Concept 

The most important observation is:

> Agar kisi element ki frequency maximum hai, toh shortest valid subarray mein us element ki **first occurrence se last occurrence tak ka complete range** include hona hi chahiye.

So we need three pieces of information:

```text
value
 ↓
frequency
first occurrence
last occurrence
```

### Example

```text
nums = [1, 2, 2, 3, 1, 4, 2]

          0  1  2  3  4  5  6
          ↓  ↓  ↓  ↓  ↓  ↓  ↓
          1  2  2  3  1  4  2
             ↑              ↑
           first           last
             1              6
```

For `2`:

```text
frequency = 3
first = 1
last = 6
```

Therefore shortest subarray containing all `2`s:

```text
length = last - first + 1
       = 6 - 1 + 1
       = 6
```

---

# Method 1 — Frequency + First + Last ⭐

Your first solution maintains **three hashmaps**:

```cpp
unordered_map<int, int> freq;
unordered_map<int, int> first;
unordered_map<int, int> last;
```

### Meaning

```text
freq[x]  → x kitni baar aaya

first[x] → x first time kis index par aaya

last[x]  → x last time kis index par aaya
```

---

# Method 1 — Code

```cpp
class Solution {
public:
    int findShortestSubArray(vector<int>& nums) {

        unordered_map<int, int> freq;
        unordered_map<int, int> first;
        unordered_map<int, int> last;

        for (int i = 0; i < nums.size(); i++) {

            freq[nums[i]]++;

            if (first.find(nums[i]) == first.end()) {
                first[nums[i]] = i;
            }

            last[nums[i]] = i;
        }

        int degree = 0;

        for (auto x : freq) {
            degree = max(degree, x.second);
        }

        int ans = nums.size();

        for (auto x : freq) {

            int value = x.first;

            if (freq[value] == degree) {

                int length = last[value] - first[value] + 1;

                ans = min(ans, length);
            }
        }

        return ans;
    }
};
```

---

# Method 1 — Code Explanation

## Step 1 — Frequency

```cpp
freq[nums[i]]++;
```

Har element ki frequency count karo.

Example:

```text
nums = [1, 2, 2, 3, 1, 4, 2]

freq:

1 → 2
2 → 3
3 → 1
4 → 1
```

## Step 2 — First Occurrence

```cpp
if (first.find(nums[i]) == first.end()) {
    first[nums[i]] = i;
}
```

Agar element pehli baar mila:

```text
first[element] = current index
```

### Why only once?

Because humein **first occurrence** hi chahiye.

Example:

```text
2 appears at:

index 1
index 2
index 6
```

Then:

```text
first[2] = 1
```

## Step 3 — Last Occurrence

```cpp
last[nums[i]] = i;
```

Har baar update karte hain.

So last occurrence automatically save ho jaati hai.

For `2`:

```text
index 1 → last[2] = 1
index 2 → last[2] = 2
index 6 → last[2] = 6
```

Final:

```text
last[2] = 6
```

## Find Degree

```cpp
int degree = 0;

for (auto x : freq) {
    degree = max(degree, x.second);
}
```

Example:

```text
freq:

1 → 2
2 → 3
3 → 1
4 → 1
```

Maximum:

```text
degree = 3
```

---

# Find Shortest Subarray

Ab sirf un elements ko check karna hai jinki frequency:

```text
= degree
```

Example:

```text
degree = 3
```

Only:

```text
2 → frequency 3
```

For `2`:

```text
first[2] = 1
last[2] = 6
```

Length:

```text
last - first + 1
= 6 - 1 + 1
= 6
```

So:

```text
ans = 6
```

---

# ⭐ Why `+1`?

Suppose:

```text
first = 2
last = 5
```

Indexes:

```text
2, 3, 4, 5
```

Number of elements:

```text
5 - 2 + 1 = 4
```

Without `+1`:

```text
5 - 2 = 3 ❌
```

So:

> **Subarray length = last index − first index + 1**

---

# Method 1 Complete Dry Run

Take:

```text
nums = [1, 2, 2, 3, 1, 4, 2]
```

Indexes:

```text
index :  0  1  2  3  4  5  6
value :  1  2  2  3  1  4  2
```

### First Pass

|  i | value | freq | first | last |
| -: | ----: | ---: | ----: | ---: |
|  0 |     1 |    1 |     0 |    0 |
|  1 |     2 |    1 |     1 |    1 |
|  2 |     2 |    2 |     1 |    2 |
|  3 |     3 |    1 |     3 |    3 |
|  4 |     1 |    2 |     0 |    4 |
|  5 |     4 |    1 |     5 |    5 |
|  6 |     2 |    3 |     1 |    6 |

Final:

```text
freq:

1 → 2
2 → 3
3 → 1
4 → 1
```

Degree:

```text
degree = 3
```

Only `2` has degree `3`.

```text
first[2] = 1
last[2] = 6
```

Therefore:

```text
length = 6 - 1 + 1
       = 6
```

### ✅ Answer

```text
6
```

---

# Method 2 — Optimized One-Pass Approach

Your second solution is more elegant.

Instead of:

```text
1st pass → frequency
2nd pass → degree
3rd pass → answer
```

we calculate everything **while traversing the array once**.

We only need:

```cpp
unordered_map<int, int> freq;
unordered_map<int, int> first;
```

No `last` map is required.

---

# Main Idea of Method 2

At index `i`, when we see `nums[i]`:

```text
frequency increases
```

and because current index `i` is its latest occurrence:

```text
current subarray length =
i - first[nums[i]] + 1
```

So we can calculate the candidate answer immediately.

---

# Method 2 Code

```cpp
class Solution {
public:
    int findShortestSubArray(vector<int>& nums) {

        unordered_map<int, int> freq;
        unordered_map<int, int> first;

        int degree = 0;
        int ans = nums.size();

        for (int i = 0; i < nums.size(); i++) {

            if (first.find(nums[i]) == first.end()) {
                first[nums[i]] = i;
            }

            freq[nums[i]]++;

            if (freq[nums[i]] > degree) {
                degree = freq[nums[i]];

                ans = i - first[nums[i]] + 1;
            }

            else if (freq[nums[i]] == degree) {
                ans = min(ans, i - first[nums[i]] + 1);
            }
        }

        return ans;
    }
};
```

---

# Understand Method 2 Carefully

There are only **two important cases**.


## Case 1 — New Degree Found

```cpp
if (freq[nums[i]] > degree)
```

Suppose:

```text
degree = 2
```

and current element's frequency becomes:

```text
3
```

Then:

```text
new degree = 3
```

So update:

```cpp
degree = freq[nums[i]];
```

And because this element has just reached a new maximum frequency:

```cpp
ans = i - first[nums[i]] + 1;
```

## Case 2 — Same Degree

```cpp
else if (freq[nums[i]] == degree)
```

Suppose current degree is:

```text
degree = 3
```

and another element also reaches frequency `3`.

Now there are multiple candidates.

We need the **shorter one**.

Therefore:

```cpp
ans = min(ans, i - first[nums[i]] + 1);
```

---

# ⭐ Method 2 Dry Run

Take:

```text
nums = [1, 2, 2, 3, 1, 4, 2]
```

Initial:

```text
degree = 0
ans = 7
```


## i = 0

```text
nums[i] = 1
```

First occurrence:

```text
first[1] = 0
```

Frequency:

```text
freq[1] = 1
```

Now:

```text
1 > 0
```

New degree:

```text
degree = 1
```

Length:

```text
0 - 0 + 1 = 1
```

So:

```text
ans = 1
```

## i = 1

```text
nums[i] = 2
```

First:

```text
first[2] = 1
```

Frequency:

```text
freq[2] = 1
```

Now:

```text
freq[2] == degree
1 == 1
```

Candidate length:

```text
1 - 1 + 1 = 1
```

```text
ans = min(1, 1)
    = 1
```


## i = 2

```text
nums[i] = 2
```

First already exists:

```text
first[2] = 1
```

Frequency:

```text
freq[2] = 2
```

Now:

```text
2 > degree(1)
```

New degree:

```text
degree = 2
```

Candidate:

```text
2 - 1 + 1 = 2
```

So:

```text
ans = 2
```


## i = 3

```text
nums[i] = 3
```

First:

```text
first[3] = 3
```

Frequency:

```text
freq[3] = 1
```

Since:

```text
1 < degree(2)
```

Nothing changes.

```text
degree = 2
ans = 2
```

## i = 4

```text
nums[i] = 1
```

Frequency:

```text
freq[1] = 2
```

Now:

```text
freq[1] == degree
2 == 2
```

Candidate:

```text
i - first[1] + 1
= 4 - 0 + 1
= 5
```

Compare:

```text
ans = min(2, 5)
    = 2
```

So no change.


## i = 5

```text
nums[i] = 4
```

Frequency:

```text
freq[4] = 1
```

Nothing changes.

```text
degree = 2
ans = 2
```


## i = 6 ⭐

```text
nums[i] = 2
```

Frequency becomes:

```text
freq[2] = 3
```

Now:

```text
3 > degree(2)
```

So:

```text
degree = 3
```

Candidate:

```text
6 - first[2] + 1
= 6 - 1 + 1
= 6
```

Therefore:

```text
ans = 6
```

---

# 📊 Complete Dry Run Table

| `i` | `nums[i]` | Frequency | Degree | Candidate Length | Answer |
| --: | --------: | --------: | -----: | ---------------: | -----: |
|   0 |         1 |         1 |      1 |                1 |      1 |
|   1 |         2 |         1 |      1 |                1 |      1 |
|   2 |         2 |         2 |      2 |                2 |      2 |
|   3 |         3 |         1 |      2 |                — |      2 |
|   4 |         1 |         2 |      2 |                5 |      2 |
|   5 |         4 |         1 |      2 |                — |      2 |
|   6 |         2 |         3 |      3 |                6 |      6 |

Final:

```text
degree = 3
answer = 6
```

---

# 🧩 Visual Understanding

For element `2`:

```text
index:
 0  1  2  3  4  5  6
 ↓  ↓  ↓  ↓  ↓  ↓  ↓
 1  2  2  3  1  4  2
    ↑              ↑
  first           current
    1               6
```

At `i = 6`:

```text
frequency of 2 = 3
```

So `2` has become the degree element.

Shortest subarray containing all three `2`s:

```text
[2, 2, 3, 1, 4, 2]
 ↑                 ↑
 1                 6
```

Length:

```text
6 - 1 + 1 = 6
```

---

# ⭐ Why Method 2 Doesn't Need `last[]`

Method 1 stores:

```cpp
last[value] = last index
```

But Method 2 is traversing from:

```text
left → right
```

So current index `i` itself is the latest occurrence.

Therefore:

```text
last[value]
```

is simply:

```text
i
```

at the moment we're processing that occurrence.

Hence:

```cpp
i - first[nums[i]] + 1
```

is enough.

### Remember

> **One-pass traversal mein current index `i` hi current/last occurrence hai.**

---

# 19. Method 1 vs Method 2

|                              | Method 1   | Method 2 ⭐     |
| ---------------------------- | ---------- | -------------- |
| Frequency map                | ✅          | ✅              |
| First map                    | ✅          | ✅              |
| Last map                     | ✅          | ❌              |
| Passes                       | Multiple   | One            |
| Degree separately calculated | ✅          | ❌              |
| Candidate calculated         | Later      | Immediately    |
| Time                         | `O(N)`     | `O(N)`         |
| Space                        | `O(N)`     | `O(N)`         |
| Simplicity                   | Very clear | More optimized |

### Which one should you remember?

For interviews:

**Method 2 ⭐**

But Method 1 is excellent for understanding the concept first.
