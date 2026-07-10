# 📘 LeetCode 1482: Minimum Number of Days to Make m Bouquets

## 🔗 Question Link

**Link:** [LeetCode 1482 - Minimum Number of Days to Make m Bouquets](https://leetcode.com/problems/minimum-number-of-days-to-make-m-bouquets/?utm_source=chatgpt.com)

---

# 📝 Problem Summary

You are given:

* `bloomDay[i]` → Day on which the **i-th flower blooms**.
* `m` → Number of bouquets to make.
* `k` → Number of **adjacent flowers** needed for one bouquet.

Each flower can be used **only once**.

Find the **minimum day** on which it is possible to make **m bouquets**.

If impossible, return **-1**.

---

# 🌸 What does `bloomDay` mean?

```text
bloomDay = [1,10,3,10,2]
```

| Flower | Blooms On |
| ------ | --------- |
| 0      | Day 1     |
| 1      | Day 10    |
| 2      | Day 3     |
| 3      | Day 10    |
| 4      | Day 2     |

---

# 🌼 What is a Bouquet?

Suppose

```text
k = 2
```

One bouquet needs

```text
2 adjacent flowers
```

Example

```text
x x _ x
```

Possible bouquet

```text
(x x)
```

Not possible

```text
x _ x
```

because flowers are **not adjacent**.

---

#  Example 1

```text
bloomDay = [1,10,3,10,2]

m = 3

k = 1
```

Need

```text
3 bouquets

Each bouquet = 1 flower
```

### Day 1

```text
[x,_,_,_,_]
```

Bouquets

```text
1
```

Not enough.


### Day 2

```text
[x,_,_,_,x]
```

Bouquets

```text
2
```

Not enough.


### Day 3

```text
[x,_,x,_,x]
```

Bouquets

```text
3
```

Answer

```text
3
```

---

#  Example 2

```text
bloomDay = [1,10,3,10,2]

m = 3

k = 2
```

Need

```text
3 bouquets

Each needs 2 flowers
```

Required flowers

```text
3 × 2 = 6
```

But garden has only

```text
5 flowers
```

Impossible.

Return

```text
-1
```

---

# 🧠 Key Observation

As **days increase**, more flowers bloom.

Example

```text
Day 1

Can make bouquets?

❌
```

↓

```text
Day 2

❌
```

↓

```text
Day 3

✅
```

↓

```text
Day 4

✅
```

↓

```text
Day 5

✅
```

Pattern

```text
❌ ❌ ❌ ✅ ✅ ✅ ✅
```

Once the answer becomes **YES**, it will always remain **YES**.

This is called a **Monotonic Property**.

👉 Hence,

```text
Binary Search on Answer
```

---

# 🎯 Why Binary Search Works?

We are **NOT** searching in the array.

Array

```text
[1,10,3,10,2]
```

is **not sorted**.

We are searching on

```text
Days
```

Search Space

```text
1 2 3 4 5 6 7 8 9 10
```

which is sorted.

---

# 📌 Binary Search Range

```cpp
low = minimum bloom day

high = maximum bloom day
```

Example

```text
bloomDay = [1,10,3,10,2]
```

```text
low = 1

high = 10
```

Binary Search runs on

```text
1 → 10
```

---

# 💡 Helper Function (`canMake()`)

Question

```text
If today is Day = mid,

Can I make m bouquets?
```

Return

```text
YES

or

NO
```

---

#  How `canMake()` Works

Example

```text
day = 3

bloomDay = [1,10,3,10,2]

k = 2
```

Initially

```text
flowers = 0

bouquets = 0
```


## i = 0

```text
1 <= 3

✔
```

```text
flowers = 1
```


## i = 1

```text
10 <= 3

❌
```

Adjacency breaks

```text
flowers = 0
```


## i = 2

```text
3 <= 3

✔
```

```text
flowers = 1
```


## i = 3

```text
10 <= 3

❌
```

Again

```text
flowers = 0
```


## i = 4

```text
2 <= 3

✔
```

```text
flowers = 1
```

Total bouquets

```text
0
```

Cannot make any bouquet because no **2 adjacent flowers** bloomed.

Return

```text
false
```

---

# Dry Run

## Input

```text
bloomDay = [1,10,3,10,2]

m = 3

k = 1
```

Need

```text
3 bouquets

Each bouquet needs 1 flower.
```


## Step 1 : Check Impossible Case

```cpp
m * k = 3 * 1 = 3
```

Total flowers

```text
5
```

Since

```text
3 <= 5
```

Continue.



## Step 2 : Binary Search Range

```cpp
low = min(bloomDay) = 1

high = max(bloomDay) = 10
```

Search Space

```text
1 2 3 4 5 6 7 8 9 10
↑                 ↑
low             high
```



## Iteration 1

```cpp
mid = (1+10)/2

=5
```

Question

```text
Can we make 3 bouquets in 5 days?
```

Call

```cpp
canMake(day = 5)
```



### canMake(day=5)

Initially

```text
flowers = 0

bouquets = 0
```



#### i = 0

```text
bloomDay[0]=1

1<=5 ✔
```

```text
flowers=1
```

Since

```text
flowers==k

1==1 ✔
```

Make bouquet

```text
bouquets=1

flowers=0
```



#### i =1

```text
10<=5 ❌
```

```text
flowers=0
```



#### i =2

```text
3<=5 ✔
```

```text
flowers=1
```

Make bouquet

```text
bouquets=2

flowers=0
```



#### i =3

```text
10<=5 ❌
```



#### i =4

```text
2<=5 ✔
```

```text
flowers=1
```

Make bouquet

```text
bouquets=3

flowers=0
```

End

```text
bouquets=3
```

Need

```text
3
```

Return

```text
TRUE
```


Back to Binary Search

Possible

```text
ans=5
```

Search smaller answer

```cpp
high=mid-1

=4
```

Now

```text
low=1

high=4
```



## Iteration 2

```cpp
mid=(1+4)/2

=2
```

Question

```text
Can we make bouquets in 2 days?
```



### canMake(day=2)

Initially

```text
flowers=0

bouquets=0
```



#### i=0

```text
1<=2 ✔
```

```text
flowers=1
```

Bouquet

```text
bouquets=1

flowers=0
```


#### i=1

```text
10<=2 ❌
```


#### i=2

```text
3<=2 ❌
```



#### i=3

```text
10<=2 ❌
```


#### i=4

```text
2<=2 ✔
```

```text
flowers=1
```

Bouquet

```text
bouquets=2

flowers=0
```

End

```text
bouquets=2
```

Need

```text
3
```

Return

```text
FALSE
```


Back to Binary Search

Not Possible

Need more days

```cpp
low=mid+1

=3
```

Now

```text
low=3

high=4
```


## Iteration 3

```cpp
mid=(3+4)/2

=3
```

Question

```text
Can we make bouquets in 3 days?
```



### canMake(day=3)

Initially

```text
flowers=0

bouquets=0
```



#### i=0

```text
1<=3 ✔
```

```text
flowers=1
```

Bouquet

```text
bouquets=1

flowers=0
```



#### i=1

```text
10<=3 ❌
```


#### i=2

```text
3<=3 ✔
```

```text
flowers=1
```

Bouquet

```text
bouquets=2

flowers=0
```



#### i=3

```text
10<=3 ❌
```



#### i=4

```text
2<=3 ✔
```

```text
flowers=1
```

Bouquet

```text
bouquets=3

flowers=0
```

End

```text
bouquets=3
```

Return

```text
TRUE
```



Back to Binary Search

Possible

```text
ans=3
```

Try smaller

```cpp
high=mid-1

=2
```

Now

```text
low=3

high=2
```

Loop ends

because

```text
low>high
```

Return

```text
3
```

---

## Binary Search Visualization

```text
Search Space

1 2 3 4 5 6 7 8 9 10

Iteration 1

mid=5

✔

↓

Search Left

1 2 3 4

Iteration 2

mid=2

✖

↓

Search Right

3 4

Iteration 3

mid=3

✔

↓

Search Left

2

Stop

Answer=3
```


---

# 🌟 Why `flowers = 0` after making a bouquet?

Example

```text
k = 2

Bloomed

x x x x
```

Correct

```text
(x x)

(x x)
```

Wrong

```text
(x x)

  (x x)
```

One flower **cannot be reused**.

Hence

```cpp
flowers = 0;
```

---

# 🌟 Why `flowers = 0` when an unbloomed flower comes?

Example

```text
x x _ x x
```

The `_` breaks adjacency.

So

```text
flowers = 0
```

and start counting again.

---

# 🌟 Why check `(long long)m * k > n`?

Need

```text
m bouquets

Each needs k flowers
```

Total flowers required

```text
m × k
```

If

```text
m × k > total flowers
```

Impossible.

Return

```text
-1
```

Example

```text
m = 3

k = 2

Need = 6 flowers

Available = 5
```

---

# ⏱️ Time Complexity

Checking one day

```text
O(N)
```

Binary Search

```text
O(log(MaxBloomDay − MinBloomDay))
```

Overall

```text
O(N × log(MaxBloomDay − MinBloomDay))
```

---

# 📦 Space Complexity

```text
O(1)
```

