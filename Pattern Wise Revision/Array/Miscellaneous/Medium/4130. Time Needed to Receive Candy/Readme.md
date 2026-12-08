# 📝 LeetCode 4130 – Time Needed to Receive Candy

### LeetCode Link
[4130. Time Needed to Receive Candy](https://leetcode.com/problems/time-needed-to-receive-candy/)

### GFG Link
There is no exact GFG equivalent of this problem.

---

# Problem Statement

You are given two integers:

- `numAdults` – Number of adults waiting in a queue.
- `numChildren` – Number of children waiting in another queue.

**Bob is standing at the end of the children queue.**

Every 5 minutes, a shop opens a bag containing 12 candies and distributes them:

- 8 candies are initially allocated to the children.
- 4 candies are initially allocated to the adults.
- If one queue has fewer people than its allocated candies, the unused candies are transferred to the other queue.
- Each person receives one candy and leaves the queue.

Your task is to return the time at which **Bob receives his candy**.

### Important Points

1. Bob is also included in the children queue.
2. The first bag is distributed at time `0`.
3. The next bags are distributed at `5, 10, 15, 20...` minutes.
4. Every person receives only one candy.

---

# Understanding the Question with Examples

### Example 1

**Input:**
```cpp
numAdults = 9;
numChildren = 15;
```

**Output:**
```cpp
5
```

**Explanation:**

First, include Bob in the children queue:

```cpp
children = numChildren + 1;
children = 15 + 1 = 16;
```

Initially:

```text
Adults   = 9
Children = 16 (including Bob)
```

### First Bag – Time = 0

The shop distributes 12 candies:

- 8 candies go to children.
- 4 candies go to adults.

```text
Children = 16 - 8 = 8
Adults   = 9 - 4 = 5
```

Queue after distribution:

```text
Children: 8 remaining
Adults:   5 remaining
```

Bob is still waiting.

### Second Bag – Time = 5

Now another bag opens.

- 8 candies go to children.
- 4 candies go to adults.

```text
Children = 8 - 8 = 0
Adults   = 5 - 4 = 1
```

All children, including Bob, have received candy.

Therefore:

```text
Output = 5
```

---

### Example 2

**Input:**
```cpp
numAdults = 6;
numChildren = 16;
```

**Output:**
```cpp
5
```

Initially:

```text
Adults   = 6
Children = 16 + 1 = 17
```

**At Time = 0:**

- Children receive 8 candies.
- Adults receive 4 candies.

```text
Children = 17 - 8 = 9
Adults   = 6 - 4 = 2
```

**At Time = 5:**

Only 2 adults are remaining.

Adults have an allocation of 4 candies, but they need only 2.

Therefore:

```text
Extra candies = 4 - 2 = 2
```

These 2 extra candies go to children.

Children can now receive:

```text
8 + 2 = 10 candies
```

But only 9 children (including Bob) are waiting.

Therefore, Bob receives his candy at time `5`.

---

### Example 3

**Input:**
```cpp
numAdults = 7;
numChildren = 3;
```

**Output:**
```cpp
0
```

Initially:

```text
Adults   = 7
Children = 3 + 1 = 4
```

At time `0`:

- Children need only 4 candies.
- Adults need 4 candies from their allocated share.
- The remaining 4 candies from the children's allocation can go to adults.

All 4 children, including Bob, receive candy in the first distribution.

Therefore:

```text
Output = 0
```

---

# Core Concept ⭐

**Simulation + Greedy Distribution**

We simulate the distribution of candies every 5 minutes.

We only need to track three things:

| Variable | Purpose |
|---|---|
| `children` | Remaining children, including Bob |
| `numAdults` | Remaining adults |
| `time` | Current distribution time |

### Main Logic

Every bag contains:

```text
Total Candies = 12

Children = 8 candies
Adults   = 4 candies
```

But sometimes adults need fewer than 4 candies.

For example:

```text
numAdults = 2
```

Adults use only 2 candies.

So, unused candies:

```text
extra = 4 - 2 = 2
```

These extra candies are transferred to children.

Hence:

```text
Children can receive = 8 + 2 = 10 candies
```

**Our goal is to calculate how many children can receive candies in every round until Bob gets one.**

---

# C++ Solution

```cpp
class Solution {
public:
    int candyDistribution(int numAdults, int numChildren) {
        int children = numChildren + 1;
        int time = 0;

        while (children > 0) {
            int extra = 0;

            if (numAdults < 4) {
                extra = 4 - numAdults;
            }

            children = children - 8 - extra;
            numAdults = max(0, numAdults - 4);

            if (children <= 0) {
                return time;
            }

            time += 5;
        }

        return time;
    }
};
```

---

# Code Explanation

### 1. Include Bob in the Children Queue

```cpp
int children = numChildren + 1;
```

Bob is standing at the end of the children queue.

Therefore, we add 1 to the given number of children.

For example:

```text
numChildren = 15

children = 15 + 1 = 16
```

### 2. Initialize Time

```cpp
int time = 0;
```

The first bag is distributed at time `0`.

After every unsuccessful distribution, time increases by 5 minutes.

### 3. While Loop

```cpp
while (children > 0)
```

We continue distributing candies until the children queue becomes empty.

Why?

Because Bob is the last person in the children queue. When the queue becomes empty, Bob has also received his candy.

### 4. Calculate Extra Candies

```cpp
int extra = 0;

if (numAdults < 4) {
    extra = 4 - numAdults;
}
```

Adults have an allocation of 4 candies.

If fewer than 4 adults are remaining, the unused candies are transferred to children.

For example:

```text
numAdults = 3

extra = 4 - 3 = 1
```

So, children receive:

```text
8 + 1 = 9 candies
```

### 5. Update Children

```cpp
children = children - 8 - extra;
```

Children receive their normal 8 candies plus any extra candies transferred from adults.

Example:

```text
children = 17
extra = 2

children = 17 - 8 - 2
children = 7
```

### 6. Update Adults

```cpp
numAdults = max(0, numAdults - 4);
```

Every round, up to 4 adults receive candies.

We use `max(0, ...)` to make sure the number of adults never becomes negative.

Example:

```text
numAdults = 2

numAdults = max(0, 2 - 4)
          = 0
```

### 7. Check Whether Bob Received Candy

```cpp
if (children <= 0) {
    return time;
}
```

If no children are remaining, Bob has received his candy.

We return the current time.

**Notice:** We return before increasing time because the current bag was distributed at the current time.

### 8. Increase Time

```cpp
time += 5;
```

If Bob hasn't received candy yet, the next bag will open after 5 minutes.

---

# Detailed Dry Run

Let's take:

```cpp
numAdults = 6;
numChildren = 16;
```

Initially:

```text
children = 16 + 1 = 17
time = 0
```

| Step | Time | Adults Before | Extra | Children Before | Children After |
|---|---:|---:|---:|---:|---:|
| 1 | 0 | 6 | 0 | 17 | 9 |
| 2 | 5 | 2 | 2 | 9 | -1 |

### Step 1: First Distribution

```text
Time = 0

Adults = 6
Children = 17
```

Calculate extra:

```cpp
if (numAdults < 4)
```

`6 < 4` → False.

Therefore:

```text
extra = 0
```

Update children:

```cpp
children = 17 - 8 - 0;
children = 9;
```

Update adults:

```cpp
numAdults = max(0, 6 - 4);
numAdults = 2;
```

Check:

```cpp
children <= 0
9 <= 0  // False
```

Increase time:

```cpp
time = 0 + 5 = 5;
```

### Step 2: Second Distribution

```text
Time = 5

Adults = 2
Children = 9
```

Calculate extra:

```cpp
extra = 4 - 2;
extra = 2;
```

Update children:

```cpp
children = 9 - 8 - 2;
children = -1;
```

Update adults:

```cpp
numAdults = max(0, 2 - 4);
numAdults = 0;
```

Check:

```cpp
children <= 0
-1 <= 0  // True
```

Return:

```cpp
return time;
```

Final Answer:

```text
5
```

---

# Important: Why Do We Use `children <= 0` Instead of `children == 0`?

Suppose:

```text
children = 9
extra = 2
```

Children can receive:

```text
8 + 2 = 10 candies
```

But only 9 children are waiting.

So:

```cpp
children = 9 - 10;
children = -1;
```

Even though the value becomes negative, it means all children, including Bob, have received candy.

That's why we use:

```cpp
children <= 0
```

instead of:

```cpp
children == 0
```

---

# Why Does This Approach Work?

We only need to know when Bob receives his candy.

Since Bob is the last person in the children queue:

- If children remain, Bob hasn't received candy.
- If children become zero or negative, Bob has received candy.

Every round, children receive:

```text
8 + unused adult candies
```

We simulate each round and stop as soon as the children queue becomes empty.

This avoids tracking every individual person.

---

# Time and Space Complexity

Let `n` be the initial number of children, including Bob.

**Time Complexity: O(n)**

- Each iteration serves at least 8 children.
- Therefore, the loop runs approximately `n / 8` times.
- Overall complexity is O(n).

**Space Complexity: O(1)**

We use only a few integer variables. No extra data structure is required.

---

# Pattern Recognition

| Concept | Purpose |
|---|---|
| Simulation | Simulate candy distribution round by round |
| Greedy | Transfer unused candies to the children |
| While Loop | Continue until Bob receives candy |
| Conditional Check | Calculate unused adult candies |
