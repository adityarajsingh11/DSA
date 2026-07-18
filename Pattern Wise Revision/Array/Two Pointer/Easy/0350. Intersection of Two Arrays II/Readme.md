# 📘 LeetCode 350: Intersection of Two Arrays II

## 🔗 Question Link

**Link:** [LeetCode 350 - Intersection of Two Arrays II](https://leetcode.com/problems/intersection-of-two-arrays-ii/?utm_source=chatgpt.com)

---

# 📝 Problem Summary

Given two integer arrays `nums1` and `nums2`, return their **intersection**.

* Each element should appear **as many times as it appears in both arrays**.
* Order of the output does **not** matter.

---

# 📌 Example 1

```text
nums1 = [1,2,2,1]
nums2 = [2,2]
```

Output

```text
[2,2]
```

Why?

```text
nums1 → two 2's
nums2 → two 2's

Common = two 2's
```

---

# 📌 Example 2

```text
nums1 = [4,9,5]
nums2 = [9,4,9,8,4]
```

Output

```text
[4,9]
```

---

# 💡 Intuition

After sorting both arrays,

* If both elements are equal → common element found.
* If left element is smaller → move left pointer.
* If right element is smaller → move right pointer.

Exactly like merging two sorted arrays.

---

# Why Sorting?

Without sorting

```text
2 1 4

3 2 1
```

No order.

After sorting

```text
1 2 4

1 2 3
```

Now we can compare both arrays efficiently.

---

# 📌 Algorithm

### Step 1

Sort both arrays.

```cpp
sort(nums1.begin(), nums1.end());
sort(nums2.begin(), nums2.end());
```



### Step 2

Create two pointers.

```cpp
int i = 0;
int j = 0;
```


### Step 3

Traverse both arrays.

```cpp
while(i < nums1.size() && j < nums2.size())
```


### Step 4

If equal

```cpp
ans.push_back(nums1[i]);
i++;
j++;
```

Move both pointers.


### Step 5

If

```text
nums1[i] < nums2[j]
```

Move

```cpp
i++;
```

because a smaller value cannot match a larger value later in the other sorted array.


### Step 6

Else

```cpp
j++;
```

---

#  Dry Run

Input

```text
nums1 = [4,9,5]

nums2 = [9,4,9,8,4]
```

After sorting

```text
nums1 = [4,5,9]

nums2 = [4,4,8,9,9]
```


### Initial

```text
i = 0
j = 0
```

```text
4 == 4
```

Answer

```text
[4]
```

Move both

```text
i = 1
j = 1
```


### Next

```text
5 > 4
```

Move

```text
j++
```


### Next

```text
5 < 8
```

Move

```text
i++
```


### Next

```text
9 > 8
```

Move

```text
j++
```


### Next

```text
9 == 9
```

Answer

```text
[4,9]
```

Done.

---

# 🎯 Pointer Movement Trick

```text
nums1[i] == nums2[j]

↓

Store Answer

↓

Move Both

-------------------

nums1[i] < nums2[j]

↓

Move i

-------------------

nums1[i] > nums2[j]

↓

Move j
```

---

## 📊 Time Complexity

Sorting

```text
O(n log n)
```

Sorting second array

```text
O(m log m)
```

Traversal

```text
O(n + m)
```

Overall

```text
O(n log n + m log m)
```


## 📦 Space Complexity

```text
O(1)
```

Ignoring the output vector.
