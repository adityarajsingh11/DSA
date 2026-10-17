# 📝 Count Inversions — GFG

[Count Inversions — GeeksforGeeks](https://www.geeksforgeeks.org/problems/inversion-of-array-1587115620/1)

## 📌 Problem Statement

Given an array of integers `arr[]`, count the number of inversions in the array.

An **inversion** is a pair of indices `(i, j)` such that:

```cpp
i < j && arr[i] > arr[j]
```

In simple words, agar array mein koi element apne right side wale kisi element se greater hai, toh woh pair ek inversion hai.

### Example 1

```text
Input:  arr = [2, 4, 1, 3, 5]
Output: 3
```

**Explanation:**

The inversion pairs are:

```text
(2, 1)  → 2 > 1
(4, 1)  → 4 > 1
(4, 3)  → 4 > 3
```

Total inversions = `3`.

### Example 2

```text
Input:  arr = [5, 4, 3, 2, 1]
Output: 10
```

The array is in descending order, so every pair `(i, j)` where `i < j` is an inversion.

Total inversions:

```text
n × (n - 1) / 2
= 5 × 4 / 2
= 10
```

---

# Approach 1: Brute Force

## 💡 Approach

Tumhara brute-force approach simple hai:

1. `i` ko har index par move karo.
2. Har `i` ke liye, `j = i + 1` se aage traverse karo.
3. Agar `arr[i] > arr[j]`, toh inversion count increment karo.
4. End mein total count return kar do.

### 💻 Code

```cpp
class Solution {
public:
    int inversionCount(vector<int>& arr) {
        int n = arr.size();
        int count = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (arr[i] > arr[j]) {
                    count++;
                }
            }
        }

        return count;
    }
};
```

## 🔍 Code Explanation

```cpp
for (int i = 0; i < n; i++)
```

Har element ko ek baar select karte hain.

```cpp
for (int j = i + 1; j < n; j++)
```

Current element ke right side ke elements check karte hain.

`j = i + 1` se start karne ka reason hai ki inversion mein `i < j` hona chahiye.

```cpp
if (arr[i] > arr[j]) {
    count++;
}
```

Agar left element right element se greater hai, toh ek inversion mil gaya.

## 🧪 Dry Run

Input:

```text
arr = [2, 4, 1, 3, 5]
```

| `i` | `arr[i]` | `j` | `arr[j]` | Condition | Count |
| --: | -------: | --: | -------: | --------- | ----: |
|   0 |        2 |   1 |        4 | `2 > 4` ❌ |     0 |
|   0 |        2 |   2 |        1 | `2 > 1` ✅ |     1 |
|   0 |        2 |   3 |        3 | `2 > 3` ❌ |     1 |
|   0 |        2 |   4 |        5 | `2 > 5` ❌ |     1 |
|   1 |        4 |   2 |        1 | `4 > 1` ✅ |     2 |
|   1 |        4 |   3 |        3 | `4 > 3` ✅ |     3 |
|   1 |        4 |   4 |        5 | `4 > 5` ❌ |     3 |
|   2 |        1 |   3 |        3 | `1 > 3` ❌ |     3 |
|   2 |        1 |   4 |        5 | `1 > 5` ❌ |     3 |
|   3 |        3 |   4 |        5 | `3 > 5` ❌ |     3 |

Final answer:

```text
3
```

### ⏱️ Complexity

* **Time:** `O(n²)` — nested loops check all pairs.
* **Auxiliary space:** `O(1)` — only a few variables are used.

**Limitation:** Large arrays ke liye yeh approach slow ho jaata hai aur TLE aa sakta hai.

---

# Approach 2: Merge Sort — Optimized Approach

## Core Concept

Merge Sort ka use karke inversions count kar sakte hain in **`O(n log n)` time**.

Normal Merge Sort array ko sort karta hai. Hum usi process ke during inversions bhi count karenge.

Inversions ko three categories mein divide kar sakte hain:

1. **Left inversions:** Dono elements left half mein hain.
2. **Right inversions:** Dono elements right half mein hain.
3. **Cross inversions:** Ek element left half mein aur doosra right half mein hai.

Total inversions:

```text
Total Inversions =
    Left Inversions
  + Right Inversions
  + Cross Inversions
```

Tumhara code isi concept ka use karta hai.

## 🧠 Most Important Concept: `mid - i + 1`

Merge step mein yeh line sabse important hai:

```cpp
invCount += (mid - i + 1);
```

Samjho sorted halves hain:

```text
Left half:  [2, 4, 6]
Right half: [1, 5]
```

Pointers:

```text
Left:  [2, 4, 6]
        ↑
        i

Right: [1, 5]
        ↑
        j
```

Compare:

```text
arr[i] = 2
arr[j] = 1
```

Since:

```text
2 > 1
```

Right half ka `1` left half ke `2`, `4`, aur `6` se chhota hai.

Isliye inversions hain:

```text
(2,1), (4,1), (6,1)
```

Total new inversions:

```text
3
```

Formula:

```cpp
mid - i + 1
```

Suppose:

```text
mid = 2
i   = 0
```

Then:

```text
mid - i + 1
= 2 - 0 + 1
= 3
```

**Why does this work?**

Merge Sort ke merge step mein left half aur right half pehle se sorted hote hain.

Agar `arr[i] > arr[j]`, toh left half ke `i` se `mid` tak ke saare elements `arr[j]` se greater honge.

Isliye har element ko individually check karne ki zaroorat nahi hoti.

**Important:** Yahan equality inversion nahi hoti. Isi liye merge mein condition `arr[i] <= arr[j]` hai.

---

## Optimized Code

Yeh tumhara Merge Sort approach hai, same logic ke saath.

```cpp
class Solution {
public:
    // Merge two sorted halves and count cross inversions
    int merge(vector<int>& arr, int start, int mid, int end) {
        vector<int> temp;

        int i = start;
        int j = mid + 1;
        int invCount = 0;

        while (i <= mid && j <= end) {
            if (arr[i] <= arr[j]) {
                temp.push_back(arr[i]);
                i++;
            }
            else {
                temp.push_back(arr[j]);
                j++;

                // Count all remaining elements in the left half
                invCount += (mid - i + 1);
            }
        }

        // Copy remaining elements from the left half
        while (i <= mid) {
            temp.push_back(arr[i]);
            i++;
        }

        // Copy remaining elements from the right half
        while (j <= end) {
            temp.push_back(arr[j]);
            j++;
        }

        // Copy merged elements back into the original array
        for (int idx = 0; idx < temp.size(); idx++) {
            arr[start + idx] = temp[idx];
        }

        return invCount;
    }

    // Divide the array and count inversions
    int mergeSort(vector<int>& arr, int start, int end) {
        if (start < end) {
            int mid = start + (end - start) / 2;

            int leftInvCount = mergeSort(arr, start, mid);
            int rightInvCount = mergeSort(arr, mid + 1, end);

            int invCount = merge(arr, start, mid, end);

            return leftInvCount + rightInvCount + invCount;
        }

        return 0;
    }

    int inversionCount(vector<int>& arr) {
        return mergeSort(arr, 0, arr.size() - 1);
    }
};
```

---

# 🔍 Code Explanation — Optimized Approach

## Step 1: Divide the array

```cpp
int mergeSort(vector<int>& arr, int start, int end) {
    if (start < end) {
        int mid = start + (end - start) / 2;
```

Array ko do halves mein divide karte hain.

```text
[2, 4, 1, 3]

Left:  [2, 4]
Right: [1, 3]
```

Phir recursively halves ko divide karte hain jab tak single-element arrays na mil jaayein.

Single-element array mein inversions zero hote hain.

## Step 2: Count left-half inversions

```cpp
int leftInvCount = mergeSort(arr, start, mid);
```

Left half ke andar hone wale inversions count karta hai.

## Step 3: Count right-half inversions

```cpp
int rightInvCount = mergeSort(arr, mid + 1, end);
```

Right half ke andar hone wale inversions count karta hai.

## Step 4: Count cross inversions

```cpp
int invCount = merge(arr, start, mid, end);
```

Merge step mein left aur right halves ke beech ke inversions count hote hain.

## Step 5: Return total count

```cpp
return leftInvCount + rightInvCount + invCount;
```

Teeno types ke inversions ko add kar dete hain.

---


# Dry Run

### Input

```text
[6, 3, 5, 2, 7]
```

## Step 1: Divide the Array

```text
                 [6, 3, 5, 2, 7]
                   /          \
             [6, 3, 5]        [2, 7]
               /    \          /  \
           [6, 3]   [5]      [2]  [7]
            /  \
          [6]  [3]
```

Ab tumhare diagram ke according pehle `[6,3]` ko merge karenge, phir `[6,3,5]`, phir `[2,7]`, aur finally dono halves ko merge karenge.


## Step 2: Merge `[6]` and `[3]`

```text
Left  = [6]
Right = [3]
```

Compare:

```text
6 > 3
```

`3` pehle aayega. Ek inversion count hoga.

```text
Inversion = (6,3)

Merged array = [3,6]
Count = 1
```

## Step 3: Merge `[3,6]` and `[5]`

```text
Left  = [3,6]
Right = [5]
```

**Comparison 1:**

```text
3 <= 5
```

`3` add hoga.

```text
temp = [3]
```

**Comparison 2:**

```text
6 > 5
```

`5` add hoga.

Ab `6` se lekar `mid` tak ek element bacha hai jo `5` se greater hai.

```text
invCount += mid - i + 1
          = 1 - 1 + 1
          = 1
```

Inversion:

```text
(6,5)
```

Finally `6` add hoga.

```text
Merged array = [3,5,6]
Count in this merge = 1
```

Left half ke total inversions:

```text
(6,3), (6,5)

Left inversion count = 2
```

## Step 4: Merge `[2]` and `[7]`

```text
Left  = [2]
Right = [7]
```

Compare:

```text
2 <= 7
```

Koi inversion nahi hai.

```text
Merged array = [2,7]
Right inversion count = 0
```


## Step 5: Final Merge — `[3,5,6]` and `[2,7]`

Ab dono sorted halves ko merge karenge.

```text
Left  = [3,5,6]
Right = [2,7]
```

Initially:

```text
i = 0
j = 3
mid = 2
invCount = 0
```

### Comparison 1: `3` and `2`

```text
3 > 2
```

Right-side element `2` chhota hai, so `2` pehle add hoga.

```text
temp = [2]
```

Ab count:

```text
invCount += mid - i + 1
          = 2 - 0 + 1
          = 3
```

**3 inversions kyun?**

Left half mein `3`, `5`, aur `6` teeno `2` se greater hain.

```text
(3,2)
(5,2)
(6,2)
```

Isliye count `3` ho gaya.

### Comparison 2: `3` and `7`

```text
3 <= 7
```

`3` add hoga.

```text
temp = [2,3]
```

### Comparison 3: `5` and `7`

```text
5 <= 7
```

`5` add hoga.

```text
temp = [2,3,5]
```

### Comparison 4: `6` and `7`

```text
6 <= 7
```

`6` add hoga.

```text
temp = [2,3,5,6]
```

Finally `7` add hoga.

```text
Merged array = [2,3,5,6,7]
```

Final merge mein:

```text
Cross inversion count = 3
```


## Step 6: Final Inversion Count

| Merge                 | Inversions |
| --------------------- | ---------: |
| `[6]` and `[3]`       |          1 |
| `[3,6]` and `[5]`     |          1 |
| `[2]` and `[7]`       |          0 |
| `[3,5,6]` and `[2,7]` |          3 |
| **Total**             |      **5** |

### Final Answer

```text
Input:  [6,3,5,2,7]
Output: 5
```

All inversion pairs:

```text
(6,3)
(6,5)
(6,2)
(3,2)
(5,2)
```

**Notebook mein yaad rakhna:**
![alt text](merge.jpeg)

```text
Left inversions  = 2
Right inversions = 0
Cross inversions = 3

Total = 2 + 0 + 3 = 5
```
---

## ⏱️ Complexity Analysis

### Brute Force

* **Time:** `O(n²)`
* **Auxiliary space:** `O(1)`

### Merge Sort

* **Time:** `O(n log n)` — each recursion level processes all elements, and there are `O(log n)` levels.
* **Auxiliary space:** `O(n)` for the temporary merge arrays, plus `O(log n)` recursion stack space.


