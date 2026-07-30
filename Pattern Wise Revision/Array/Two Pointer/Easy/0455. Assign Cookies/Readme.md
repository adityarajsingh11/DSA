# 📝 LeetCode 455 – Assign Cookies

**Problem Link:**
[LeetCode 455 – Assign Cookies](https://leetcode.com/problems/assign-cookies/?utm_source=chatgpt.com)

---

# 📌 Problem Summary

There are:

* `g[i]` = greed factor of the **i-th child** (minimum cookie size required)
* `s[j]` = size of the **j-th cookie**

A child is satisfied if

```text id="t1tv9h"
cookie size >= greed factor
```

Each child can receive **only one cookie**.

Each cookie can be given to **only one child**.

Return the **maximum number of satisfied children**.

---

# Example 1

### Input

```text id="o0lh1k"
g = [1,2,3]

s = [1,1]
```

Children

```text id="hhnh39"
Child 1 needs 1

Child 2 needs 2

Child 3 needs 3
```

Cookies

```text id="7g3d9k"
1

1
```

Assignment

```text id="wxx2i4"
1 → Child(1) ✅

1 → Child(2) ❌
```

Output

```text id="f7zl5m"
1
```

---

# Example 2

### Input

```text id="3py7o8"
g = [1,2]

s = [1,2,3]
```

Assignment

```text id="0gthwk"
1 → Child(1)

2 → Child(2)
```

Output

```text id="yjlwmm"
2
```

---

# 💡 Key Observation

We should satisfy the **least greedy child first**.

Why?

Because a small cookie cannot satisfy a child with a larger greed factor.

Sorting both arrays makes matching easy.

---

#  Why Sorting?

Suppose

Children

```text id="bkpj97"
3 1 2
```

Cookies

```text id="0c0luw"
2 1
```

After sorting

Children

```text id="4c78g3"
1 2 3
```

Cookies

```text id="ewbj7x"
1 2
```

Now we can match from the smallest values.

---

# Intuition

Always give the **smallest cookie** that can satisfy the **least greedy child**.

This prevents wasting large cookies on children who could have been satisfied with smaller ones.

This greedy choice leaves larger cookies available for greedier children.

---

# Greedy Idea

Maintain two pointers:

```text id="0jlwmm"
i → Child

j → Cookie
```

### Case 1

If

```cpp id="0zjlwm"
s[j] >= g[i]
```

The cookie satisfies the child.

Assign it.

Move both pointers.

```text id="ks1zkw"
i++

j++
```

Satisfied children increase.


### Case 2

If

```cpp id="pnjlwm"
s[j] < g[i]
```

Cookie is too small.

It cannot satisfy this child or any greedier child.

Skip this cookie.

```text id="gw3zgc"
j++
```

---

# Algorithm

```text id="wyhcnc"
Sort children array

↓

Sort cookies array

↓

Take two pointers

i = child

j = cookie

↓

If cookie >= greed

Assign cookie

Move both pointers

↓

Else

Skip cookie

Move cookie pointer

↓

Repeat

↓

Return satisfied children
```

---

# Dry Run

### Input

```text id="jlwmkh"
g = [1,2,3]

s = [1,1,3]
```

After Sorting

```text id="wgo4vj"
Children

1 2 3

Cookies

1 1 3
```

| Child | Cookie | Cookie ≥ Greed? | Action      | Count |
| ----: | -----: | :-------------: | ----------- | ----: |
|     1 |      1 |        ✅        | Assign      |     1 |
|     2 |      1 |        ❌        | Skip Cookie |     1 |
|     2 |      3 |        ✅        | Assign      |     2 |

No cookies left.

Answer

```text id="7ok4a3"
2
```

---

# Visualization

```text id="ehnyh0"
Children

1   2   3
↑

Cookies

1   1   3
↑
```

↓

Cookie fits

```text id="67nlru"
✔ Assign

Move Both
```

↓

```text id="zv4g6v"
Children

1   2   3
    ↑

Cookies

1   1   3
    ↑
```

↓

Cookie too small

```text id="xubqxu"
Skip Cookie

Move Cookie Pointer
```

↓

```text id="sjlwmr"
Children

1   2   3
    ↑

Cookies

1   1   3
        ↑
```

↓

Assign

```text id="v5s63n"
✔
```

Answer

```text id="hfjlwm"
2
```

---

---

# Why Return `i`?

Every time a child is satisfied,

```cpp
i++;
```

At the end,

```text id="wrjlwm"
i = Number of satisfied children
```

So,

```cpp
return i;
```

---

# Complexity

Sorting

```text id="13jlwm"
O(N log N + M log M)
```

Two Pointer Traversal

```text id="fdfjlwm"
O(N + M)
```

Overall

```text id="rjlwm1"
Time  : O(N log N + M log M)

Space : O(1)
```
