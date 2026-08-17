# 📝 Check Preorder of BST — GFG

### 🔗 GFG — Check for BST

[GFG — Check Preorder of BST](https://www.geeksforgeeks.org/problems/preorder-of-a-bst/1?utm_source=chatgpt.com)

---

# Problem Statement

Given an array `arr` representing a **preorder traversal**, check whether this preorder sequence can represent a valid **Binary Search Tree (BST)**.

### Preorder

```text
Root → Left → Right
```

For a BST:

```text
Left < Root < Right
```

We need to return:

```text
true  → if preorder can represent a BST
false → otherwise
```

---

# Example

### Valid

```text
arr = [8, 5, 1, 7, 10, 12]
```

Can construct:

```text
          8
        /   \
       5     10
      / \      \
     1   7      12
```

So:

```text
Answer = true
```


### Invalid

```text
arr = [8, 5, 1, 10, 7]
```

Why invalid?

After:

```text
8 → 5 → 1 → 10
```

`10` is in the **right subtree of 8**.

Therefore, any node coming after `10` in that subtree cannot be smaller than `8`.

But:

```text
7 < 8
```

So `7` cannot be placed correctly.

```text
Answer = false
```

---

# Main Observation

This problem is basically the **opposite of Construct BST from Preorder**.

In the previous problem, we had:

```text
Preorder
 ↓
Construct BST
```

Here:

```text
Preorder
 ↓
Check whether construction is possible
```

The main idea is:

> Every preorder element must belong to a valid `(lower, upper)` range.

---

# Method 1 — Recursive Range Method

##  Your Code

```cpp
void BST(vector<int> &arr,
         int &index,
         int lower,
         int upper,
         int N) {

    if(index == N ||
       arr[index] < lower ||
       arr[index] > upper) {
        return;
    }

    int value = arr[index++];

    BST(arr, index, lower, value, N);

    BST(arr, index, value, upper, N);
}

bool canRepresentBST(vector<int> &arr) {

    int N = arr.size();

    int index = 0;

    BST(arr, index, INT_MIN, INT_MAX, N);

    return index == N;
}
```

---

#  How Method 1 Works

Initially:

```text
index = 0
lower = INT_MIN
upper = INT_MAX
```

So the first element can be anything.

Suppose:

```text
arr = [8, 5, 1, 7, 10, 12]
```

First:

```text
8
```

is valid.

So `8` becomes root.

Now:

```text
Left subtree:
(-∞, 8)

Right subtree:
(8, +∞)
```

Then recursively check every element.

# Most Important Line

```cpp
return index == N;
```

This is very important.

Suppose:

```text
arr = [8, 5, 1, 10, 7]
```

The recursion may successfully process:

```text
8, 5, 1, 10
```

but `7` cannot fit anywhere.

So:

```text
index = 4
N = 5
```

Therefore:

```cpp
index == N
```

is:

```text
false
```

Hence the preorder is invalid.

### Meaning

> **If every element was successfully placed/consumed, `index` will reach `N`.**

---

# Method 1 Dry Run

For:

```text
arr = [8, 5, 1, 7, 10, 12]
```

### Start

```text
index = 0
range = (-∞, +∞)
```

### `8`

Valid:

```text
8 ∈ (-∞, +∞)
```

Consume:

```text
index = 1
```

Create ranges:

```text
Left  = (-∞, 8)
Right = (8, +∞)
```

### `5`

Valid in left:

```text
5 ∈ (-∞, 8)
```

### `1`

Valid:

```text
1 ∈ (-∞, 5)
```

### `7`

Not valid in left of `1`:

```text
7 > 1
```

But it is valid in:

```text
(5, 8)
```

So it becomes right child of `5`.

### `10`

Valid in:

```text
(8, +∞)
```

### `12`

Valid in:

```text
(10, +∞)
```

Finally:

```text
index = 6
N = 6
```

Therefore:

```text
index == N
true
```

### Answer:

```text
true
```

---

# Method 2 — Stack + Bounds

This is the more interesting method. ⭐

Your code:

```cpp
bool canRepresentBST(vector<int> &arr) {

    int N = arr.size();

    stack<int> lower;
    stack<int> upper;

    lower.push(INT_MIN);
    upper.push(INT_MAX);

    int left, right;

    for(int i = 0; i < N; i++) {

        if(arr[i] < lower.top())
            return 0;

        while(arr[i] > upper.top()) {
            upper.pop();
            lower.pop();
        }

        left = lower.top();
        right = upper.top();

        // Right side
        lower.push(arr[i]);
        upper.push(right);

        // Left side
        lower.push(left);
        upper.push(arr[i]);
    }

    return 1;
}
```

---

#  What Are `lower` and `upper` Stacks?

This is the main concept.

We need to remember:

> **What range is allowed for each future node?**

Instead of recursion storing ranges, we store them in two stacks:

```text
lower stack → lower bounds
upper stack → upper bounds
```

Each pair represents:

```text
(lower, upper)
```

for a possible subtree.

---

# Initial State

Initially no restriction:

```text
lower = [INT_MIN]
upper = [INT_MAX]
```

So:

```text
Current allowed range:

(INT_MIN, INT_MAX)
```

---

# Why Do We Need a Stack?

Consider:

```text
        8
       /
      5
       \
        7
```

When we go from `8` to `5`, we need to remember:

```text
5 belongs to (-∞, 8)
```

Then when we go to `7`, its range is:

```text
(5, 8)
```

The `8` upper bound comes from the ancestor.

The stack helps us remember these bounds while moving through preorder.

---

# Most Important Part of Method 2

This loop:

```cpp
while(arr[i] > upper.top()) {
    upper.pop();
    lower.pop();
}
```

This is the part that usually causes confusion.

It means:

> **The current value is too large for the current subtree, so we move back to an ancestor until we find a range where the current value can belong.**

Think of it as:

```text
Current subtree
      ↓
value doesn't fit
      ↓
go back to parent/ancestor
      ↓
try its range
```

---

# Why Do We Pop Both?

We have two parallel stacks:

```text
lower[i] ↔ upper[i]
```

Together they represent one range:

```text
(lower[i], upper[i])
```

So if we remove one range:

```cpp
upper.pop();
lower.pop();
```

we must remove **both**.

---

# Method 2 — Proper Dry Run

Let's use:

```text
arr = [8, 5, 1, 7, 10, 12]
```

We'll track everything.


## Initial

```text
lower = [INT_MIN]
upper = [INT_MAX]
```

Current range:

```text
(-∞, +∞)
```


# Step 1 — `8`

Current:

```text
arr[i] = 8
```

Check:

```cpp
if(arr[i] < lower.top())
```

```text
8 < -∞ → false
```

Now:

```cpp
while(8 > INT_MAX)
```

False.

Take:

```cpp
left = lower.top();
right = upper.top();
```

So:

```text
left  = INT_MIN
right = INT_MAX
```

Now push **right subtree range**:

```cpp
lower.push(8);
upper.push(INT_MAX);
```

Then push **left subtree range**:

```cpp
lower.push(INT_MIN);
upper.push(8);
```

Stacks:

```text
lower = [INT_MIN, 8, INT_MIN]
upper = [INT_MAX, INT_MAX, 8]
```

The top represents:

```text
(INT_MIN, 8)
```

That's the range for the **left subtree of 8**.


# Step 2 — `5`

Current:

```text
arr[i] = 5
```

Top range:

```text
(INT_MIN, 8)
```

Check:

```text
5 < INT_MIN → false
```

Then:

```text
5 > 8 → false
```

So `5` fits.

Current range:

```text
(-∞, 8)
```

Save:

```text
left  = INT_MIN
right = 8
```

Push right range:

```text
(5, 8)
```

Push left range:

```text
(-∞, 5)
```

Stacks conceptually:

```text
(-∞, +∞)
(8, +∞)
(-∞, 8)
(5, 8)
(-∞, 5)   ← TOP
```

Current next subtree is:

```text
(-∞, 5)
```

# Step 3 — `1`

Current:

```text
arr[i] = 1
```

Top range:

```text
(-∞, 5)
```

`1` fits.

So push its possible ranges:

```text
Right of 1:
(1, 5)

Left of 1:
(-∞, 1)
```

Top becomes:

```text
(-∞, 1)
```


# Step 4 — `7` ⭐

Now:

```text
arr[i] = 7
```

Current top range:

```text
(-∞, 1)
```

Does `7` fit?

```text
7 > 1
```

No.

So:

```cpp
while(7 > upper.top())
```

is true.

Pop:

```text
(-∞, 1)
```

Now top range becomes:

```text
(1, 5)
```

Check:

```text
7 > 5
```

Still true.

Pop again.

Now top range:

```text
(-∞, 5)
```

Check:

```text
7 > 5
```

Still true.

Pop again.

Now top range:

```text
(5, 8)
```

Check:

```text
7 > 8
```

False.

🎯 We found the correct range:

```text
5 < 7 < 8
```

Therefore `7` can be the **right child of 5**.

This is exactly what we wanted.



## What Just Happened?

This is the heart of the stack method.

We had:

```text
8
└── 5
    └── 1
```

Now `7` comes.

Obviously:

```text
7 cannot be inside left subtree of 1
```

So we move back:

```text
1 → 5
```

At `5`:

```text
7 > 5
```

and it is still below `8`:

```text
7 < 8
```

Therefore:

```text
7 belongs to right subtree of 5.
```

### 🧠 This is exactly what the `while` loop does.


## After Processing `7`

Current valid range:

```text
(5, 8)
```

So:

```cpp
left = 5;
right = 8;
```

Push:

```text
Right of 7 → (7, 8)
Left of 7  → (5, 7)
```

Top becomes:

```text
(5, 7)
```


# Step 5 — `10` ⭐

Current:

```text
arr[i] = 10
```

Top range:

```text
(5, 7)
```

`10 > 7`.

So pop.

Next range:

```text
(7, 8)
```

Again:

```text
10 > 8
```

Pop.

Next range:

```text
(5, 8)
```

Again:

```text
10 > 8
```

Pop.

Eventually we reach:

```text
(8, +∞)
```

Now:

```text
8 < 10 < +∞
```

✅ Valid.

So `10` belongs to the:

```text
Right subtree of 8
```

# Step 6 — `12`

After processing `10`, its right subtree range becomes:

```text
(10, +∞)
```

Current:

```text
12
```

Check:

```text
10 < 12 < +∞
```

✅ Valid.

So `12` becomes part of the right subtree of `10`.

---

# Method 2 Dry Run Summary

For:

```text
[8, 5, 1, 7, 10, 12]
```

| Current | Current Range | What Happens |
| ------: | ------------- | ------------ |
|       8 | `(-∞, +∞)`    | Root         |
|       5 | `(-∞, 8)`     | Left of 8    |
|       1 | `(-∞, 5)`     | Left of 5    |
|       7 | `(-∞, 1)` ❌   | Pop          |
|       7 | `(1, 5)` ❌    | Pop          |
|       7 | `(-∞, 5)` ❌   | Pop          |
|       7 | `(5, 8)` ✅    | Right of 5   |
|      10 | `(5, 7)` ❌    | Pop          |
|      10 | `(7, 8)` ❌    | Pop          |
|      10 | `(5, 8)` ❌    | Pop          |
|      10 | `(8, +∞)` ✅   | Right of 8   |
|      12 | `(10, +∞)` ✅  | Right of 10  |

So the preorder is valid.

---

# Now Let's Understand an Invalid Example

Consider:

```text
arr = [8, 5, 1, 10, 7]
```

Process:

```text
8 → 5 → 1 → 10
```

When `10` arrives, it eventually finds:

```text
(8, +∞)
```

So `10` belongs to the right subtree of `8`.

Now:

```text
7
```

comes.

But after moving back, its allowed range has a lower bound of:

```text
8
```

because we are already in the right subtree of `8`.

So:

```text
7 < 8
```

This violates:

```cpp
if(arr[i] < lower.top())
    return 0;
```

Therefore:

```text
false
```

---

# Why `arr[i] < lower.top()` Is Different From `arr[i] > upper.top()`

This is an important distinction.

### If value is TOO SMALL:

```cpp
if(arr[i] < lower.top())
    return 0;
```

This means:

> We have already moved into a right subtree, so the value must be greater than some ancestor.

We cannot pop our way out of that lower bound.

Therefore:

```text
INVALID BST
```


### If value is TOO LARGE:

```cpp
while(arr[i] > upper.top())
```

We can potentially move back to an ancestor and find a larger upper bound.

So:

```text
Too large → POP / go back
Too small → INVALID
```

### Very Important Trick

> **Too large → search for an ancestor.**
> **Too small → violation → false.**

---

# What Do These Pushes Mean?

This part:

```cpp
// Right side
lower.push(arr[i]);
upper.push(right);

// Left side
lower.push(left);
upper.push(arr[i]);
```

Suppose current node is:

```text
value = 8
```

and current range is:

```text
(left, right)
```

Its children can have:

### Right subtree

```text
(8, right)
```

So:

```cpp
lower.push(8);
upper.push(right);
```

### Left subtree

```text
(left, 8)
```

So:

```cpp
lower.push(left);
upper.push(8);
```

---

# Why Is Left Range Pushed Last?

Because stack follows **LIFO**:

```text
Last In → First Out
```

We want to process:

```text
Left first
```

because preorder is:

```text
Root → Left → Right
```

So we push:

```text
Right first
Left second
```

Then:

```text
Left comes out first
```

###  Very Important

```text
Push:
RIGHT
LEFT

Pop:
LEFT
RIGHT
```

This matches preorder.

---

# Visual Understanding of the Stack

For:

```text
        8
       / \
      5   10
     / \
    1   7
```

When processing `8`:

```text
             TOP
              ↓
       (-∞, 8)    ← Left
       (8, +∞)    ← Right
       (-∞,+∞)
```

Because left was pushed last, it is on top.

Then `5` creates:

```text
             TOP
              ↓
       (-∞, 5)    ← Left of 5
       (5, 8)     ← Right of 5
       (-∞, 8)
       (8, +∞)
       (-∞,+∞)
```

So preorder naturally follows:

```text
8 → 5 → 1 → 7 → 10
```

---

# Method 1 vs Method 2

|                      | Method 1           | Method 2       |
| -------------------- | ------------------ | -------------- |
| Approach             | Recursion + bounds | Stack + bounds |
| Traversal            | Recursive          | Iterative      |
| Main idea            | Valid range        | Valid range    |
| Extra space          | `O(N)` worst       | `O(N)`         |
| Time                 | `O(N)`             | `O(N)`         |
| Easier to understand | ✅                  | ⚠️             |
| Avoids recursion     | ❌                  | ✅              |

### Both use the same fundamental idea:

```text
Preorder
 ↓
Maintain valid range
 ↓
Check every element
```

---

# Complexity

## Method 1

Each element is processed once.

```text
Time = O(N)
```

Recursion stack:

```text
Space = O(H)
```

Worst case:

```text
O(N)
```


## Method 2

Each element is pushed/popped a bounded number of times.

```text
Time = O(N)
```

Two stacks can contain up to `O(N)` ranges:

```text
Space = O(N)
```

### Final:

```text
Method 1:
Time  = O(N)
Space = O(H)

Method 2:
Time  = O(N)
Space = O(N)
```
