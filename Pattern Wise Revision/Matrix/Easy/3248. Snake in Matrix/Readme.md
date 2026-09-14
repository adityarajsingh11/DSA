# 📝 LeetCode 248 - Snake in Matrix

### LeetCode Link

[248. Snake in Matrix](https://leetcode.com/problems/snake-in-matrix/)

---

# Problem Statement

You are given an `n × n` matrix.

A snake starts at position **`(0,0)`**.

You are given a list of commands:

* `"RIGHT"` → move one cell right
* `"LEFT"` → move one cell left
* `"DOWN"` → move one cell down
* `"UP"` → move one cell up

The matrix is considered in **row-major order**, meaning positions are numbered like:

```text
0   1   2   3
4   5   6   7
8   9  10  11
12 13  14  15
```

You have to return the **number of the cell where the snake finally ends**.

---

# Example

Suppose:

```text
n = 3
commands = ["RIGHT", "DOWN", "DOWN"]
```

Matrix:

```text
0  1  2
3  4  5
6  7  8
```

Snake starts at:

```text
0
```

### Step 1: RIGHT

```text
0 → 1
```

### Step 2: DOWN

```text
1
↓
4
```

### Step 3: DOWN

```text
4
↓
7
```

Final answer:

```text
7
```

---

# Core Concept

The main trick is that we **don't need to store row and column separately**.

We can directly store the cell number as `ans`.

For an `n × n` matrix:

```text
0   1   2
3   4   5
6   7   8
```

Notice:

### Horizontal movement

```text
RIGHT → +1
LEFT  → -1
```

Example:

```text
1 → 2
```

Difference = `+1`

```text
2 → 1
```

Difference = `-1`

### Vertical movement

Each row contains `n` elements.

For `n = 3`:

```text
0
↓
3
```

So:

```text
DOWN → +n
```

And:

```text
3
↑
0
```

So:

```text
UP → -n
```

Therefore:

```text
RIGHT → ans + 1
LEFT  → ans - 1
DOWN  → ans + n
UP    → ans - n
```

This is the entire idea of the problem.

---

# Full Code

```cpp
class Solution {
public:
    int finalPositionOfSnake(int n, vector<string>& commands) {

        int ans = 0;

        for(int i = 0; i < commands.size(); i++) {

            if(commands[i] == "RIGHT") {
                ans++;
            }
            else if(commands[i] == "DOWN") {
                ans += n;
            }
            else if(commands[i] == "UP") {
                ans -= n;
            }
            else { // LEFT
                ans--;
            }
        }

        return ans;
    }
};
```

---

# 🔍 Code Explanation

### 1. Start from position `0`

```cpp
int ans = 0;
```

Snake starts at the first cell:

```text
0
```

---

### 2. Process every command

```cpp
for(int i = 0; i < commands.size(); i++)
```

We check commands one by one.

---

### 3. RIGHT

```cpp
if(commands[i] == "RIGHT") {
    ans++;
}
```

Move one cell right.

```text
0 → 1
```

So:

```text
ans = ans + 1
```

---

### 4. DOWN

```cpp
else if(commands[i] == "DOWN") {
    ans += n;
}
```

Moving down means going to the same column in the next row.

Since every row has `n` elements:

```text
0 → n
1 → n+1
2 → n+2
```

Therefore:

```text
DOWN → +n
```

---

### 5. UP

```cpp
else if(commands[i] == "UP") {
    ans -= n;
}
```

Moving up means going one row backward.

Therefore:

```text
UP → -n
```

---

### 6. LEFT

```cpp
else {
    ans--;
}
```

The only remaining command is `"LEFT"`.

Therefore:

```text
LEFT → -1
```

---

# 🔄 Detailed Dry Run

Consider:

```text
n = 4

commands = ["RIGHT", "DOWN", "DOWN", "LEFT", "UP"]
```

Matrix:

```text
0   1   2   3
4   5   6   7
8   9  10  11
12 13  14  15
```

Initially:

```text
ans = 0
```

| Command | Operation | Position |
| ------- | --------: | -------: |
| Start   |         — |      `0` |
| RIGHT   |      `+1` |      `1` |
| DOWN    |      `+4` |      `5` |
| DOWN    |      `+4` |      `9` |
| LEFT    |      `-1` |      `8` |
| UP      |      `-4` |      `4` |

Final answer:

```text
4
```

---

# 🧠 Why Does `DOWN = +n`?

This is the most important part.

Suppose:

```text
n = 5
```

Matrix numbering:

```text
0   1   2   3   4
5   6   7   8   9
10 11  12  13  14
15 16  17  18  19
20 21  22  23  24
```

Look at column `2`:

```text
2
↓
7
↓
12
↓
17
↓
22
```

Every DOWN movement:

```text
+5
```

And `5 = n`.

Similarly:

```text
22
↑
17
↑
12
↑
7
↑
2
```

Every UP movement:

```text
-5
```

So the rule is:

```text
Horizontal → change by 1
Vertical   → change by n
```

---

# Complexity

Let:

```text
k = number of commands
```

### Time Complexity

```text
O(k)
```

Each command is processed once.

### Space Complexity

```text
O(1)
```

Only `ans` and loop variables are used.