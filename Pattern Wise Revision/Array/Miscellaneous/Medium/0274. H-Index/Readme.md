# LeetCode 274 - H-Index

## Problem Summary

You are given an array `citations`.

Each element represents the **number of citations** received by one research paper.

Your task is to find the researcher's **H-Index**.

---

# What is H-Index?

A researcher has an **H-Index = h** if:

```text id="hidx1"
At least h papers have
at least h citations each.
```

The remaining papers may have **less than h citations**.

---

# Easy Understanding

Question is asking:

```text id="hidx2"
Can I find

h papers

whose citations are

greater than or equal to h ?
```

The **largest possible h** is the answer.

---

# Example 1

Input

```text id="hidx3"
citations = [3,0,6,1,5]
```

Sort in descending order

```text id="hidx4"
6 5 3 1 0
```

Now check

### h = 1

Need

```text id="hidx5"
1 paper

having at least 1 citation
```

```text id="hidx6"
6
```

Yes.


### h = 2

Need

```text id="hidx7"
2 papers

having at least 2 citations
```

```text id="hidx8"
6

5
```

Yes.


### h = 3

Need

```text id="hidx9"
3 papers

having at least 3 citations
```

```text id="hidx10"
6

5

3
```

Yes.



### h = 4

Need

```text id="hidx11"
4 papers

having at least 4 citations
```

Available

```text id="hidx12"
6

5

3

1
```

Only

```text id="hidx13"
2
```

papers satisfy.

Not possible.

Answer

```text id="hidx14"
3
```

---

# Visual Understanding

After sorting

```text id="hidx15"
6   5   3   1   0
```

Write paper numbers.

```text id="hidx16"
Paper 1 → 6

Paper 2 → 5

Paper 3 → 3

Paper 4 → 1

Paper 5 → 0
```

Compare

```text id="hidx17"
Citation >= Paper Number ?
```

| Paper Number | Citation | Valid |
| ------------ | -------: | :---: |
| 1            |        6 |   ✅   |
| 2            |        5 |   ✅   |
| 3            |        3 |   ✅   |
| 4            |        1 |   ❌   |

Stop.

Answer

```text id="hidx18"
3
```

---

# Why Sorting?

Sorting puts the highest cited papers first.

Then

```text id="hidx19"
Paper Number

↓

Required Citations
```

becomes very easy to compare.


---

# Approach

### Step 1

Sort in descending order.

```cpp
sort(citations.begin(), citations.end(), greater<int>());
```



### Step 2

Traverse the array.

```cpp
for(int i=0;i<citations.size();i++)
```


### Step 3

Check

```cpp
citations[i] >= i+1
```

Meaning

```text id="hidx21"
Current paper has enough citations.
```

Increase H-index.



### Step 4

If condition fails,

```text id="hidx22"
No larger H-index is possible.
```

Break.


### Step 5

Return answer.

---

# Dry Run

Input

```text id="hidx23"
citations = [3,0,6,1,5]
```

Sort

```text id="hidx24"
6 5 3 1 0
```

Initially

```text id="hidx25"
count = 0
```



### i = 0

Need

```text id="hidx26"
1 citation
```

Current

```text id="hidx27"
6
```

```text id="hidx28"
6 >= 1
```

Yes.

```text id="hidx29"
count = 1
```



### i = 1

Need

```text id="hidx30"
2 citations
```

Current

```text id="hidx31"
5
```

```text id="hidx32"
5 >= 2
```

Yes.

```text id="hidx33"
count = 2
```



### i = 2

Need

```text id="hidx34"
3 citations
```

Current

```text id="hidx35"
3
```

```text id="hidx36"
3 >= 3
```

Yes.

```text id="hidx37"
count = 3
```



### i = 3

Need

```text id="hidx38"
4 citations
```

Current

```text id="hidx39"
1
```

```text id="hidx40"
1 >= 4
```

False.

Stop.

Return

```text id="hidx41"
3
```


---

# Time Complexity

Sorting

```text id="hidx45"
O(n log n)
```

Traversal

```text id="hidx46"
O(n)
```

Overall

```text id="hidx47"
O(n log n)
```

---

# Space Complexity

```text id="hidx48"
O(1)
```

(ignoring the internal stack used by sorting)

---
