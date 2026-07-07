# 📘 LeetCode 257: Binary Tree Paths

## 🔗 Question Link

**Link:** [LeetCode 257 - Binary Tree Paths](https://leetcode.com/problems/binary-tree-paths/?utm_source=chatgpt.com)

---

# 📝 Problem Summary 

Given the root of a binary tree, return **all root-to-leaf paths**.

Each path should be represented as a string.

Format:

```text
1->2->5
```

---

# 🌳 Example

```text
        1
       / \
      2   3
       \
        5
```

Output

```text
[
 "1->2->5",
 "1->3"
]
```

---

# 💡 Intuition

Start from the root.

At every node

* Add current node value to path.
* If it is a leaf node, save the path.
* Otherwise continue exploring left and right.

---

# 📌 Algorithm

### Step 1

Start DFS from root.

```cpp
dfs(root,"",ans);
```


### Step 2

Append current node value.

```cpp
path += to_string(root->val);
```


### Step 3

If leaf node

```cpp
if(root->left==NULL && root->right==NULL)
```

Store the path.


### Step 4

Otherwise

Append

```text
->
```

and recursively visit

```cpp
Left

Right
```

---

# 🌳 Dry Run

Tree

```text
        1
       / \
      2   3
       \
        5
```


## Call

```text
dfs(1,"")
```

Current Path

```text
1
```

Not a leaf.

Append

```text
1->
```


### Go Left

```text
dfs(2,"1->")
```

Current Path

```text
1->2
```

Not leaf.

Append

```text
1->2->
```

### Go Right

```text
dfs(5,"1->2->")
```

Current Path

```text
1->2->5
```

Leaf Node ✅

Store

```text
ans

1->2->5
```

Return.


### Go Right from Root

```text
dfs(3,"1->")
```

Current Path

```text
1->3
```

Leaf Node ✅

Store

```text
ans

1->2->5

1->3
```


#### Final Answer

```text
[
"1->2->5",
"1->3"
]
```

---

# 🎯 Why Pass `path` by Value?

Function

```cpp
void dfs(TreeNode* root, string path, vector<string>& ans)
```

Notice

```cpp
string path
```

is passed **by value**.

That means every recursive call gets its **own copy** of the path.

Example

```text
Root

Path = "1"

      / \
```

Left Call

```text
1->2
```

Right Call

```text
1->3
```

The left path never changes the right path.

So **no manual backtracking is required**.

---

# ⏱️ Time Complexity

Each node is visited once.

```text
O(N)
```

Building the output strings also contributes work proportional to the total length of all returned paths. A common way to express the total complexity is:

```text
O(N + total length of all output strings)
```

---

# 📦 Space Complexity

### Recursive Stack

```text
O(H)
```

where

```text
H = Height of Tree
```

Worst Case

```text
O(N)
```

Balanced Tree

```text
O(log N)
```

Output storage is additional and depends on the number and length of the paths.
