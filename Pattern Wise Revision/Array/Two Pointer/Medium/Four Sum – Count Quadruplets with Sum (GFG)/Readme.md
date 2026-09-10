# 📝 GFG - 4 Sum – Count Quadruplets with Sum

### GFG Link

[4 Sum – Count Quadruplets with Sum](https://www.geeksforgeeks.org/problems/count-quadruplets-with-given-sum/1)


## Note : This is not 2 - Pointer Problem 
---

# Problem Statement

Given an array `arr[]` and an integer `target`, find the **count of quadruplets** whose:

* 4 indices are **unique**
* Sum of 4 elements is equal to `target`

```text
arr[a] + arr[b] + arr[c] + arr[d] = target
```

### Example

```text
arr = [1, 5, 3, 1, 2, 10]
target = 20
```

Valid quadruplet:

```text
5 + 3 + 2 + 10 = 20
```

So:

```text
Answer = 1
```

---

# ⭐ Core Concept — Pair Sum + HashMap

Instead of finding **4 elements directly**, divide 4 elements into **2 pairs**:

```text
arr[a] + arr[b] + arr[c] + arr[d] = target

        ↓ divide

(arr[a] + arr[b]) + (arr[c] + arr[d]) = target
```

Suppose current pair is:

```text
arr[i] + arr[j] = sum
```

Then we need another pair whose sum is:

```text
required = target - sum
```

So we store previous **pair sums** in a HashMap.

```text
First Pair
arr[a] + arr[b]
      ↓
    freq map

Second Pair
arr[i] + arr[j]
      ↓
required = target - sum
      ↓
check freq
```

If `required` exists:

```cpp
count += freq[required];
```

---

# Code

```cpp
class Solution {
public:
    int countSum(vector<int>& arr, int target) {

        int n = arr.size();
        int count = 0;

        unordered_map<int, int> freq;

        for(int i = 0; i < n - 1; i++) {

            // Find second pair
            for(int j = i + 1; j < n; j++) {

                int sum = arr[i] + arr[j];

                int required = target - sum;

                count += freq[required];
            }

            // Store first pair sums
            for(int j = 0; j < i; j++) {

                int sum = arr[i] + arr[j];

                freq[sum]++;
            }
        }

        return count;
    }
};
```

---

# 🔍 Code Explanation

### 1. Frequency Map

```cpp
unordered_map<int, int> freq;
```

`freq` stores:

```text
pair sum → number of times it occurred
```

For example:

```text
freq[8] = 2
```

means pair sum `8` was found **2 times**.

---

### 2. Outer Loop

```cpp
for(int i = 0; i < n - 1; i++)
```

We consider `arr[i]` as part of the **second pair**.

---

### 3. Find Second Pair

```cpp
for(int j = i + 1; j < n; j++)
```

Current pair:

```cpp
int sum = arr[i] + arr[j];
```

We calculate the remaining required pair:

```cpp
int required = target - sum;
```

For example:

```text
target = 20
current pair = 2 + 10 = 12

required = 20 - 12
         = 8
```

So we need a previous pair having sum `8`.

---

### 4. Check HashMap

```cpp
count += freq[required];
```

Suppose:

```text
freq[8] = 1
```

Then:

```text
count += 1
```

One quadruplet is found.

If:

```text
freq[8] = 3
```

then there are **3 different quadruplets** using this current pair.

---

# ⭐ Why Store Pairs After Checking?

This is the **most important part**:

```cpp
// First: find second pair
for(int j = i + 1; j < n; j++) {
    ...
}

// Then: store pairs
for(int j = 0; j < i; j++) {
    ...
}
```

We first check existing pairs and **then add pairs containing `arr[i]`**.

This guarantees:

```text
previous pair indices < current pair indices
```

So the two pairs cannot use the same index.

### Example

```text
Previous pair:
(a, b)

Current pair:
(i, j)

a < b < i < j
```

Therefore all 4 indices are unique. ✅

---

# 🔥 Dry Run

```text
arr = [1, 5, 3, 1, 2, 10]
target = 20
```

The important quadruplet is:

```text
5 + 3 + 2 + 10 = 20
```

Split it:

```text
5 + 3 = 8
2 + 10 = 12

8 + 12 = 20
```

When:

```text
i = 4
arr[i] = 2
```

and:

```text
j = 5
arr[j] = 10
```

Current pair:

```text
sum = 2 + 10 = 12
```

Required:

```text
required = 20 - 12
         = 8
```

Before `i = 4`, the map contains pair sums from previous indices, including:

```text
5 + 3 = 8
```

Therefore:

```text
freq[8] = 1
```

So:

```text
count += freq[8]
count += 1

count = 1
```

Quadruplet:

```text
5 + 3 + 2 + 10 = 20
```

Answer:

```text
1
```

---

# 🧠 Why This Is O(n²)?

We have two main pair-processing loops.

For every `i`, we process the elements around it.

The total number of pairs is approximately:

```text
n × n
```

Therefore:

```text
Time Complexity = O(n²)
```

HashMap lookup is **O(1) average**.

Space:

```text
Space Complexity = O(n²)
```

because we may store up to `O(n²)` pair sums.

---

# ⚠️ Important Difference from 4Sum

### LeetCode 18 — 4Sum

```text
Sort
↓
Fix 2 elements
↓
Two Pointers
```

Usually:

```text
O(n³)
```

### This GFG Question

```text
Pair Sum
↓
HashMap
↓
Find required pair
```

```text
O(n²)
```

So this is a very important **pair-sum + frequency map** pattern.

## Note - `Pehle check isliye karte hain taaki HashMap mein sirf previous indices ke pair sums ho. Baad mein add isliye karte hain taaki current index next iterations mein previous index ban sake.`