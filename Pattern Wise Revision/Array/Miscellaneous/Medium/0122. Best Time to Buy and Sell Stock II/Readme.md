# Best Time to Buy and Sell Stock II (LeetCode 122)

## Problem Summary

You are given an array `prices`, where `prices[i]` is the stock price on the **i-th day**.

You can:

* Buy and sell the stock **multiple times**.
* You **must sell before buying again**.

Return the **maximum profit** you can earn.

---

# Example 1

Input:

```text
prices = [7,1,5,3,6,4]
```

Output:

```text
7
```

Explanation:

```text
Buy at 1
Sell at 5
Profit = 4

Buy at 3
Sell at 6
Profit = 3

Total Profit = 7
```

---

# Example 2

Input:

```text
prices = [1,2,3,4,5]
```

Output:

```text
4
```

Explanation:

```text
Buy at 1

Sell at 5

Profit = 4

OR

(1→2) + (2→3) + (3→4) + (4→5)

= 1 + 1 + 1 + 1

= 4
```

---

# Example 3

Input:

```text
prices = [7,6,4,3,1]
```

Output:

```text
0
```

Because prices always decrease.

---

## Pattern

```text
Greedy
```

---

# Key Observation

Whenever today's price is greater than yesterday's price,

we should take the profit immediately.

Condition:

```cpp
prices[i] > prices[i-1]
```

Profit:

```cpp
profit += prices[i] - prices[i-1];
```

---

# Why Greedy Works?

Example

```text
1 2 3 4 5
```

Take every increase:

```text
2-1 = 1

3-2 = 1

4-3 = 1

5-4 = 1
```

Total

```text
1+1+1+1 = 4
```

which is equal to

```text
5-1 = 4
```

So taking every positive increase never loses profit.

---

# Approach

### Step 1

Initialize profit.

```cpp
int profit = 0;
```


### Step 2

Traverse from index **1**.

```cpp
for(int i=1;i<prices.size();i++)
```


### Step 3

Check if today's price is greater.

```cpp
if(prices[i] > prices[i-1])
```


### Step 4

Add today's profit.

```cpp
profit += prices[i]-prices[i-1];
```


### Step 5

Return total profit.

---

# Dry Run

Input

```text
prices = [7,1,5,3,6,4]
```

| Day | Yesterday | Today | Action | Profit |
| --- | --------- | ----- | ------ | -----: |
| 1   | 7         | 1     | Skip   |      0 |
| 2   | 1         | 5     | Sell   |      4 |
| 3   | 5         | 3     | Skip   |      4 |
| 4   | 3         | 6     | Sell   |      7 |
| 5   | 6         | 4     | Skip   |      7 |

Return

```text
7
```

---

# Why Time Complexity is O(n)?

The array is traversed only once.

For every element we perform:

* One comparison
* One subtraction (if needed)

So,

```text
One loop

↓

n iterations

↓

O(n)
```

---

# Space Complexity

```text
O(1)
```

Only one variable (`profit`) is used.

No extra array or HashMap is required.

---

# Why don't we track the minimum buying price like LeetCode 121?

### LeetCode 121

Only **one transaction** is allowed.

```text
Buy once

Sell once
```

So we must find the **minimum buying price**.



### LeetCode 122

Unlimited transactions are allowed.

```text
Buy

Sell

Buy

Sell
```

So instead of finding one best transaction,

we simply collect every positive profit.

---

# Dry Run Visualization

```text
Prices

7   1   5   3   6   4

      ↑---↑
      +4

              ↑---↑
              +3

Total = 7
```

---

# Time & Space Complexity

```text
Time  : O(n)

Space : O(1)
```

