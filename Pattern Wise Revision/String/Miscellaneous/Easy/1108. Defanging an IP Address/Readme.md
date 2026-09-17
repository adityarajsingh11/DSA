# 📝 LeetCode 1108 - Defanging an IP Address

### LeetCode Link

[1108. Defanging an IP Address](https://leetcode.com/problems/defanging-an-ip-address/)

### GFG Link

❌ **No exact GFG equivalent found**

---

# 📌 Problem Statement

You are given a valid IPv4 address as a string.

You have to **defang** the IP address by replacing every:

```text
.
```

with:

```text
[.]
```

### Example

```text
Input:
"1.1.1.1"

Output:
"1[.]1[.]1[.]1"
```

Another example:

```text
Input:
"255.100.50.0"

Output:
"255[.]100[.]50[.]0"
```

---

# ⭐ Core Concept

This is a simple **String Traversal + Character Replacement** problem.

We traverse the string character by character.

```text
Current character
       ↓
Is it '.' ?
   ↓        ↓
  Yes       No
   ↓         ↓
"[.]"      same character
   ↓         ↓
           Add to ans
```

### Example

```text id="c2vlz1"
address = "1.1.1.1"

1 → add '1'
. → add "[.]"
1 → add '1'
. → add "[.]"
1 → add '1'
. → add "[.]"
1 → add '1'
```

Final:

```text
"1[.]1[.]1[.]1"
```

---

# 💻 Full Code

```cpp
class Solution {
public:
    string defangIPaddr(string address) {

        int n = address.size();

        string ans = "";

        for(int i = 0; i < n; i++) {

            if(address[i] == '.') {
                ans = ans + "[.]";
            }
            else {
                ans = ans + address[i];
            }
        }

        return ans;
    }
};
```

---

# 🔍 Code Explanation

## Step 1: Find string length

```cpp
int n = address.size();
```

For:

```text
"1.1.1.1"
```

```text
n = 7
```

---

## Step 2: Create answer string

```cpp
string ans = "";
```

Initially:

```text
ans = ""
```

We will build the result character by character.

---

## Step 3: Traverse the string

```cpp
for(int i = 0; i < n; i++)
```

We visit every character.

For:

```text
index:    0 1 2 3 4 5 6
          1 . 1 . 1 . 1
```

---

# ⭐ Step 4: Check for `.`

```cpp
if(address[i] == '.')
```

If current character is a dot:

```cpp
ans = ans + "[.]";
```

For example:

```text
'.'
 ↓
"[.]"
```

---

## Otherwise

```cpp
else
    ans = ans + address[i];
```

If the character is not a dot, simply add that character.

For example:

```text
'1'
 ↓
"1"
```

---

# 🔄 Detailed Dry Run

Input:

```text
address = "1.1.1.1"
```

Initially:

```text
ans = ""
```

| `i` | `address[i]` | Action    | `ans`             |
| --: | :----------: | :-------- | :---------------- |
|   0 |      `1`     | Add `1`   | `"1"`             |
|   1 |      `.`     | Add `[.]` | `"1[.]"`          |
|   2 |      `1`     | Add `1`   | `"1[.]1"`         |
|   3 |      `.`     | Add `[.]` | `"1[.]1[.]"`      |
|   4 |      `1`     | Add `1`   | `"1[.]1[.]1"`     |
|   5 |      `.`     | Add `[.]` | `"1[.]1[.]1[.]"`  |
|   6 |      `1`     | Add `1`   | `"1[.]1[.]1[.]1"` |

Final:

```text
"1[.]1[.]1[.]1"
```

---

# 🧠 Why Are We Using a New String?

We cannot simply replace:

```text
.
```

with:

```text
[.]
```

in the same position because:

```text
.
```

has length **1**, while:

```text
[.]
```

has length **3**.

The string size changes.

So creating:

```cpp
string ans = "";
```

makes the process simple:

```text
Original character
       ↓
Check
       ↓
Add required representation to ans
```

---

# ⏱️ Complexity

Let `n = address.size()`.

### Time Complexity

```text
O(n)
```

We traverse the string once.

### Space Complexity

```text
O(n)
```

because we create the `ans` string.
