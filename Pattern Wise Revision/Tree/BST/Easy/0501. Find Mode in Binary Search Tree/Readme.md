# 📝 LeetCode 501 — Find Mode in Binary Search Tree

[LeetCode 501 – Find Mode in Binary Search Tree](https://leetcode.com/problems/find-mode-in-binary-search-tree/?utm_source=chatgpt.com)

# Problem Statement

You are given the root of a **Binary Search Tree (BST)**.

You have to find the value(s) that appear **most frequently** in the tree.

These most frequently occurring values are called the **modes**.

### Important

There can be:

* **One mode**
* **Multiple modes**

Example:

```text
[1, 2, 2, 3, 3]
```

Frequencies:

```text
1 → 1 time
2 → 2 times
3 → 2 times
```

Therefore:

```text
Answer = [2, 3]
```

---

# Main Observation

Since it is a **BST**, inorder traversal gives values in **sorted order**.

```text
BST
 ↓
Inorder
 ↓
Sorted Array
```

Example:

```text
        2
       / \
      1   2
           \
            3
```

Inorder:

```text
1 → 2 → 2 → 3
```

Because equal values are together, we can count **consecutive duplicates**.

---

# Approach We Are Using

You wanted the easy **array-based approach**.

We will use:

### Step 1

Perform inorder traversal.

```cpp
vector<int> arr;
```

### Step 2

Count consecutive equal values.

```cpp
int count = 1;
```

### Step 3

Maintain maximum frequency.

```cpp
int maxCount = 0;
```

### Step 4

Store all values having maximum frequency.

```cpp
vector<int> ans;
```

---

# 5. Inorder Function

```cpp
void inorder(TreeNode* root, vector<int>& arr) {

    if(root == NULL)
        return;

    inorder(root->left, arr);

    arr.push_back(root->val);

    inorder(root->right, arr);
}
```

Because:

```text
Inorder = Left → Root → Right
```

and BST gives:

```text
Inorder = Sorted Order
```

---

# 6. Main Code

```cpp
class Solution {
public:

    void inorder(TreeNode* root, vector<int>& arr) {

        if(root == NULL)
            return;

        inorder(root->left, arr);

        arr.push_back(root->val);

        inorder(root->right, arr);
    }

    vector<int> findMode(TreeNode* root) {

        vector<int> arr;

        // Step 1: Inorder
        inorder(root, arr);

        int count = 1;
        int maxCount = 0;

        vector<int> ans;

        // Step 2: Count frequencies
        for(int i = 1; i <= arr.size(); i++) {

            if(i < arr.size() && arr[i] == arr[i-1]) {

                count++;
            }
            else {

                if(count > maxCount) {

                    maxCount = count;

                    ans.clear();
                    ans.push_back(arr[i-1]);
                }

                else if(count == maxCount) {

                    ans.push_back(arr[i-1]);
                }

                count = 1;
            }
        }

        return ans;
    }
};
```

---

# Understanding `count`

Suppose:

```text
arr = [1, 2, 2, 2, 3]
```

We need to count consecutive equal values.

Start:

```cpp
int count = 1;
```

Why `1`?

Because the first element is already present once.

---

# When current == previous

```cpp
if(arr[i] == arr[i-1])
    count++;
```

Example:

```text
2 == 2
```

Therefore:

```text
count = 2
```

Next:

```text
2 == 2
```

Therefore:

```text
count = 3
```

So:

```text
2 → appears 3 times
```

---

# Understanding `maxCount`

We maintain:

```cpp
int maxCount = 0;
```

Suppose:

```text
1 → 1 time
2 → 3 times
3 → 2 times
```

Then:

```text
maxCount = 3
```

This tells us:

> The maximum frequency of any value is 3.

---

# Very Important: `maxCount` vs `ans`

Don't confuse these two.

### `maxCount`

Stores:

```text
maximum frequency
```

Example:

```text
maxCount = 3
```

### `ans`

Stores:

```text
actual values having that frequency
```

Example:

```text
ans = [2]
```

If:

```text
[1, 2, 2, 3, 3]
```

then:

```text
maxCount = 2
ans = [2, 3]
```

---

# Understanding the `if`

```cpp
if(i < arr.size() && arr[i] == arr[i-1])
```

This means:

> We are still inside the array AND the current value is same as previous.

If both are true:

```cpp
count++;
```

---

# Understanding the `else` 

The `else` executes when the `if` condition becomes false.

The condition is:

```cpp
i < arr.size() && arr[i] == arr[i-1]
```

So `else` happens when:

```text
i == arr.size()
```

OR

```text
arr[i] != arr[i-1]
```

### Important

It is **not**:

```text
i > arr.size()
```

because the loop only goes until:

```cpp
i <= arr.size()
```

---

# Why `<= arr.size()`?

Normally we use:

```cpp
i < arr.size()
```

But here we intentionally use:

```cpp
i <= arr.size()
```

to get one extra iteration:

```text
i == arr.size()
```

This extra iteration is used to process the **last group**.


## Example

```text
arr = [1, 2, 2, 3, 3]
size = 5
```

Loop values:

```text
i = 1
i = 2
i = 3
i = 4
i = 5  ← extra iteration
```

At:

```text
i = 5
```

we have:

```cpp
i < arr.size()
```

which is:

```text
5 < 5 → false
```

So `else` executes.

This allows us to process:

```text
3 3
```

which is the **last group**.

---

# Why `arr[i-1]` in `else`?

Suppose:

```text
arr = [1, 2, 2, 3, 3]
```

At the final iteration:

```text
i = 5
```

There is no:

```cpp
arr[5]
```

because valid indexes are:

```text
0 1 2 3 4
```

But:

```cpp
arr[i-1]
```

means:

```cpp
arr[4]
```

which is:

```text
3
```

So:

```cpp
ans.push_back(arr[i-1]);
```

correctly stores `3`.

---

# Dry Run

Consider:

```text
arr = [1, 2, 2, 3, 3]
```

Initially:

```text
count = 1
maxCount = 0
ans = []
```


### i = 1

```text
arr[1] = 2
arr[0] = 1
```

Compare:

```text
2 == 1 → false
```

So `else`.

Current group:

```text
1
```

Count:

```text
1
```

Since:

```text
1 > 0
```

update:

```text
maxCount = 1
ans = [1]
```

Reset:

```text
count = 1
```


### i = 2

```text
arr[2] = 2
arr[1] = 2
```

Same:

```text
2 == 2 → true
```

Therefore:

```text
count = 2
```


### i = 3

```text
arr[3] = 3
arr[2] = 2
```

Different:

```text
3 != 2
```

So `else`.

Current group was:

```text
2 2
```

Therefore:

```text
count = 2
```

Compare:

```text
2 > maxCount(1)
```

So:

```text
maxCount = 2
ans.clear()
ans = [2]
```

Reset:

```text
count = 1
```


### i = 4

```text
arr[4] = 3
arr[3] = 3
```

Same:

```text
3 == 3
```

Therefore:

```text
count = 2
```


### i = 5

Now:

```text
i == arr.size()
```

So:

```text
i < arr.size()
```

is:

```text
false
```

Therefore `else` executes.

Current group:

```text
3 3
```

Count:

```text
2
```

Compare:

```text
count == maxCount
2 == 2
```

Therefore:

```cpp
ans.push_back(arr[i-1]);
```

`i-1 = 4`:

```text
arr[4] = 3
```

So:

```text
ans = [2, 3]
```

---

# Why `ans.clear()`?

This is very important.

Suppose:

```text
1 → 1 time
2 → 2 times
```

Initially:

```text
ans = [1]
maxCount = 1
```

Now `2` occurs 2 times.

Since:

```text
2 > 1
```

the old mode `1` is no longer a mode.

So:

```cpp
ans.clear();
```

removes:

```text
[1]
```

Then:

```cpp
ans.push_back(2);
```

gives:

```text
[2]
```

---

# What if Two Values Have Same Frequency?

Example:

```text
arr = [1, 2, 2, 3, 3]
```

Both:

```text
2 → 2 times
3 → 2 times
```

When `3` is processed:

```text
count == maxCount
```

So:

```cpp
ans.push_back(3);
```

We **do not clear** the answer.

Final:

```text
[2, 3]
```

---

# Three Important Cases

Whenever a group finishes:

### Case 1

```cpp
count > maxCount
```

New maximum found:

```text
maxCount = count
ans.clear()
ans.push_back(value)
```


### Case 2

```cpp
count == maxCount
```

Another mode found:

```text
ans.push_back(value)
```

### Case 3

```cpp
count < maxCount
```

Ignore it.

---

# Why Does This Work?

Because inorder traversal gives:

```text
Sorted Array
```

For example:

```text
1 2 2 2 3 3 4
```

All same values are together:

```text
1 | 2 2 2 | 3 3 | 4
```

So we don't need a hashmap.

We simply count each **consecutive group**.

---

# Complexity

### Inorder Traversal

```text
O(N)
```

### Array Traversal

```text
O(N)
```

Overall:

```text
Time = O(N)
```

### Space

Inorder array stores all nodes:

```text
O(N)
```

Recursion stack:

```text
O(H)
```

Overall auxiliary space:

```text
O(N)
```
