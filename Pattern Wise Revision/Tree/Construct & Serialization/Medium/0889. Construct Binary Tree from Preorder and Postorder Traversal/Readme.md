# 📝 LeetCode 889 – Construct Binary Tree from Preorder and Postorder Traversal

**Problem Link:**
[LeetCode 889 – Construct Binary Tree from Preorder and Postorder Traversal](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-postorder-traversal/?utm_source=chatgpt.com)

---

# 📌 Problem Kya Bol Raha Hai?

Humein do traversals diye hain:

```text
Preorder
Postorder
```

Aur humein un dono ki help se **Binary Tree construct** karna hai.

### Preorder

```text
Root → Left → Right
```

### Postorder

```text
Left → Right → Root
```

---

# Main Example

```text
Preorder  = [1,2,4,5,3,6,7]

Postorder = [4,5,2,6,7,3,1]
```

Possible tree:

```text
          1
        /   \
       2     3
      / \   / \
     4   5 6   7
```

---

#  Main Observation

Preorder ka **first element** hamesha current subtree ka **root** hota hai.

```text
Preorder

[1, 2, 4, 5, 3, 6, 7]
 ↑
Root
```

So:

```cpp
root = preorder[index];
```

---

#  Left Subtree Kaise Pata Chalega?

Root ke baad preorder mein jo element aata hai:

```text
preorder[index]
```

woh current root ka **left subtree ka root** hota hai.

Example:

```text
Preorder

1 2 4 5 3 6 7
  ↑
  Left Subtree Root
```

So:

```text
root = 1

next = 2
```

Ab humein pata karna hai ki `2` left subtree mein kitne nodes tak hai.

Iske liye **Postorder** use karenge.

---

#  Postorder Ka Important Rule

Postorder:

```text
Left → Right → Root
```

Example:

```text
4 5 2 6 7 3 1
```

Current root:

```text
1
```

Left subtree ka root:

```text
2
```

Postorder mein `2` ko find karo:

```text
4 5 2 | 6 7 3 | 1
    ↑
```

So:

```text
4 5 2
```

is left subtree.

And:

```text
6 7 3
```

is right subtree.

---

#  Core Trick

### Preorder tells us:

```text
WHO IS THE ROOT?
```

### Postorder tells us:

```text
WHERE DOES THE LEFT SUBTREE END?
```

Remember:

```text
Preorder  → Root
Postorder → Left subtree boundary
```

---

#  Your Code ka Main Idea

Tumhara code:

```cpp
Tree(pre, post, start, end, index)
```

mein:

```text
start
end
```

Postorder ke current subtree ka range represent kar rahe hain.

Aur

```text
index
```

Preorder mein current root ko point karta hai.

---

# 1️⃣ `findindex()` Function

```cpp
int findindex(vector<int>& post,
              int target,
              int start,
              int end){

    for(int i = start; i <= end; i++){

        if(post[i] == target)
            return i;
    }

    return -1;
}
```

### Iska kaam:

Postorder mein

```text
preorder[index]
```

ko search karna.

Example:

```text
postorder = [4,5,2,6,7,3,1]

target = 2
```

Result:

```text
index = 2
```



# 2️⃣ Recursive Function

```cpp
TreeNode* Tree(
    vector<int>& pre,
    vector<int>& post,
    int start,
    int end,
    int& index
)
```

Is function ka kaam:

> Current `postorder[start...end]` range se ek subtree construct karna.



# 3️⃣ Base Case

```cpp
if(start > end)
    return NULL;
```

Agar range invalid hai,

toh subtree empty hai.


# 4️⃣ Root Create

```cpp
TreeNode* root = new TreeNode(pre[index]);
```

Preorder ka current element root hoga.

Example:

```text
preorder = [1,2,4,5,3,6,7]

index = 0

pre[index] = 1
```

So:

```text
root = 1
```


# 5️⃣ Preorder Index Increase

```cpp
index++;
```

Ab next preorder element current subtree ke next node ko represent karega.

```text
index = 1

pre[index] = 2
```

# 6️⃣ Leaf Node Check

```cpp
if(start == end)
    return root;
```

Agar current postorder range mein sirf **one node** hai,

toh woh leaf node hai.

Example:

```text
start = 3
end = 3
```

Only one node.

So simply return.


# 7️⃣ Next Preorder Element

```cpp
pre[index]
```

Current root ke left subtree ka root hai.

Example:

```text
root = 1

pre[index] = 2
```

So:

```text
2 = Left Subtree Root
```


# 8️⃣ Postorder Mein Search

```cpp
int pos = findindex(
    post,
    pre[index],
    start,
    end
);
```

Suppose:

```text
post = [4,5,2,6,7,3,1]
```

and

```text
pre[index] = 2
```

Then:

```text
pos = 2
```

Visualization:

```text
4 5 2 | 6 7 3 | 1
    ↑
   pos
```

# 9️⃣ Left Subtree

```cpp
root->left =
    Tree(pre, post, start, pos, index);
```

Why?

Because Postorder:

```text
Left → Right → Root
```

`pos` is where the left subtree root occurs.

So left subtree:

```text
start → pos
```


# 🔟 Right Subtree

```cpp
root->right =
    Tree(pre, post, pos + 1, end - 1, index);
```

Why `end - 1`?

Because Postorder ka **last element current root hota hai**.

Example:

```text
4 5 2 | 6 7 3 | 1
                  ↑
                Root
```

So `1` ko right subtree mein include nahi karna.

Hence:

```text
right subtree = pos+1 → end-1
```

---

#  Complete Logic

```text
Preorder

↓

Current element = Root

↓

index++

↓

Next preorder element = Left Root

↓

Find it in Postorder

↓

Its position = Left subtree boundary

↓

Build Left

↓

Build Right

↓

Return Root
```

---

# Complete Dry Run

Input:

```text
Preorder:

[1,2,4,5,3,6,7]

Postorder:

[4,5,2,6,7,3,1]
```


## Step 1

Initial:

```text
index = 0

start = 0
end = 6
```

Create:

```text
root = preorder[0]

root = 1
```

Then:

```text
index = 1
```

Next preorder:

```text
pre[1] = 2
```

Find `2` in postorder:

```text
4 5 2 6 7 3 1
    ↑
   pos=2
```

So:

```text
Left  = [4,5,2]

Right = [6,7,3]
```

Tree so far:

```text
        1
       / \
      ?   ?
```


## Step 2 – Build Left

Call:

```cpp
Tree(pre, post, 0, 2, index)
```

Current:

```text
index = 1
```

Create:

```text
root = pre[1]

root = 2
```

Increment:

```text
index = 2
```

Next preorder:

```text
pre[2] = 4
```

Find `4`:

```text
4 5 2
↑
pos = 0
```

So:

```text
Left = [4]

Right = [5]
```

Tree:

```text
        1
       / \
      2   ?
     / \
    ?   ?
```



## Step 3 – Build Node 4

Call:

```cpp
Tree(pre, post, 0, 0, index)
```

Create:

```text
root = pre[2]

root = 4
```

Now:

```text
start == end
```

Therefore:

```text
4
```

is a leaf.

Return.

```text
        1
       / \
      2   ?
     / \
    4   ?
```



## Step 4 – Build Node 5

Now `index` is:

```text
index = 3
```

So:

```text
pre[index] = 5
```

Create:

```text
root = 5
```

Postorder range:

```text
[5]
```

Again:

```text
start == end
```

So `5` is leaf.

Return.

```text
        1
       / \
      2   ?
     / \
    4   5
```


## Step 5 – Build Right of 1

Now:

```text
index = 4
```

Preorder:

```text
[1,2,4,5,3,6,7]
         ↑
         3
```

So:

```text
root = 3
```

Postorder range:

```text
[6,7,3]
```

Next preorder:

```text
6
```

Find `6`:

```text
6 7 3
↑
pos
```

So:

```text
Left = [6]

Right = [7]
```


## Step 6

Create node:

```text
6
```

Single element:

```text
[6]
```

Leaf.

Return.


## Step 7

Create node:

```text
7
```

Single element:

```text
[7]
```

Leaf.

Return.


## Final Tree

```text
          1
        /   \
       2     3
      / \   / \
     4   5 6   7
```

---

# 📊 Traversal Check

### Preorder

```text
Root → Left → Right

1 2 4 5 3 6 7
```

Matches:

```text
[1,2,4,5,3,6,7]
```

### Postorder

```text
Left → Right → Root

4 5 2 6 7 3 1
```

Matches:

```text
[4,5,2,6,7,3,1]
```

✅ Tree is correct.
