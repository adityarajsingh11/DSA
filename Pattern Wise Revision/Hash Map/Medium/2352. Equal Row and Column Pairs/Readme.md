# Equal Row and Column Pairs (LeetCode 2352)

## Problem Summary

Given an `n × n` matrix `grid`, return the number of pairs `(row, column)` where:

```text
Row elements == Column elements
```

Element by element comparison is required.

---

## Example

Input:

```text
1 2 1
2 1 2
1 2 1
```

Rows:

```text
Row0 = [1,2,1]
Row1 = [2,1,2]
Row2 = [1,2,1]
```

Columns:

```text
Col0 = [1,2,1]
Col1 = [2,1,2]
Col2 = [1,2,1]
```

Matching Pairs:

```text
Row0 == Col0
Row0 == Col2
Row1 == Col1
Row2 == Col0
Row2 == Col2
```

Output:

```text
5
```


---

# Key Observation

Instead of comparing:

```text
Every Row
×

Every Column
```

which takes:

```text
O(n³)
```

Store every row in a HashMap/Map.

Then build every column and directly search it.

---

# Approach

## Step 1

Create a map.

```cpp
map<vector<int>, int> mp;
```

Store:

```text
Row Vector → Frequency
```

Example:

```text
[1,2,1] -> 2
[2,1,2] -> 1
```


## Step 2

Store every row.

```cpp
for(int i = 0; i < n; i++)
{
    mp[grid[i]]++;
}
```


## Step 3

Build every column.

```cpp
vector<int> temp;
```

```cpp
for(int row = 0; row < n; row++)
{
    temp.push_back(grid[row][col]);
}
```

Example:

```text
Column 0

1
2
1

↓

temp = [1,2,1]
```


## Step 4

Search in map.

```cpp
count += mp[temp];
```

If:

```text
temp = [1,2,1]
```

and

```text
mp[[1,2,1]] = 2
```

Then:

```text
count += 2
```

Because two rows are equal to this column.

---

# Dry Run

Input:

```text
1 2
2 1
```



## Store Rows

Map:

```text
[1,2] -> 1
[2,1] -> 1
```


## Column 0

Build:

```text
[1,2]
```

Search:

```cpp
mp[[1,2]]
```

Found:

```text
1
```

```text
count = 1
```



## Column 1

Build:

```text
[2,1]
```

Search:

```cpp
mp[[2,1]]
```

Found:

```text
1
```

```text
count = 2
```

Return:

```text
2
```

---

## Time Complexity

```text
O(n² log n)
```

* Store rows → `O(n²)`
* Build columns → `O(n²)`
* Map lookup → `O(log n)`


## Space Complexity

```text
O(n²)
```

Map stores all row vectors.


