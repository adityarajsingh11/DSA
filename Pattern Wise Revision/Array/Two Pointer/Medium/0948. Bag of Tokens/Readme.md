# 📝 LeetCode 948 – Bag of Tokens

**Problem Link:**
[LeetCode 948 – Bag of Tokens](https://leetcode.com/problems/bag-of-tokens/?utm_source=chatgpt.com)

---

# 📌 Problem Summary

You are given:

* `tokens[]` → value of each token
* `power` → initial power
* `score = 0`

Each token can be played **only once**.

For every token, you have **2 choices**.


# Choice 1 : Face Up

Condition

```text id="f0eymp"
power >= token
```

Then

```text id="tk4zpa"
power -= token

score += 1
```

Meaning

```text id="n5kx4s"
Spend Power

    ↓

Gain Score
```

# Choice 2 : Face Down

Condition

```text id="nm0j5l"
score >= 1
```

Then

```text id="h0kic7"
power += token

score -= 1
```

Meaning

```text id="b7bwte"
Lose Score

    ↓

Gain Power
```

---

# 🎯 Goal

Return the **maximum score** possible.

Not the final score.

---

# Example 1

Input

```text id="vixfhx"
tokens = [100]

power = 50
```

Need

```text id="rmjlwm"
50 >=100 ?
```

No.

Cannot play.

Answer

```text id="wzjlwm"
0
```

---

# Example 2

Input

```text id="jlwmas"
tokens = [100,200]

power = 150
```

Play

```text id="jlwmbs"
100
```

Face Up

```text id="jlwmcs"
power = 50

score = 1
```

Cannot buy

```text id="jwlvds"
200
```

Sell

```text id="jwlmes"
200
```

Face Down

```text id="jwlmfs"
power = 250

score = 0
```

Maximum Score achieved

```text id="jwlmgs"
1
```

Answer

```text id="jwlmhs"
1
```

---

# 💡 Main Observation

Think of

```text id="jlwmis"
Power = Money 💰

Score = Points ⭐
```

You can

### Buy Score

```text id="jwlmjs"
Spend Power

    ↓

Gain Score
```

OR

### Sell Score

```text id="jwlmks"
Lose Score

    ↓

Gain Power
```

---

# 🤔 Which Token Should We Buy?

Suppose

```text id="jwlmls"
Tokens

100 200 300 400
```

Need score.

Should we buy

```text id="jwlmms"
400
```

or

```text id="jwlmns"
100
```

Obviously

```text id="jwlmos"
100
```

Because

```text id="jwlmps"
Less Power Used

Same +1 Score
```

Always buy the **cheapest** token.

---

# 🤔 Which Token Should We Sell?

Need power.

Should we sell

```text id="jwlmqs"
100
```

or

```text id="jwlmrs"
400
```

Sell

```text id="jwlmss"
400
```

Because

```text id="jwlmts"
Gain Maximum Power

Lose only 1 Score
```

Always sell the **costliest** token.

---

# 🧠 Intuition

Sort the array.

Then

```text id="jwlmus"
Left

↓

Cheapest Token
```

```text id="jwlmvs"
Right

↓

Most Expensive Token
```

Now use

```text id="jwlmws"
Two Pointers
```

---

# Greedy Idea

If possible,

buy cheapest token.

Else,

if score > 0,

sell costliest token.

Else,

stop.

---

# Algorithm

```text id="jwlmxs"
Sort Tokens

↓

left = 0

right = n-1

↓

If power >= tokens[left]

↓

Buy Cheapest Token

↓

power -= tokens[left]

score++

left++

↓

Else If score > 0

↓

Sell Costliest Token

↓

power += tokens[right]

score--

right--

↓

Store Maximum Score

↓

Repeat

↓

Return Maximum Score
```

---

# Dry Run

Input

```text id="jwlmys"
tokens = [100,200,300,400]

power = 200
```

Sort

```text id="jwlmzs"
100 200 300 400
```

Initially

```text id="jwlm0t"
left = 0

right = 3

power = 200

score = 0

maxScore = 0
```


## Step 1

Buy

```text id="jwlm1t"
100
```

```text id="jwlm2t"
power =100

score=1

maxScore=1

left=1
```

## Step 2

Cannot buy

```text id="jwlm3t"
200
```

Sell

```text id="jwlm4t"
400
```

```text id="jwlm5t"
power=500

score=0

right=2
```

---

## Step 3

Buy

```text id="jwlm6t"
200
```

```text id="jwlm7t"
power=300

score=1

left=2
```


## Step 4

Buy

```text id="jwlm8t"
300
```

```text id="jwlm9t"
power=0

score=2

left=3

maxScore=2
```

Loop Ends

Answer

```text id="jwlmat"
2
```

---

# Visualization

```text id="jwlmbt"
Sorted Tokens

100 200 300 400
↑             ↑
L             R
```

Buy

```text id="jwlmct"
100
```

↓

Need Power

Sell

```text id="jwlmdt"
400
```

↓

Buy

```text id="jwlmet"
200
```

↓

Buy

```text id="jwlmft"
300
```

↓

Maximum Score

```text id="jwlmgt"
2
```

---

# Why Return `maxScore`?

Example

```text id="jwlmht"
power=150

tokens=[100,200]
```

Buy

```text id="jwlmit"
100
```

```text id="jwlmjt"
score=1
```

Sell

```text id="jwlmkt"
200
```

```text id="jwlmlt"
score=0
```

Final Score

```text id="jwlmmt"
0
```

Maximum Score achieved

```text id="jwlmnt"
1
```

Question asks

```text id="jwlmot"
Maximum Score
```

Hence return

```cpp
maxScore
```

---

# Complexity

Sorting

```text id="jwlmpt"
O(N log N)
```

Two Pointers

```text id="jwlmqt"
O(N)
```

Overall

```text id="jwlmrt"
Time : O(N log N)
```

Space

```text id="jwlmst"
O(1)
```
