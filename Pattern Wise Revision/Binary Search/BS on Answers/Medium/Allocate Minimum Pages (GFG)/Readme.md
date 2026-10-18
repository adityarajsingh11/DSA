# 📝 Allocate Minimum Pages (Book Allocation Problem) — GFG

[Allocate Minimum Pages — GeeksforGeeks](https://www.geeksforgeeks.org/problems/allocate-minimum-number-of-pages0937/1)

**Difficulty:** Medium
**Topic:** Binary Search on Answer, Greedy
**Pattern:** Minimize the maximum value

---

## Problem Statement

You are given an array `books[]`, where `books[i]` represents the number of pages in the `i-th` book. You are also given an integer `students`, representing the number of students.

Allocate all books among the students such that:

* Every student gets at least one book.
* Each student receives a **contiguous sequence of books**.
* Every book is allocated to exactly one student.
* The maximum number of pages assigned to any student is minimized.

If allocating books to every student is impossible, return `-1`.

### Example

```cpp
books = {12, 34, 67, 90};
students = 2;
```

**Output:**

```text
113
```

**Explanation:**

The optimal allocation is:

```text
Student 1 → [12, 34, 67] = 113 pages
Student 2 → [90]         = 90 pages
```

The maximum pages assigned to any student are:

```text
max(113, 90) = 113
```

Therefore, the answer is `113`.

---

## Understanding the Problem

Suppose:

```text
books = [12, 34, 67, 90]
students = 2
```

We have four books and two students.

Let's examine the possible allocations.

### Possibility 1

```text
Student 1 → [12]         = 12 pages
Student 2 → [34, 67, 90] = 191 pages
```

Maximum pages = `191`

### Possibility 2

```text
Student 1 → [12, 34] = 46 pages
Student 2 → [67, 90] = 157 pages
```

Maximum pages = `157`

### Possibility 3

```text
Student 1 → [12, 34, 67] = 113 pages
Student 2 → [90]         = 90 pages
```

Maximum pages = `113`

| Allocation | Student 1 | Student 2 | Maximum pages |
| ---------- | --------: | --------: | ------------: |
| 1          |        12 |       191 |           191 |
| 2          |        46 |       157 |           157 |
| 3          |       113 |        90 |       **113** |

We need to minimize the maximum pages:

```text
min(191, 157, 113) = 113
```

**Important:** The objective is not to distribute equal pages. The objective is to minimize the maximum pages assigned to any student.

---

# Approach: Binary Search on Answer

## Core Concept

Instead of directly distributing books in every possible way, we use **Binary Search on Answer**.

We search for the smallest possible maximum page limit.

For example, we ask:

* Can we allocate books if each student can receive at most `100` pages?
* Can we allocate books if each student can receive at most `120` pages?
* Can we allocate books if each student can receive at most `150` pages?

If a limit is possible, we try a smaller limit.

If a limit is impossible, we try a larger limit.

This works because **if a page limit is possible, every larger limit is also possible**.

### Step 1: Find the Search Space

We need to determine the minimum and maximum possible answers.

**Minimum possible answer:**

```cpp
s = max(books);
```

For our example:

```text
books = [12, 34, 67, 90]

s = 90
```

Why?

The book containing `90` pages must be allocated to some student. Therefore, the maximum page limit cannot be smaller than `90`.

**Maximum possible answer:**

```cpp
e = sum(books);
```

For our example:

```text
e = 12 + 34 + 67 + 90
e = 203
```

In the worst case, one student could receive all the books.

Therefore:

```text
Search space: [90, 203]
```

Visual representation:

```text
90 ------------------------------------ 203
^                                        ^
s                                        e
Minimum possible answer                  Maximum possible answer
```

Our task is to find the smallest feasible value in this range.


## Step 2: Calculate the Middle Value

```cpp
long long mid = s + (e - s) / 2;
```

Initially:

```text
s = 90
e = 203
```

Therefore:

```text
mid = 90 + (203 - 90) / 2
mid = 146
```

Now we ask:

**Can we allocate all books to two students such that neither student receives more than 146 pages?**

To answer this, we use the helper function `ispossible()`.

---

# Understanding the `ispossible()` Function

### Code

```cpp
bool ispossible(vector<int>& books, int n, int students, long long mid) {
    int studentCount = 1;
    long long pagesum = 0;

    for (int i = 0; i < n; i++) {
        if (books[i] > mid)
            return false;

        if (pagesum + books[i] <= mid) {
            pagesum += books[i];
        }
        else {
            studentCount++;

            if (studentCount > students)
                return false;

            pagesum = books[i];
        }
    }

    return true;
}
```

### What does this function do?

It checks whether all books can be allocated while keeping the pages assigned to each student at or below `mid`.

Variables:

| Variable       | Meaning                               |
| -------------- | ------------------------------------- |
| `studentCount` | Number of students currently required |
| `pagesum`      | Pages assigned to the current student |
| `mid`          | Maximum allowed pages per student     |

### Logic

**Case 1: A single book exceeds `mid`**

```cpp
if (books[i] > mid)
    return false;
```

If a book has more pages than the allowed limit, allocating that book is impossible.

**Case 2: The current student can take the book**

```cpp
if (pagesum + books[i] <= mid) {
    pagesum += books[i];
}
```

If adding the current book does not exceed `mid`, assign it to the current student.

**Case 3: The current student cannot take the book**

```cpp
else {
    studentCount++;

    if (studentCount > students)
        return false;

    pagesum = books[i];
}
```

We assign the current book to a new student.

If the number of required students exceeds the available students, the allocation is impossible.

Otherwise, the new student starts with the current book.

Finally:

```cpp
return true;
```

If all books are allocated without exceeding the student limit, the allocation is possible.

---

# Detailed Dry Run of `ispossible()`

Consider:

```text
books = [12, 34, 67, 90]
students = 2
mid = 113
```

Initial values:

```text
studentCount = 1
pagesum = 0
```

### Step 1: Book = 12

Check:

```text
pagesum + books[i] <= mid
0 + 12 <= 113
```

True.

```text
pagesum = 12
studentCount = 1
```

Allocation:

```text
Student 1 → [12] = 12 pages
```

### Step 2: Book = 34

Check:

```text
12 + 34 <= 113
46 <= 113
```

True.

```text
pagesum = 46
studentCount = 1
```

Allocation:

```text
Student 1 → [12, 34] = 46 pages
```

### Step 3: Book = 67

Check:

```text
46 + 67 <= 113
113 <= 113
```

True.

```text
pagesum = 113
studentCount = 1
```

Allocation:

```text
Student 1 → [12, 34, 67] = 113 pages
```

### Step 4: Book = 90

Check:

```text
113 + 90 <= 113
203 <= 113
```

False.

We need another student:

```cpp
studentCount++;
```

Now:

```text
studentCount = 2
```

Since:

```text
2 <= students
```

the allocation remains possible.

We assign the current book to the new student:

```cpp
pagesum = books[i];
```

Now:

```text
Student 1 → [12, 34, 67] = 113 pages
Student 2 → [90]         = 90 pages
```

All books are allocated using two students.

Therefore:

```cpp
return true;
```

**Conclusion:** A maximum page limit of `113` is possible.

---

# C++ Solution

```cpp
class Solution {
public:
    // Checks whether allocation is possible for the given page limit
    bool ispossible(vector<int>& books, int n, int students, long long mid) {
        int studentCount = 1;
        long long pagesum = 0;

        for (int i = 0; i < n; i++) {

            // One book itself exceeds the allowed limit
            if (books[i] > mid)
                return false;

            // Assign the book to the current student
            if (pagesum + books[i] <= mid) {
                pagesum += books[i];
            }
            else {
                // Allocate the book to a new student
                studentCount++;

                if (studentCount > students)
                    return false;

                pagesum = books[i];
            }
        }

        return true;
    }

    int findPages(vector<int>& books, int students) {
        int n = books.size();

        // More students than books: allocation is impossible
        if (students > n)
            return -1;

        long long s = 0, e = 0;

        // Minimum answer = maximum book pages
        // Maximum answer = sum of all pages
        for (int i = 0; i < n; i++) {
            s = max(s, (long long)books[i]);
            e += books[i];
        }

        long long ans = -1;

        while (s <= e) {
            long long mid = s + (e - s) / 2;

            if (ispossible(books, n, students, mid)) {
                ans = mid;
                e = mid - 1;  // Try to find a smaller answer
            }
            else {
                s = mid + 1;  // Need a larger page limit
            }
        }

        return (int)ans;
    }
};
```

---

# Dry Run of Binary Search

Given:

```text
books = [12, 34, 67, 90]
students = 2
```

Initial search space:

```text
s = 90
e = 203
ans = -1
```

### Iteration 1

Calculate:

```text
mid = 90 + (203 - 90) / 2
mid = 146
```

Allocation is possible:

```text
Student 1 → [12, 34, 67] = 113
Student 2 → [90]         = 90
```

Since `146` is possible, save it and try a smaller value.

```cpp
ans = 146;
e = 145;
```

### Iteration 2

```text
s = 90
e = 145

mid = 117
```

Allocation is possible:

```text
Student 1 → [12, 34, 67] = 113
Student 2 → [90]         = 90
```

Update:

```cpp
ans = 117;
e = 116;
```

### Iteration 3

```text
s = 90
e = 116

mid = 103
```

Allocation:

```text
Student 1 → [12, 34] = 46
Student 2 → [67]     = 67
```

The book with `90` pages still needs to be allocated, which requires a third student.

Therefore, `103` is impossible.

Update:

```cpp
s = 104;
```

### Iteration 4

```text
s = 104
e = 116

mid = 110
```

Allocation is impossible because the books cannot be distributed among two students with a maximum of `110` pages each.

Update:

```cpp
s = 111;
```

### Iteration 5

```text
s = 111
e = 116

mid = 113
```

Allocation is possible:

```text
Student 1 → [12, 34, 67] = 113
Student 2 → [90]         = 90
```

Update:

```cpp
ans = 113;
e = 112;
```

### Iteration 6

```text
s = 111
e = 112

mid = 111
```

Allocation is impossible because the first three books total `113` pages and the last two books total `157` pages. Two students cannot be assigned contiguous groups that both stay within `111` pages.

Update:

```cpp
s = 112;
```

### Iteration 7

```text
s = 112
e = 112

mid = 112
```

Allocation is impossible for the same reason: the first three books require `113` pages, while separating the last book leaves the second student with `157` pages.

Update:

```cpp
s = 113;
```

Now:

```text
s = 113
e = 112
```

Since `s > e`, binary search terminates.

The last feasible answer saved in `ans` is:

```text
113
```

### Dry Run Summary

| Iteration | `s` | `e` | `mid` | Possible? | Action                   |
| --------: | --: | --: | ----: | --------- | ------------------------ |
|         1 |  90 | 203 |   146 | Yes       | `ans = 146`, search left |
|         2 |  90 | 145 |   117 | Yes       | `ans = 117`, search left |
|         3 |  90 | 116 |   103 | No        | Search right             |
|         4 | 104 | 116 |   110 | No        | Search right             |
|         5 | 111 | 116 |   113 | Yes       | `ans = 113`, search left |
|         6 | 111 | 112 |   111 | No        | Search right             |
|         7 | 112 | 112 |   112 | No        | Search right             |

**Final Answer: `113`**

---

# Why Do We Update `s` and `e` This Way?

This is the most important binary search concept in this problem.

### Case 1: Allocation is possible

```cpp
if (ispossible(books, n, students, mid)) {
    ans = mid;
    e = mid - 1;
}
```

If `mid` works, it might not be the minimum possible answer.

Therefore:

1. Save the current answer.
2. Search the left half for a smaller feasible answer.

### Case 2: Allocation is impossible

```cpp
else {
    s = mid + 1;
}
```

If `mid` does not work, a smaller page limit will not work either.

Therefore, search the right half.

### Remember the Pattern

| Condition                  | Meaning                     | Action                      |
| -------------------------- | --------------------------- | --------------------------- |
| `ispossible(mid) == true`  | The page limit works        | Save answer and search left |
| `ispossible(mid) == false` | The page limit is too small | Search right                |

This is a classic **minimize the maximum** binary search pattern.

---

# Edge Cases

### Case 1: More students than books

```text
books = [10, 20]
students = 3
```

Every student must receive at least one book, but there are only two books.

Therefore:

```cpp
return -1;
```

### Case 2: One student

```text
books = [10, 20, 30]
students = 1
```

The only student must receive all books.

Answer:

```text
10 + 20 + 30 = 60
```

### Case 3: Every student gets one book

```text
books = [10, 20, 30]
students = 3
```

Each student gets exactly one book.

The maximum pages assigned to any student are:

```text
max(10, 20, 30) = 30
```

Answer:

```text
30
```

---

# Complexity Analysis

Let:

* `n` = number of books
* `S` = sum of all pages
* `M` = maximum number of pages in any book

**Time Complexity:**

```text
O(n × log(S - M + 1))
```

Explanation:

* The `ispossible()` function takes `O(n)` time.
* Binary search checks approximately `log(S - M + 1)` possible page limits.

**Auxiliary Space Complexity:**

```text
O(1)
```

We use only a constant number of extra variables.

