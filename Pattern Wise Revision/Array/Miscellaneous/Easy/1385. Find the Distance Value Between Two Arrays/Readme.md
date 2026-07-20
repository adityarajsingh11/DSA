# 📝 LeetCode 1385 – Find the Distance Value Between Two Arrays 

**Problem Link:**
[LeetCode 1385 – Find the Distance Value Between Two Arrays](https://leetcode.com/problems/find-the-distance-value-between-two-arrays/?utm_source=chatgpt.com)

---

# 📌 Problem Summary

You are given:

* `arr1`
* `arr2`
* Integer `d`

For every element in `arr1`, check whether there exists **any** element in `arr2` whose absolute difference is **less than or equal to `d`**.

If **no such element exists**, count that element.

Return the total count.

---

# Example

**Input**

```text
arr1 = [4,5,8]
arr2 = [10,9,1,8]
d = 2
```

Output

```text
2
```

---

# Important Condition

Question gives

```text
|arr1[i] - arr2[j]| <= d
```

We can rewrite it as

```text
arr1[i] - d <= arr2[j] <= arr1[i] + d
```

This converts the problem into **Range Searching**.

---

# 🎯 Danger Zone Concept (Most Important)

Suppose

```text
x = arr1[i]
```

Then the range becomes

```text
x-d ---------------- x ---------------- x+d
```

This is called the **Danger Zone**.

Any element of `arr2` inside this range will reject `x`.

---

## Rule

### If any element lies inside the danger zone

```text
x-d --------- value --------- x+d
```

❌ Reject

Do NOT count this element.

---

### If no element lies inside the danger zone

```text
x-d ---------------------- x+d

(No element)
```

✅ Count this element.

---

# Example 1

```text
arr1 = [7]

arr2 = [1,8,9,10]

d = 2
```

Danger Zone

```text
5 ---------------- 7 ---------------- 9
```

arr2

```text
1   8   9   10
```

Inside danger zone

```text
8
9
```

Reject

Answer

```text
0
```

---

# Example 2

```text
arr1=[4]

arr2=[1,8,9,10]

d=2
```

Danger Zone

```text
2 ---------------- 4 ---------------- 6
```

arr2

```text
1   8   9   10
```

No element inside range.

Count

Answer

```text
1
```

---

# Brute Force Idea

For every element of arr1

Check every element of arr2

If

```text
|arr1[i]-arr2[j]|<=d
```

Reject.

Otherwise

Count.


## Brute Force Code

```cpp
class Solution {
public:
    int findTheDistanceValue(vector<int>& arr1, vector<int>& arr2, int d) {

        int count = 0;

        for(int i = 0; i < arr1.size(); i++) {

            bool found = false;

            for(int j = 0; j < arr2.size(); j++) {

                if(abs(arr1[i]-arr2[j])<=d){
                    found=true;
                    break;
                }
            }

            if(!found)
                count++;
        }

        return count;
    }
};
```

---

# Complexity

Time

```text
O(N × M)
```

Space

```text
O(1)
```

---

# How to Think About Optimization

Question

```text
For every element

Search arr2
```

Searching linearly takes

```text
O(M)
```

Can we search faster?

Yes.

Sort arr2.

Then use Binary Search.

---

# Why Sort?

Suppose

```text
arr2

10 9 1 8
```

Sort

```text
1 8 9 10
```

Now instead of checking every element,

search the range directly.

---

# Binary Search Idea

Need

```text
x-d <= value <= x+d
```

Instead of finding every element,

find the **first element**

```text
>= x-d
```

This is called

```text
Lower Bound
```

---

# Lower Bound

Binary Search returns

```text
First element

>= (x-d)
```

Suppose

```text
arr2

1 8 9 10
```

Need

```text
>=5
```

Answer

```text
8
```


## Why Only One Check?

Suppose

Need

```text
5<=value<=9
```

Binary Search gives

```text
8
```

Now simply check

```text
8<=9
```

Yes

Reject.

### Another case

Need

```text
2<=value<=6
```

Binary Search gives

```text
8
```

Check

```text
8<=6
```

False

Count.

---

# Understanding This Line

```cpp
if(low == arr2.size() || arr2[low] > x+d)
    ans++;
```


## Case 1

```cpp
low==arr2.size()
```

Means

No element

```text
>=x-d
```

exists.

Therefore

Danger Zone is empty.

Count.


## Case 2

```cpp
arr2[low]>x+d
```

Means

First element

```text
>=x-d
```

is already outside the danger zone.

Again

Danger Zone is empty.

Count.



#### Otherwise

There exists an element inside

```text
x-d -------- x -------- x+d
```

Reject.

---

# Binary Search Code (Without `lower_bound()`)

```cpp
class Solution {
public:
    int findTheDistanceValue(vector<int>& arr1, vector<int>& arr2, int d) {

        sort(arr2.begin(), arr2.end());

        int ans = 0;

        for(int x : arr1){

            int low = 0;
            int high = arr2.size()-1;

            while(low<=high){

                int mid = low+(high-low)/2;

                if(arr2[mid] < x-d)
                    low = mid+1;

                else
                    high = mid-1;
            }

            if(low==arr2.size() || arr2[low]>x+d)
                ans++;
        }

        return ans;
    }
};
```

---

# Dry Run

Input

```text
arr1=[7]

arr2=[1,8,9,10]

d=2
```

Sort

```text
1 8 9 10
```

Need

```text
5<=value<=9
```

Binary Search

Returns

```text
8
```

Check

```text
8<=9
```

True

Reject.

Answer

```text
0
```

---

# Dry Run 2

Input

```text
arr1=[4]   Yaha arr1 k sirf ek element ka example liya baki k liye same ese hi check hoga 

arr2=[1,8,9,10]

d=2
```

Need

```text
2<=value<=6
```

Binary Search

Returns

```text
8
```

Check

```text
8<=6
```

False

Count.

Answer

```text
1
```

---

# Complexity

Sorting

```text
O(M log M)
```

Binary Search for every element

```text
O(N log M)
```

Overall

```text
O(M log M + N log M)
```

Space

```text
O(1)
```
