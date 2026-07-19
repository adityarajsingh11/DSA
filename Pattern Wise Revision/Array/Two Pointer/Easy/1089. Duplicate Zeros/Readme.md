# 📝 LeetCode 1089 – Duplicate Zeros

[LeetCode 1089 – Duplicate Zeros](https://leetcode.com/problems/duplicate-zeros/?utm_source=chatgpt.com)

---

# 📌 Problem Summary

You are given a **fixed-size array**.

Whenever you find a `0`, **duplicate it**.

All elements to its right should be shifted by one position.

Elements that go beyond the array size are discarded.

You **must modify the array in-place**.

---

## Example 1

**Input**

```text
arr = [1,0,2,3,0,4,5,0]
```

**Output**

```text
[1,0,0,2,3,0,0,4]
```

---

## Example 2

**Input**

```text
arr = [1,2,3]
```

**Output**

```text
[1,2,3]
```

No zero → nothing changes.

---

# 🎯 Main Observation

Whenever we see a zero,

```text
0

↓

0 0
```

But the array size **cannot increase**.

Example

```text
Original

1 0 2 3
```

After duplication

```text
1 0 0 2 3
```

But original size is only **4**.

So final answer becomes

```text
1 0 0 2
```

The last element (`3`) is discarded.

---

# ❌ Brute Force Idea

Whenever you find a zero,

Shift every element to the right by one position.

Then insert another zero.

Example

```text
1 0 2 3
```

Shift

```text
1 0 2 2
```

Shift

```text
1 0 0 2
```

Works correctly.

---

## Brute Force Code

```cpp
for(int i=0;i<n;i++){

    if(arr[i]==0){

        for(int j=n-1;j>i;j--)
            arr[j]=arr[j-1];

        arr[i+1]=0;

        i++;
    }
}
```

---

## Complexity

Time

```text
O(N²)
```

Space

```text
O(1)
```

Reason

Every zero may shift almost the whole array.

---

# 🚀 Optimal Idea

Instead of shifting,

Pretend the array became bigger.

---

Example

Original

```text
1 0 2 3 0 4 5 0
```

Imagine

```text
1 0 0 2 3 0 0 4 5 0 0
```

We **never create this array**.

We only imagine it.

---

# 💡 Why Imagine?

Because shifting is expensive.

Instead,

Copy elements from the back.

No element gets overwritten.

---

#  Key Observation

Original size

```text
8
```

Zeros

```text
3
```

Imaginary size

```text
11
```

So

```cpp
zeros = 3;

i = 7;

j = 10;
```

Meaning

```text
i → Last index of Original Array

j → Last index of Imaginary Array
```

---

# Variable Meaning

```cpp
int zeros = 0;
```

Stores number of zeros.


```cpp
int i=n-1;
```

Points to original array.

Moves from right to left.


```cpp
int j=n+zeros-1;
```

Points to imaginary expanded array.

Moves from right to left.

---

# Why Move Backward?

Suppose

```text
1 0 2 3
```

If we duplicate from front,

```text
1 0 0 ?
```

Where will `2` go?

It gets overwritten.


Moving from back

```text
3

↓

safe

2

↓

safe

0

↓

duplicate

1

↓

safe
```

Nothing gets lost.

---

# Why

```cpp
if(j<n)
```

Initially

```text
j=10
```

Real array

```text
0...7
```

Index

```text
10
```

doesn't exist.

So

```cpp
if(j<n)
```

means

> Write only if the position exists in the real array.

---

# 📌 Algorithm

### Step 1

Count zeros.


### Step 2

Take

```cpp
i=n-1;

j=n+zeros-1;
```


### Step 3

Move backward.


If current element is not zero

Copy once.



If current element is zero

Copy twice.


Ignore writes outside original array.

---

# Dry Run

Input

```text
1 0 2 3 0 4 5 0
```

Zeros

```text
3
```

Pointers

```text
i=7

j=10
```

---

### Iteration 1

```text
i=7

arr[i]=0

j=10
```

Cannot write

```text
10>=8
```

Duplicate zero

Move

```text
i=6

j=8  2 baar kam hua 
```


### Iteration 2

```text
arr = 1 0 2 3 0 4 5 0
```

```text
i = 6
arr[i]=5 not zero j ek baar kam hoga 

j=8
```

Cannot write.

Move

```text
i=5

j=7
```

### Iteration 3

```text

i = 5

arr[i]=4

j=7
```

here 7 < 8
Write

```text
arr[j] = arr[7]=4
```

Array

```text
1 0 2 3 0 4 5 4
```


### Iteration 4

```text

i = 4

arr[i] = arr[4]=0

j=6
```

Write

```text

arr[6]=0 // 1 time
```

Duplicate

```text
arr[5]=0 // 2 time
```
Yaha 2 baar zero kiya h 

Array

```text
1 0 2 3 0 0 0 4
```
Now, i = 3
    j = 4

### Iteration 5

Copy

```text
i = 3
arr[3] = 3
```
j < n  => 4 < 8
arr[4] = arr[i] = 3

Array

```text
1 0 2 3 3 0 0 4
```
Now, i = 2
    j = 3
---

### Iteration 6

Copy

```text
i = 2
arr[2] = 2
```
j < n => 3 < 8
arr[j] = arr[3] = 2

Array

```text
1 0 2 2 3 0 0 4
```
Now, i = 1
    j = 2

### Iteration 7

Current

```text
i = 1
arr[i] = arr[1] = 0

```

Copy twice means j 2 baar minus hoga 2 --> 2

Array

```text
1 0 0 2 3 0 0 4
```

Now, i = 0
  j = 0  

---

### Iteration 8

Copy

```text
1
```

Final

```text
1 0 0 2 3 0 0 4
```

---

# ✅ Optimal Code

```cpp
class Solution {
public:
    void duplicateZeros(vector<int>& arr) {

        int n = arr.size();
        int zeros = 0;

        // Count zeros
        for(int x : arr)
            if(x == 0)
                zeros++;

        int i = n - 1;
        int j = n + zeros - 1;

        while(i < j){

            // Write only if inside original array
            if(j < n)
                arr[j] = arr[i];

            // Duplicate zero
            if(arr[i] == 0){

                j--;

                if(j < n)
                    arr[j] = 0;
            }

            i--;
            j--;
        }
    }
};
```

---


# Complexity

Time

```text
O(N)
```

Space

```text
O(1)
```
