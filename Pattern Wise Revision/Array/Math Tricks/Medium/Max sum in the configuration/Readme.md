# Max Sum in Configuration

## Idea
We need to maximize:

Σ(i * arr[i])

by rotating the array.

Instead of recalculating the value for every rotation (`O(n²)`),  
we use a mathematical recurrence formula to get the next rotation value from the previous one in `O(1)` time.

Formula:

F(next) = F(curr) + arraySum - n * lastElement

This reduces the overall complexity to `O(n)`.

---

## Example

Input:

arr = [3, 1, 2, 8]

Initial value:

F(0) = (0*3) + (1*1) + (2*2) + (3*8)
     = 0 + 1 + 4 + 24
     = 29

This is the maximum value.

Output:

29

---

## Pattern
- Mathematical Recurrence
- Rotation Optimization
- Math Tricks

---

## Complexity
- Time: O(n)
- Space: O(1)

---

## Same Problem on LeetCode
LeetCode 396 - Rotate Function