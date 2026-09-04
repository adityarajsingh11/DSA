
# 📝 Leetcode 1796 - Second Largest Digit in a String

### Leetcode Link

[LeetCode 1796 - Second Largest Digit in a String](https://leetcode.com/problems/second-largest-digit-in-a-string/)


---

# Problem Statement

Hume ek string `s` di gayi hai jisme:

* lowercase letters ho sakte hain
* digits `0` to `9` ho sakte hain

Hume string ke andar present **distinct digits** me se **second largest digit** find karna hai.

Agar second largest distinct digit exist nahi karta, return:

```text
-1
```

### Important ⭐

**Duplicate digits ko count nahi karna hai.**

Example:

```text
s = "dfa12321afd"
```

Digits:

```text
1 2 3 2 1
```

Distinct digits:

```text
1 2 3
```

Largest:

```text
3
```

Second largest:

```text
2
```

Answer:

```text
2
```

---

# Examples

### Example 1

```text
Input:
s = "dfa12321afd"

Digits:
1, 2, 3, 2, 1

Distinct:
1, 2, 3

Largest = 3
Second Largest = 2

Output:
2
```

### Example 2

```text
Input:
s = "abc1111"

Distinct digits:
1

Second largest does not exist.

Output:
-1
```

### Example 3

```text
Input:
s = "ck077"

Digits:
0, 7, 7

Distinct digits:
0, 7

Largest = 7
Second Largest = 0

Output:
0
```

---

# Core Concept ⭐

Question ka main point hai:

> **Second largest DISTINCT digit find karna hai.**

Is problem ko solve karne ke do important approaches hain:

### Method 1 — Array + Sort

```text
String
   ↓
Extract digits
   ↓
Store in vector
   ↓
Sort descending
   ↓
Skip duplicate largest
   ↓
Return next different digit
```

### Method 2 — Two Variables ⭐

```text
String
   ↓
Extract each digit
   ↓
Maintain:
largest
second
   ↓
Update while traversing
   ↓
Return second
```

**Method 2 better hai** because sorting ki zarurat nahi hai.

---

# Method 1: Vector + Sorting

Your code:

```cpp
class Solution {
public:
    int secondHighest(string s) {
        
        vector<int> arr;

        for(int i = 0; i < s.size(); i++) {
            if(isdigit(s[i])) {
                arr.push_back(s[i] - '0');
            }
        }

        sort(arr.rbegin(), arr.rend());

        // duplicate remove
        for(int i = 1; i < arr.size(); i++) {
            if(arr[i] != arr[0]) {
                return arr[i];
            }
        }

        return -1;
    }
};
```

---

# Method 1 Explanation 🔍

## Step 1: Vector create

```cpp
vector<int> arr;
```

Isme hum string ke saare digits store karenge.

Example:

```text
s = "dfa12321afd"
```

After extraction:

```text
arr = [1,2,3,2,1]
```

---

## Step 2: String traverse

```cpp
for(int i = 0; i < s.size(); i++)
```

Har character check karenge.

```text
d → letter ❌
f → letter ❌
a → letter ❌
1 → digit ✅
2 → digit ✅
3 → digit ✅
...
```

---

## Step 3: Check digit

```cpp
if(isdigit(s[i]))
```

`isdigit()` check karta hai ki character digit hai ya nahi.

Example:

```text
isdigit('5') → true
isdigit('a') → false
```

---

## Step 4: Character → Integer

```cpp
s[i] - '0'
```

Example:

```text
'7' - '0' = 7
'3' - '0' = 3
```

So:

```cpp
arr.push_back(s[i] - '0');
```

digit ko integer ke form me vector me store karta hai.

---

# Step 5: Descending Sort

```cpp
sort(arr.rbegin(), arr.rend());
```

Normally:

```cpp
sort(arr.begin(), arr.end());
```

ascending sort karta hai.

Example:

```text
[1,2,3,2,1]
```

becomes:

```text
[1,1,2,2,3]
```

But:

```cpp
sort(arr.rbegin(), arr.rend());
```

descending:

```text
[3,2,2,1,1]
```

---

# Step 6: Duplicate Skip

Sorted array:

```text
[3,2,2,1,1]
 ↑
largest
```

We don't want another `3`.

So:

```cpp
for(int i = 1; i < arr.size(); i++)
```

`i=1` se start karte hain because:

```text
arr[0] = largest
```

Then:

```cpp
if(arr[i] != arr[0])
```

Jaise:

```text
arr[1] = 2
arr[0] = 3

2 != 3 ✅
```

Therefore:

```cpp
return arr[i];
```

Answer = `2`.

---

# Method 1 Dry Run 🔥

Take:

```text
s = "dfa12321afd"
```

### Step 1 — Extract digits

```text
d → skip
f → skip
a → skip
1 → add
2 → add
3 → add
2 → add
1 → add
a → skip
f → skip
d → skip
```

Vector:

```text
arr = [1,2,3,2,1]
```

### Step 2 — Sort descending

```text
arr = [3,2,2,1,1]
```

### Step 3 — Find second distinct

```text
i = 1

arr[1] = 2
arr[0] = 3

2 != 3
```

Return:

```text
2
```

---

# Method 1 Complexity

Let `n = s.size()`.

Extract digits:

```text
O(n)
```

Sorting:

```text
O(n log n)
```

Finding second:

```text
O(n)
```

Overall:

```text
Time = O(n log n)
Space = O(n)
```

---

# Method 2: Two Variables ⭐⭐⭐

Your second solution:

```cpp
class Solution {
public:
    int secondHighest(string s) {
        
        int largest = -1;
        int second = -1;

        for(int i = 0; i < s.size(); i++) {
            
            if(isdigit(s[i])) {
                int digit = s[i] - '0';

                if(digit > largest) {
                    second = largest;
                    largest = digit;
                }
                else if(digit > second && digit != largest) {
                    second = digit;
                }
            }
        }

        return second;
    }
};
```

This is the **better approach** for this problem.

Why?

Because hume actually sort karne ki zarurat hi nahi hai.

Hum sirf:

```text
largest
second largest
```

maintain kar sakte hain.

---

# Core Idea of Method 2 ⭐

Hum do variables maintain karenge:

```cpp
int largest = -1;
int second = -1;
```

Initially:

```text
largest = -1
second  = -1
```

Har digit ke liye 3 possibilities hain.

### Case 1: Digit > largest

```text
digit > largest
```

Then:

```text
second = largest
largest = digit
```

Because old largest ab second largest ban jayega.

---

### Case 2: Digit is between largest and second

```text
digit > second && digit != largest
```

Then:

```text
second = digit;
```

---

### Case 3: Digit already largest hai

```text
digit == largest
```

Kuch nahi karna.

Because question asks for **distinct** second largest.

---

# Most Important Logic ⭐⭐⭐

```cpp
if(digit > largest) {
    second = largest;
    largest = digit;
}
```

Suppose:

```text
largest = 7
second = 5
```

Aur new digit:

```text
9
```

Then:

```text
9 > 7
```

So:

```text
second = 7
largest = 9
```

New state:

```text
largest = 9
second = 7
```

---

# Why `digit != largest`?

This condition is extremely important:

```cpp
digit != largest
```

Because duplicate largest ko second largest nahi banana hai.

Suppose:

```text
digits = 9 9 7
```

First `9`:

```text
largest = 9
second = -1
```

Second `9`:

```text
digit = 9
```

If we didn't check:

```cpp
digit != largest
```

then duplicate `9` ko `second` bana sakte the.

But:

```text
Distinct digits = 9,7
```

So second largest is:

```text
7
```

not `9`.

---

# Detailed Dry Run 🔥🔥

Let's take:

```text
s = "dfa12321afd"
```

Digits are:

```text
1 2 3 2 1
```

Initial:

```text
largest = -1
second  = -1
```

### Digit = 1

Check:

```text
1 > -1 ✅
```

So:

```text
second = -1
largest = 1
```

State:

| digit | largest | second |
| ----: | ------: | -----: |
|     1 |       1 |     -1 |

---

### Digit = 2

```text
2 > 1 ✅
```

Therefore:

```text
second = 1
largest = 2
```

State:

| digit | largest | second |
| ----: | ------: | -----: |
|     2 |       2 |      1 |

---

### Digit = 3

```text
3 > 2 ✅
```

Therefore:

```text
second = 2
largest = 3
```

State:

| digit | largest | second |
| ----: | ------: | -----: |
|     3 |       3 |      2 |

---

### Digit = 2

Check:

```text
2 > largest(3) ❌
```

Second condition:

```text
2 > second(2) ❌
```

So nothing changes.

```text
largest = 3
second = 2
```

---

### Digit = 1

```text
1 > 3 ❌
1 > 2 ❌
```

Nothing changes.

Final:

```text
largest = 3
second = 2
```

Return:

```text
2
```

---

# Important Dry Run: Duplicate Largest ⭐

Take:

```text
s = "99987"
```

Digits:

```text
9 9 9 8 7
```

Initial:

```text
largest = -1
second = -1
```

### First 9

```text
9 > -1
```

```text
largest = 9
second = -1
```

### Second 9

```text
9 > 9 ❌
```

And:

```text
9 > -1
```

but:

```text
digit != largest
9 != 9 ❌
```

So ignore.

Same for third `9`.

### 8

```text
8 > 9 ❌
8 > -1 ✅
8 != 9 ✅
```

Therefore:

```text
second = 8
```

### 7

```text
7 > 8 ❌
```

No change.

Final:

```text
largest = 9
second = 8
```

Answer:

```text
8
```

---

# Important Dry Run: New Largest Appears Later

Take:

```text
s = "12394"
```

Digits:

```text
1 2 3 9 4
```

Track:

```text
1 → largest=1, second=-1

2 → largest=2, second=1

3 → largest=3, second=2

9 → largest=9, second=3

4 → largest=9, second=4
```

Final:

```text
largest = 9
second = 4
```

Answer:

```text
4
```

Notice when `9` came:

```cpp
second = largest;
```

Old largest `3` automatically became second.

---

# Method 1 vs Method 2 🆚

| Feature             | Method 1         | Method 2      |
| ------------------- | ---------------- | ------------- |
| Technique           | Vector + Sorting | Two variables |
| Time                | O(n log n)       | **O(n)**      |
| Space               | O(n)             | **O(1)**      |
| Sorting             | Required         | ❌             |
| Easy to understand  | ⭐⭐⭐⭐             | ⭐⭐⭐⭐⭐         |
| Interview preferred | Good             | **Better**    |

### My Recommendation

For learning:

```text
Method 1 → understand sorting approach
Method 2 → remember/use in interview
```

Method 2 is the **optimal solution**.

