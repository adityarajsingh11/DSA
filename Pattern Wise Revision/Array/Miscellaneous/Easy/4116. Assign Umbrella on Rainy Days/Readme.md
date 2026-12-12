# 📝 LeetCode 4116 – Assign Umbrella on Rainy Days

### LeetCode Link

[4116. Assign Umbrella on Rainy Days](https://leetcode.com/problems/assign-umbrella-on-rainy-days/)

### GFG Link

No exact equivalent identified.

---

# Problem Statement

You are given an integer array `rain`, where:

- `rain[i] = 1` means it is raining on day `i`.
- `rain[i] = 0` means it is not raining on day `i`.

Alice and Bob share one umbrella.

You need to assign the umbrella for every day.

**Rules:**

1. If it is not raining, nobody needs the umbrella. Return `"None"`.
2. If it is raining today and tomorrow, assign the umbrella to the person who has received it fewer times so far.
3. If both have received the umbrella equally many times, Alice gets priority.
4. If it is raining today but not tomorrow (or today is the last day), Bob gets the umbrella.

Return a string vector containing the assignment for each day.

---

# Core Concept ⭐

**Pattern: Greedy + Simulation + Counting**

We solve this problem by traversing the array from left to right.

We maintain two variables:

```cpp
int alice = 0;
int bob = 0;
```

- `alice` stores how many times Alice has received the umbrella.
- `bob` stores how many times Bob has received the umbrella.

For every day:

| Condition | Assignment |
|---|---|
| `rain[i] == 0` | None |
| Today and tomorrow are rainy, Alice count ≤ Bob count | Alice |
| Today and tomorrow are rainy, Bob count < Alice count | Bob |
| Today is rainy but tomorrow is not rainy | Bob |
| Today is the last rainy day | Bob |

**Main Greedy Idea:**

If it rains today and tomorrow, give the umbrella to the person who has received it fewer times.

If both counts are equal, give it to Alice.

Otherwise, if tomorrow is not rainy, give it to Bob.

---

# C++ Solution

This is your corrected approach with simple conditions.

```cpp
class Solution {
public:
    vector<string> assignUmbrella(vector<int>& rain) {

        int n = rain.size();

        vector<string> ans;

        int alice = 0;
        int bob = 0;

        for(int i = 0; i < n; i++) {

            if(rain[i] == 0) {
                ans.push_back("None");
            }

            else if(i < n-1 && rain[i+1] == 1 && alice <= bob) {

                ans.push_back("Alice");
                alice++;
            }

            else {
                ans.push_back("Bob");
                bob++;
            }
        }

        return ans;
    }
};
```

---

# Code Explanation

## 1. Calculate Array Size

```cpp
int n = rain.size();
```

Stores the total number of days.

## 2. Create Answer Vector

```cpp
vector<string> ans;
```

Stores the umbrella assignment for every day.

Possible values:

```text
"Alice"
"Bob"
"None"
```

## 3. Initialize Counts

```cpp
int alice = 0;
int bob = 0;
```

These variables maintain how many times each person has received the umbrella.

Initially, nobody has received it.

## 4. Traverse the Array

```cpp
for(int i = 0; i < n; i++)
```

We process each day one by one.

## 5. Check Whether It Is Raining

```cpp
if(rain[i] == 0) {
    ans.push_back("None");
}
```

If `rain[i] == 0`, it is not raining.

So, nobody needs the umbrella.

We add `"None"` to the answer.

## 6. Check Whether Alice Should Get the Umbrella

```cpp
else if(i < n-1 && rain[i+1] == 1 && alice <= bob)
```

This is the most important condition.

Let's understand its three parts.

**Condition 1:**

```cpp
i < n-1
```

Checks whether tomorrow exists.

We cannot access `rain[i+1]` on the last day.

**Condition 2:**

```cpp
rain[i+1] == 1
```

Checks whether it is raining tomorrow.

If tomorrow is also rainy, we need to decide who gets the umbrella based on their previous counts.

**Condition 3:**

```cpp
alice <= bob
```

Checks whether Alice has received the umbrella fewer or equal times compared to Bob.

If all three conditions are true:

```cpp
ans.push_back("Alice");
alice++;
```

Alice gets the umbrella, and her count increases by one.

## 7. Otherwise, Assign to Bob

```cpp
else {
    ans.push_back("Bob");
    bob++;
}
```

Bob gets the umbrella in two situations:

- It is raining today, but tomorrow is not rainy.
- Both days are rainy, but Bob has received the umbrella fewer times.

Also, Bob gets the umbrella on the last rainy day because there is no tomorrow.

His count increases by one.

## 8. Return the Answer

```cpp
return ans;
```

After processing all days, return the final assignment vector.

---

# Detailed Dry Run

**Input:**

```cpp
rain = [1, 1, 0, 1, 1];
```

Initially:

```cpp
alice = 0;
bob = 0;
```

### Day 0

```cpp
rain[0] = 1;
rain[1] = 1;
```

It is raining today and tomorrow.

Check:

```cpp
alice <= bob

0 <= 0
```

True.

Therefore, Alice gets the umbrella.

```cpp
alice = 1;
bob = 0;
```

Answer:

```text
["Alice"]
```

### Day 1

```cpp
rain[1] = 1;
rain[2] = 0;
```

It is raining today but not tomorrow.

Therefore, Bob gets the umbrella.

```cpp
alice = 1;
bob = 1;
```

Answer:

```text
["Alice", "Bob"]
```

### Day 2

```cpp
rain[2] = 0;
```

It is not raining.

Therefore:

```cpp
ans.push_back("None");
```

Counts remain unchanged.

```cpp
alice = 1;
bob = 1;
```

Answer:

```text
["Alice", "Bob", "None"]
```

### Day 3

```cpp
rain[3] = 1;
rain[4] = 1;
```

It is raining today and tomorrow.

Check:

```cpp
alice <= bob

1 <= 1
```

True.

Therefore, Alice gets the umbrella.

```cpp
alice = 2;
bob = 1;
```

### Day 4

```cpp
rain[4] = 1;
```

This is the last day.

There is no tomorrow, so the `else if` condition becomes false.

Therefore, Bob gets the umbrella.

```cpp
alice = 2;
bob = 2;
```

### Final Dry Run Table

| Day | `rain[i]` | `rain[i+1]` | Alice Count | Bob Count | Assignment |
|---:|---:|---:|---:|---:|---|
| 0 | 1 | 1 | 0 | 0 | Alice |
| 1 | 1 | 0 | 1 | 0 | Bob |
| 2 | 0 | 1 | 1 | 1 | None |
| 3 | 1 | 1 | 1 | 1 | Alice |
| 4 | 1 | — | 2 | 1 | Bob |

**Final Output:**

```cpp
["Alice", "Bob", "None", "Alice", "Bob"]
```

---

# Why Do We Use `alice <= bob`?

Suppose:

```cpp
alice = 2;
bob = 2;
```

Both have received the umbrella equally many times.

According to the problem, Alice gets priority.

Therefore:

```cpp
alice <= bob
```

If we used:

```cpp
alice < bob
```

Alice would not get the umbrella when both counts are equal.

That's why `<=` is important.

---

# Time and Space Complexity

Let `n` be the number of days.

### Time Complexity: O(n)

We traverse the array exactly once.

Each iteration performs constant-time operations.

Therefore:

**O(n)**

### Space Complexity: O(n)

The answer vector stores one string for every day.

The two counter variables require O(1) auxiliary space.

Therefore, including the answer vector:

**O(n)**

---

# Quick Revision Notes

### Main Idea

1. Traverse the `rain` array from left to right.
2. Maintain two counters: `alice` and `bob`.
3. If it is not raining, assign `"None"`.
4. If today and tomorrow are rainy, assign the umbrella to the person with fewer previous assignments.
5. If counts are equal, Alice gets priority.
6. If tomorrow is not rainy or today is the last day, Bob gets the umbrella.

### Important Conditions

**No rain:**

```cpp
if(rain[i] == 0)
```

**Alice gets the umbrella:**

```cpp
else if(i < n-1 && rain[i+1] == 1 && alice <= bob)
```

**Otherwise Bob gets it:**

```cpp
else
```

## Pattern

**Greedy + Simulation + Counting**

