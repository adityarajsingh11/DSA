# 📝 LeetCode 109 — Convert Sorted List to Binary Search Tree

### 🔗 LeetCode 109

[LeetCode 109 — Convert Sorted List to Binary Search Tree](https://leetcode.com/problems/convert-sorted-list-to-binary-search-tree/) (Medium)

[GFG — Sorted Linked List to BST](https://www.geeksforgeeks.org/problems/sorted-list-to-bst/1) (Hard)

---

# Problem Statement

Given the `head` of a singly linked list where elements are sorted in **ascending order**, convert it to a **Height-Balanced Binary Search Tree (BST)**.

### What is a Height-Balanced BST?

A height-balanced binary tree is a binary tree in which the depth of the two subtrees of every node never differs by more than 1.

Example:

```text
Input Linked List:
-10 -> -3 -> 0 -> 5 -> 9

```

Output BST:

```text
         0
        / \
      -3   9
      /   /
   -10   5

```

---

# Main BST Observation

To construct a **height-balanced BST**, current range ka **middle element** humesha **root node** banta hai.

* Middle ke **pehle waale elements** $\rightarrow$ **Left Subtree** banayenge.
* Middle ke **baad waale elements** $\rightarrow$ **Right Subtree** banayenge.

Linked List mein Direct Indexing (`O(1)` access) possible nahi hoti, isliye hum **Linked List ko Dynamic Array (`vector`) mein store** kar lete hain. Isse indexing `O(1)` ho jaati hai aur code simple array to BST ban jaata hai.

---

# Visual Architecture & Flow Diagram

```text
STEP 1: Linked List to Array (Vector) Conversion

Linked List:  [-10] -> [-3] -> [0] -> [5] -> [9]
                 │       │      │      │      │
                 ▼       ▼      ▼      ▼      ▼
Vector (Tree): [-10,    -3,     0,     5,     9]
Indices:         0       1      2      3      4

-----------------------------------------------------

STEP 2: Divide & Conquer (Pick Mid as Root)

                      Range [0, 4]
                     Mid = 2 (val: 0)
                        ┌───┴───┐
                        │ Root  │
                        │   0   │
                        └───┬───┘
            ┌───────────────┴───────────────┐
            ▼                               ▼
      Left Subtree                    Right Subtree
      Range [0, 1]                    Range [3, 4]
    Mid = 1 (val: -3)               Mid = 4 (val: 9)
        ┌───┴───┐                       ┌───┴───┐
        │  -3   │                       │   9   │
        └───┬───┘                       └───┬───┘
      ┌─────┴─────┐                   ┌─────┴─────┐
      ▼           ▼                   ▼           ▼
 Range [0,0]   Range [2,1]       Range [3,3]   Range [5,4]
 (val: -10)     (NULL)            (val: 5)      (NULL)

```

---

# Three Cases

## Step 1 — Vector Mein Conversion (List to Array)

Linked list par iterate karke end tak traversal karo aur saare elements ko `Tree` vector mein store karlo.

```cpp
vector<int> Tree;
while(head){
    Tree.push_back(head->val); // Har element vector me daalo
    head = head->next;
}

```

> **Note:** Isse hum continuous memory location achieve kar lete hain jisse middle index easily mil jaata hai.

## Step 2 — Middle Element Nikaalo Aur Root Banayein

Current sub-array range `[start, end]` ka middle find karo:

```text
mid = start + (end - start + 1) / 2

```

Mid value se ek naya `TreeNode` banao.

```cpp
TreeNode *root = new TreeNode(Tree[mid]);

```

## Step 3 — Recursively Left & Right Subtree Construct Karo

* **Left Subtree:** `[start, mid - 1]` range ki values se banega.
* **Right Subtree:** `[mid + 1, end]` range ki values se banega.

```cpp
root->left = BuildBST(Tree, start, mid - 1);  // Left part bhej diya
root->right = BuildBST(Tree, mid + 1, end);  // Right part bhej diya

```

**Base Condition:** Agar `start > end` ho jaaye, matlab elements khatam, toh `NULL` return kar do.

---

# Code

```cpp
class Solution {
public:
    TreeNode *BuildBST(vector<int> &Tree, int start, int end){
        
        // Base Condition: Jab window invalid ho jaye
        if(start > end)
            return NULL;
        
        // Pick upper mid element to build balanced root
        int mid = start + (end - start + 1) / 2;
        TreeNode *root = new TreeNode(Tree[mid]);
        
        // Recursive calls for subtrees
        root->left = BuildBST(Tree, start, mid - 1);
        root->right = BuildBST(Tree, mid + 1, end);
        
        return root;
    }

    TreeNode* sortedListToBST(ListNode* head) {

        // Sorted list ko array m convert kiya 
        // baki sab same h like array to BST 
        vector<int> Tree;
        while(head){
            Tree.push_back(head->val);
            head = head->next;
        }
        return BuildBST(Tree, 0, Tree.size() - 1);
        
    }
};

```

Your solution is **correct, clean, and optimal** for vector-based traversal!

---

# Proper Dry Run

Consider:

```text
Linked List: -10 -> -3 -> 0 -> 5 -> 9
vector Tree: [-10, -3, 0, 5, 9]
Indices:       0    1  2  3  4

```

### Call 1 — `BuildBST(Tree, 0, 4)`

```text
mid = 0 + (4 - 0 + 1) / 2 = 2
root = Tree[2] = 0

```

* Left Call: `BuildBST(Tree, 0, 1)`
* Right Call: `BuildBST(Tree, 3, 4)`


### Left Call 1.1 — `BuildBST(Tree, 0, 1)`

```text
mid = 0 + (1 - 0 + 1) / 2 = 1
root = Tree[1] = -3

```

* Left Call: `BuildBST(Tree, 0, 0)`
* Right Call: `BuildBST(Tree, 2, 1)` $\rightarrow$ Base condition true (`start > end`), returns `NULL`.

#### Sub-Call — `BuildBST(Tree, 0, 0)`

```text
mid = 0 + (0 - 0 + 1) / 2 = 0
root = Tree[0] = -10

```

Left Call `(0, -1)` & Right Call `(1, 0)` dono `NULL` return karenge.

Node `-10` return hokar `-3->left` par attach hoga.


### Right Call 1.2 — `BuildBST(Tree, 3, 4)`

```text
mid = 3 + (4 - 3 + 1) / 2 = 4
root = Tree[4] = 9

```

* Left Call: `BuildBST(Tree, 3, 3)`
* Right Call: `BuildBST(Tree, 5, 4)` $\rightarrow$ Base condition true, returns `NULL`.

#### Sub-Call — `BuildBST(Tree, 3, 3)`

```text
mid = 3 + (3 - 3 + 1) / 2 = 3
root = Tree[3] = 5

```

Left Call `(3, 2)` & Right Call `(4, 3)` dono `NULL` return karenge.

Node `5` return hokar `9->left` par attach hoga.

---

## Dry Run Table

| Function Call | `start` | `end` | `mid` | `Tree[mid]` | Left Call | Right Call | Returned Node |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `BuildBST` | `0` | `4` | `2` | **`0`** | `(0, 1)` | `(3, 4)` | **Root (0)** |
| `BuildBST` | `0` | `1` | `1` | **`-3`** | `(0, 0)` | `(2, 1) -> NULL` | **Node (-3)** |
| `BuildBST` | `0` | `0` | `0` | **`-10`** | `NULL` | `NULL` | **Node (-10)** |
| `BuildBST` | `3` | `4` | `4` | **`9`** | `(3, 3)` | `(5, 4) -> NULL` | **Node (9)** |
| `BuildBST` | `3` | `3` | `3` | **`5`** | `NULL` | `NULL` | **Node (5)** |

---

# Why Convert List to Vector?

> **Basic Problem:** Linked List mein agar middle nikaalna ho toh slow & fast pointer use karna padta hai, jisme har baar $O(N)$ time lagta hai. Isse overall time $O(N \log N)$ ban jata hai.
> **Vector Solution:** Linked List ko $O(N)$ me pehle hi Vector me daal lo. Vector me $O(1)$ random indexing (`Tree[mid]`) hoti hai. Isse overall tree construction simple $O(N)$ time me ho jata hai.

---

# Recursive Call Stack Flow

```text
                     BuildBST(0, 4) -> root = 0
                           /              \
                          /                \
          BuildBST(0, 1) -> root = -3    BuildBST(3, 4) -> root = 9
             /               \               /               \
            /                 \             /                 \
BuildBST(0,0) -> -10          NULL   BuildBST(3,3) -> 5       NULL

```

---

# Complexity Analysis

Let `N` = total number of nodes in Linked List.

### Time Complexity

* **List to Vector Conversion:** $O(N)$ time lagta hai list traversals ke liye.
* **BST Creation:** Tree ka har node exact 1 baar construct hota hai $\rightarrow O(N)$.

$$\text{Total Time} = O(N)$$

### Space Complexity

* **Vector Storage:** $O(N)$ extra space dynamic array (vector) store karne ke liye.
* **Recursion Stack:** Balanced tree hone ki wajah se height $\log N$ hogi $\rightarrow O(\log N)$.

$$\text{Total Space} = O(N)$$

---

# Alternative: Two-Pointer / In-Place Approach (Without Extra Vector Space)

Agar interviewer **Extra Space ($O(N)$) restrict** kar de, toh Slow-Fast Pointer technique se Middle node find karke linked list ko divide kar sakte hain.

```cpp
class Solution {
public:
    TreeNode* sortedListToBST(ListNode* head) {

        if (!head) 
        return NULL;

        if (!head->next) 
        return new TreeNode(head->val);

        // Fast & Slow Pointer se Middle element dhoondo
        ListNode* slow = head;
        ListNode* fast = head;
        ListNode* prev = NULL;

        while (fast && fast->next) {
            prev = slow;
            slow = slow->next;
            fast = fast->next->next;
        }

        // Left sublist ko mid se detach karo
        if (prev) 
        prev->next = NULL;

        TreeNode* root = new TreeNode(slow->val);

        // Recursive Calls
        root->left = sortedListToBST(head);
        root->right = sortedListToBST(slow->next);

        return root;
    }
};

```

### Complexity (In-Place Approach)

```text
Time Complexity  = O(N log N)   [Har step pe mid find karne mein traversal hota hai]
Space Complexity = O(log N)     [No extra vector, only recursive call stack]

```

---

# Approach Comparison Table

| Strategy | Time Complexity | Space Complexity | Best For |
| --- | --- | --- | --- |
| **Vector-based (Your Code)** | **`O(N)`** | `O(N)` | Optimal Time, Code Simplicity |
| **Slow-Fast Pointer** | `O(N log N)` | **`O(log N)`** | Memory constraints / Space optimization |