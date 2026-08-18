# 📝 GFG - Common Nodes in Two BSTs

### 🔗 GFG — Common Nodes in Two BSTs

[GFG — Common Nodes in Two BSTs](https://www.geeksforgeeks.org/problems/common-nodes-in-two-bsts/1?utm_source=chatgpt.com)

---

# Problem Statement

Given two **Binary Search Trees**, find all the nodes that are present in **both BSTs**.

The answer should be in **sorted order**.

### Example

BST 1:

```text
        5
       / \
      3   7
     / \   \
    2   4   8
```

BST 2:

```text
        7
       / \
      4   9
     / \
    2   6
```

Common nodes:

```text
2, 4, 7
```

---

# Main Observation

BST ka **inorder traversal** always gives sorted order.

```text
BST
 ↓
Inorder
 ↓
Sorted Array
```

So we have two main approaches.

### Method 1

```text
BST 1 → Inorder → Sorted Array A
BST 2 → Inorder → Sorted Array B
                    ↓
                Two Pointer
```

### Method 2 ⭐

Don't store complete arrays.

Instead:

```text
BST 1 → Stack
BST 2 → Stack
       ↓
Simultaneous Inorder Traversal
       ↓
Compare top elements
```

Method 2 is **space optimized**.

---

# METHOD 1 — Inorder + Two Pointer

## Code

```cpp
void inorder(Node* root, vector<int>& arr) {

    if(!root)
        return;

    inorder(root->left, arr);

    arr.push_back(root->data);

    inorder(root->right, arr);
}

vector<int> findCommon(Node* r1, Node* r2) {

    vector<int> a, b;

    inorder(r1, a);
    inorder(r2, b);

    vector<int> ans;

    int i = 0;
    int j = 0;

    while(i < a.size() && j < b.size()) {

        if(a[i] < b[j]) {
            i++;
        }

        else if(a[i] > b[j]) {
            j++;
        }

        else {
            ans.push_back(a[i]);
            i++;
            j++;
        }
    }

    return ans;
}
```

---

#  Method 1 — How It Works

Suppose:

```text
A = [2, 3, 5, 7, 9]
B = [1, 3, 5, 8, 9]
```

Use:

```text
i → A
j → B
```

### Compare:

```text
2 vs 1
```

Since:

```text
2 > 1
```

`1` cannot occur later in A because A is sorted.

So:

```text
j++
```

Then:

```text
2 vs 3
```

```text
2 < 3
```

So:

```text
i++
```

Eventually:

```text
3 == 3 → answer
5 == 5 → answer
9 == 9 → answer
```

Final:

```text
[3, 5, 9]
```

---

# METHOD 2 ⭐ — Two Stacks

This is the important one.

### Main Idea

We want to perform **inorder traversal of both BSTs simultaneously**.

Normally inorder is:

```text
LEFT → ROOT → RIGHT
```

Instead of storing the entire inorder traversal in arrays, we use stacks.

Each stack stores the path to the **next smallest node**.

```text
BST 1 → stack s1
BST 2 → stack s2
```

Then:

```text
s1.top() = next smallest element of BST 1
s2.top() = next smallest element of BST 2
```

We compare them.

---

#  Why Stack?

Suppose:

```text
        5
       / \
      3   7
     / \
    2   4
```

To get the smallest element using inorder, we go:

```text
5 → 3 → 2
```

So we push:

```text
5
3
2
```

Stack:

```text
   TOP
    ↓
   2
   3
   5
```

Now:

```text
stack.top() = 2
```

which is the smallest element.

After processing `2`, we need to process its right subtree.

That's exactly how the stack simulates inorder traversal.

---

# Initial Stack Building

Your code:

```cpp
while(r1) {
    s1.push(r1);
    r1 = r1->left;
}
```

This means:

> Keep going left and push every node.

Similarly:

```cpp
while(r2) {
    s2.push(r2);
    r2 = r2->left;
}
```

For example:

```text
BST 1:

        5
       / \
      3   7
     /
    2
```

Stack becomes:

```text
TOP
 ↓
2
3
5
```

---

# The Main Comparison

```cpp
if(s1.top()->data == s2.top()->data)
```

If equal:

```text
Common node found
```

So:

```cpp
ans.push_back(s1.top()->data);
```

Then we move forward in **both inorder traversals**.

# Case 1 — Values Equal

Suppose:

```text
s1.top() = 4
s2.top() = 4
```

Then:

```text
4 is common
```

So:

```cpp
ans.push_back(4);
```

Then:

```cpp
r1 = s1.top()->right;
s1.pop();

r2 = s2.top()->right;
s2.pop();
```

Why right?

Because inorder is:

```text
LEFT → ROOT → RIGHT
```

We've processed the current node, so next we need its **right subtree**.

# Case 2 — `s1.top() > s2.top()`

Suppose:

```text
s1.top() = 7
s2.top() = 5
```

Since both represent sorted inorder sequences:

```text
BST1: 7...
BST2: 5...
```

`5` cannot possibly appear later in BST2 if we've reached `5`.

So we need to move BST2 forward.

Therefore:

```cpp
r2 = s2.top()->right;
s2.pop();
```

We don't move `s1`.

###  Rule

```text
s1 > s2
    ↓
Move s2
```

# Case 3 — `s1.top() < s2.top()`

Suppose:

```text
s1.top() = 3
s2.top() = 5
```

Then `3` cannot appear later in BST1 because we're already at `3`.

So move BST1 forward:

```cpp
r1 = s1.top()->right;
s1.pop();
```

### Rule

```text
s1 < s2
    ↓
Move s1
```

---

# Why Do We Again Go Left?

After popping a node:

```cpp
r1 = s1.top()->right;
s1.pop();
```

we have entered its right subtree.

But inorder says:

```text
LEFT → ROOT → RIGHT
```

So before processing anything in that right subtree, we must go as far **left as possible**.

That's why we again do:

```cpp
while(r1) {
    s1.push(r1);
    r1 = r1->left;
}
```

Same for `r2`.

---

# ⭐ Complete Dry Run of Method 2

Let's take:

### BST 1

```text
             5
           /   \
          3     7
         / \     \
        2   4     8
```

Inorder:

```text
2 3 4 5 7 8
```

### BST 2

```text
             6
           /   \
          3     8
         / \   /
        2   5 7
```

Inorder:

```text
2 3 5 6 7 8
```

Common:

```text
2 3 7 8
```

## Initial Stack `s1`

BST1:

```text
        5
       /
      3
     /
    2
```

Push:

```text
5
3
2
```

Stack:

```text
TOP
 ↓
2
3
5
```

Therefore:

```text
s1.top() = 2
```

## Initial Stack `s2`

BST2:

```text
        6
       /
      3
     /
    2
```

Push:

```text
6
3
2
```

Stack:

```text
TOP
 ↓
2
3
6
```

Therefore:

```text
s2.top() = 2
```

## Iteration 1 ⭐

Compare:

```text
s1.top() = 2
s2.top() = 2
```

Equal.

So:

```text
2 = common
```

Answer:

```text
[2]
```

Pop both `2`.

Now:

```text
r1 = 2->right
r2 = 2->right
```

Both are `NULL`.

Stacks:

```text
s1:
TOP
 ↓
3
5
```

```text
s2:
TOP
 ↓
3
6
```


## Iteration 2

Compare:

```text
3 vs 3
```

Equal.

Add:

```text
ans = [2, 3]
```

Pop both `3`.

Now:

### BST1

Node `3` has right child `4`.

```text
r1 = 4
```

Push left path:

```text
4
```

### BST2

Node `3` has right child `5`.

```text
r2 = 5
```

Push:

```text
5
```

Stacks:

```text
s1:
TOP
 ↓
4
5
```

```text
s2:
TOP
 ↓
5
6
```



## Iteration 3

Compare:

```text
4 vs 5
```

```text
4 < 5
```

So `4` cannot be common later in BST1.

Move BST1.

```cpp
r1 = s1.top()->right;
s1.pop();
```

`4` has no right child:

```text
r1 = NULL
```

Stack:

```text
s1:
TOP
 ↓
5
```

`s2` remains:

```text
s2:
TOP
 ↓
5
6
```


##  Iteration 4

Compare:

```text
5 vs 5
```

Equal.

Add:

```text
ans = [2, 3, 5]
```

But wait — our expected common elements were `[2,3,7,8]`.

This means **5 is actually also common in the chosen BST2**. So the correct common result for these trees is:

```text
[2, 3, 5, 7, 8]
```

This is a useful reminder: always derive the answer from the actual trees rather than from a pre-written expectation.

Now continue.


## After Processing 5

BST1 node `5` has right child `7`.

So:

```text
r1 = 7
```

Push:

```text
7
```

Then `7` has no left child.

Stack:

```text
s1:
TOP
 ↓
7
```

BST2 node `5` has no right child.

So:

```text
r2 = NULL
```

After popping `5`:

```text
s2:
TOP
 ↓
6
```


## Iteration 5

Compare:

```text
7 vs 6
```

Here:

```text
s1 > s2
```

So move BST2.

```cpp
r2 = s2.top()->right;
s2.pop();
```

Node `6` has right child `8`.

So:

```text
r2 = 8
```

Now push its left path.

BST2:

```text
        8
       /
      7
```

Push:

```text
8
7
```

So:

```text
s2.top() = 7
```

BST1 remains:

```text
s1.top() = 7
```


## Iteration 6

Compare:

```text
7 vs 7
```

Equal.

Add:

```text
ans = [2, 3, 5, 7]
```

Pop both.

Now:

### BST1

Node `7` has right child `8`.

```text
r1 = 8
```

Push:

```text
8
```

### BST2

Node `7` has no right child:

```text
r2 = NULL
```

But because BST2's `7` was the left child of `8`, after popping `7`, the stack still contains:

```text
8
```

So:

```text
s2.top() = 8
```


## Iteration 7

Compare:

```text
8 vs 8
```

Equal.

Add:

```text
ans = [2, 3, 5, 7, 8]
```

Pop both.

Now both stacks become empty.

Loop ends.

### Final Answer

```text
[2, 3, 5, 7, 8]
```

---

# Dry Run Table ⭐

| Step | `s1.top()` | `s2.top()` | Action            | Answer        |
| ---: | ---------: | ---------: | ----------------- | ------------- |
|    1 |          2 |          2 | Equal → both move | `[2]`         |
|    2 |          3 |          3 | Equal → both move | `[2,3]`       |
|    3 |          4 |          5 | `4 < 5` → move s1 | `[2,3]`       |
|    4 |          5 |          5 | Equal → both move | `[2,3,5]`     |
|    5 |          7 |          6 | `7 > 6` → move s2 | `[2,3,5]`     |
|    6 |          7 |          7 | Equal → both move | `[2,3,5,7]`   |
|    7 |          8 |          8 | Equal → both move | `[2,3,5,7,8]` |

---

# ⭐ The Most Important Concept of Method 2

Think of:

```text
s1.top()
```

as:

> **Next smallest unprocessed node of BST 1**

and:

```text
s2.top()
```

as:

> **Next smallest unprocessed node of BST 2**

Then simply compare:

```text
s1.top() < s2.top()
        ↓
     Move s1
```

```text
s1.top() > s2.top()
        ↓
     Move s2
```

```text
s1.top() == s2.top()
        ↓
    Common node
        ↓
    Move both
```

That's the entire algorithm. ⭐

---

# Why This Works

Because both stacks are producing nodes in **inorder**, and BST inorder is sorted.

So conceptually we're doing:

```text
BST 1 inorder:
2 → 3 → 4 → 5 → 7 → 8

BST 2 inorder:
2 → 3 → 5 → 6 → 7 → 8
```

The stack method is simply doing this **without storing these arrays**.

It's basically:

```text
Two sorted arrays
       ↓
Two pointers
```

but instead of arrays:

```text
Two BSTs
   ↓
Two inorder stacks
```

---

# Method 1 vs Method 2

|                         | Method 1          | Method 2               |
| ----------------------- | ----------------- | ---------------------- |
| Inorder                 | Stored in vectors | Generated using stacks |
| Comparison              | Two pointers      | Two stack tops         |
| Time                    | `O(N + M)`        | `O(N + M)`             |
| Extra traversal storage | `O(N + M)`        | `O(H1 + H2)`           |
| Output                  | `O(K)`            | `O(K)`                 |
| Space optimized         | ❌                 | ✅                      |

Here:

* `N` = nodes in BST 1
* `M` = nodes in BST 2
* `H1`, `H2` = heights
* `K` = number of common nodes

---

# Method 2 Complexity

### Time

Each node is:

* pushed onto a stack at most once
* popped at most once

Therefore:

```text
O(N + M)
```

### Auxiliary Space

At any time, stacks contain paths through the trees:

```text
O(H1 + H2)
```

For balanced BSTs:

```text
O(log N + log M)
```

For skewed BSTs:

```text
O(N + M)
```

### Output

If there are `K` common nodes:

```text
O(K)
```

### Final:

```text
Time  = O(N + M)
Space = O(H1 + H2)
Output = O(K)
```

---

# Method 1 Complexity

In Method 1:

```cpp
inorder(r1, a);
inorder(r2, b);
```

we store all nodes.

Therefore:

```text
Time  = O(N + M)
Space = O(N + M)
Output = O(K)
```

The two-pointer comparison itself is:

```text
O(N + M)
```

---

# 29. Why Method 2 Is Better?

Method 1:

```text
BST
 ↓
Complete inorder
 ↓
Array
```

Suppose BST has:

```text
1,000,000 nodes
```

We store all one million values.

Method 2:

```text
BST
 ↓
Stack only stores current path
```

For a balanced tree, stack size is approximately:

```text
O(log N)
```

So Method 2 is **space optimized**.

