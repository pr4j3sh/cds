# **Static Arrays in DSA (C++)**

Static arrays are one of the most fundamental data structures in DSA. Before moving to dynamic arrays, vectors, hash maps, and more advanced algorithms, you should understand how arrays work at the memory level.

I'll cover the fundamentals, memory allocation, operations, complexity, pointer relationships, common interview patterns, and LeetCode problems.

# **1. What is a Static Array?**

A **static array** is a collection of elements of the same data type stored in contiguous memory locations, with a fixed size.

Example:

```
int arr[5] = {10, 20, 30, 40, 50};
```

Visual representation:

**Array:&#x20;**`arr[5]`

5 elements

**10**

[0]

**20**

[1]

**30**

[2]

**40**

[3]

**50**

[4]

Each element occupies a contiguous memory location.

Important properties:

- Fixed size after declaration.
- Stores elements of the same type.
- Contiguous memory allocation.
- Supports direct/random access using indices.
- Indexing starts at zero in C++.
- Elements are accessed in O(1) time.

# **2. Memory Representation**

This is particularly important for understanding why array operations have their respective time complexities.

Consider:

```
int arr[5] = {10, 20, 30, 40, 50};
```

Suppose the base address of the array is `1000` and each integer occupies 4 bytes.

**Memory layout**

**10**

Index: 0

Address: 1000

**20**

Index: 1

Address: 1004

**30**

Index: 2

Address: 1008

**40**

Index: 3

Address: 1012

**50**

Index: 4

Address: 1016

The address of any element is calculated using:

\\[ Address(arr[i]) = BaseAddress + i \times sizeof(type) \\]

For example:

\\[ Address(arr[3]) = 1000 + 3 \times 4 = 1012 \\]

This is why accessing an array element takes O(1) time.

The computer doesn't need to traverse previous elements.

# **3. Declaring and Initializing Arrays**

### **A. Declaration**

```
int arr[5];
```

Creates an array of five integers.

For a local uninitialized array, the values are indeterminate. Do not assume they are zero.

### **B. Initialization**

```
int arr[5] = {1, 2, 3, 4, 5};
```

### **C. Partial initialization**

```
int arr[5] = {1, 2};
```

Remaining elements are initialized to zero.

```
[1, 2, 0, 0, 0]
```

### **D. Initialize everything to zero**

```
int arr[5] = {};
```

### **E. Let compiler infer size**

```
int arr[] = {10, 20, 30, 40};
```

The compiler determines the size as 4.

### **F. Character arrays**

```
char arr[] = {'h', 'e', 'l', 'l', 'o', '\0'};
```

Or:

```
char arr[] = "hello";
```

The string literal version automatically includes the null terminator.

# **4. Accessing and Updating Elements**

### **Access**

```
int arr[] = {10, 20, 30, 40};

cout << arr[2]; // 30
```

### **Update**

```
arr[2] = 100;
```

Now:

```
[10, 20, 100, 40]
```

Both operations take O(1).

**Important:** C++ built-in arrays do not perform bounds checking.

```
int arr[5];

cout << arr[10]; // Undefined behavior
```

This is an invalid memory access.

# **5. Traversing an Array**

There are multiple ways to traverse an array.

### **A. Traditional for loop**

```
for (int i = 0; i < 5; i++) {
    cout << arr[i] << " ";
}
```

### **B. Range-based for loop**

```
for (int x : arr) {
    cout << x << " ";
}
```

### **C. While loop**

```
int i = 0;

while (i < 5) {
    cout << arr[i] << " ";
    i++;
}
```

All take O(n) time.

# **6. Array Operations and Their Complexity**

Let's understand the most common operations.

| Operation                      | Time complexity              |
| ------------------------------ | ---------------------------- |
| Access by index                | O(1)                         |
| Update by index                | O(1)                         |
| Traversal                      | O(n)                         |
| Search (unsorted)              | O(n)                         |
| Search (sorted)                | O(log n) using binary search |
| Insert at beginning            | O(n)                         |
| Insert at end, if space exists | O(1)                         |
| Delete at beginning            | O(n)                         |
| Delete at end                  | O(1)                         |
| Reverse                        | O(n)                         |

### **Why is insertion at the beginning O(n)?**

Consider:

```
[10, 20, 30, 40, _]
```

You want to insert `5` at index 0.

All existing elements must shift one position right.

```
[5, 10, 20, 30, 40]
```

That requires O(n) operations.

### **Why is insertion at the end O(1)?**

If the array has available capacity:

```
[10, 20, 30, 40, _]
```

You can directly place `50` at index 4.

```
arr[4] = 50;
```

No shifting is required.

Remember that built-in static arrays cannot grow beyond their declared size.

# **7. Searching Algorithms**

Two important searching algorithms are used with arrays.

## **A. Linear Search**

Works on both sorted and unsorted arrays.

```
int linearSearch(int arr[], int n, int target) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            return i;
        }
    }

    return -1;
}
```

Example:

```
[10, 30, 20, 50, 40]
```

Search for `50`.

You check:

```
10 -> 30 -> 20 -> 50
```

Time complexity:

- Best: O(1)
- Worst: O(n)
- Space: O(1)

## **B. Binary Search**

Works on sorted arrays.

```
[10, 20, 30, 40, 50, 60, 70]
```

Search for `60`.

Instead of checking every element, repeatedly divide the search space into half.

[File:Binary Search Example.png - Wikimedia Commons](https://images.openai.com/static-rsc-4/9ksMfqab1fO2jo8YFGyWL8fotsjTf1zyi40E_QIFs8nLj9UltzSd7fRUQ7KO-FYgX4ceeTf3Dq6EhDz_se2JIa3lcwjqmdiKyiL5o14lZbL5qjB21V7Mjl0wdSa7abDSK0UxI_dzNATlrCpk6M1VFw416TSlqqp7J8YwIEOhDGM?purpose=inline)

[commons.wikimedia.org](https://commons.wikimedia.org/wiki/File%3ABinary_Search_Example.png?utm_source=chatgpt.com)

Implementation:

```
int binarySearch(int arr[], int n, int target) {
    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target) {
            return mid;
        }
        else if (arr[mid] < target) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    return -1;
}
```

Time complexity: O(log n).

Space complexity: O(1).

**Important:** Always use:

```
int mid = low + (high - low) / 2;
```

Rather than:

```
int mid = (low + high) / 2;
```

The first avoids potential integer overflow.

# **8. Common Array Manipulation Techniques**

These are extremely important for DSA interviews.

## **A. Reversing an Array**

Before:

```
[10, 20, 30, 40, 50]
```

After:

```
[50, 40, 30, 20, 10]
```

Use two pointers.

[Day 2: Reverse an array using two pointer approach - Gangadhar Panda - Medium](https://images.openai.com/static-rsc-4/2JdB0mt4W8oT2rNXHTKN-_fWhhf8y8dv-m7ZsoLGHTAWfql0Q6jGqZST43kDDxa-m8bvc63H35-N4suI-DKQjia9hB-IvBE678izzPbWkwCGCpAKKrQ-MPoheiXgGwJMrlpxuVgjV2TVqPlQ364syXrZsHNxZFBMW2YnXSBLN4E?purpose=inline)

[medium.com](https://medium.com/%40gangadharucet/reverse-an-array-using-two-pointer-approach-59fb998efb79?utm_source=chatgpt.com)

```
void reverseArray(int arr[], int n) {
    int left = 0;
    int right = n - 1;

    while (left < right) {
        swap(arr[left], arr[right]);

        left++;
        right--;
    }
}
```

Time: O(n).

Space: O(1).

## **B. Finding Minimum and Maximum**

```
pair<int, int> findMinMax(int arr[], int n) {
    int mn = arr[0];
    int mx = arr[0];

    for (int i = 1; i < n; i++) {
        mn = min(mn, arr[i]);
        mx = max(mx, arr[i]);
    }

    return {mn, mx};
}
```

Time: O(n).

Space: O(1).

## **C. Finding Second Largest Element**

```
int secondLargest(int arr[], int n) {
    int largest = INT_MIN;
    int second = INT_MIN;

    for (int i = 0; i < n; i++) {
        if (arr[i] > largest) {
            second = largest;
            largest = arr[i];
        }
        else if (arr[i] > second && arr[i] != largest) {
            second = arr[i];
        }
    }

    return second == INT_MIN ? -1 : second;
}
```

Time: O(n).

Space: O(1).

This assumes the array contains ordinary integer values and uses `-1` to indicate that no second distinct maximum exists.

## **D. Rotating an Array**

Example: Rotate right by 2.

```
Before: [1, 2, 3, 4, 5]
After:  [4, 5, 1, 2, 3]
```

The reversal algorithm is an efficient approach.

```
void rotate(int arr[], int n, int k) {
    if (n == 0) return;

    k %= n;

    reverse(arr, arr + n);
    reverse(arr, arr + k);
    reverse(arr + k, arr + n);
}
```

Time: O(n).

Space: O(1).

This uses the standard C++ algorithm `reverse()`.

# **9. Important DSA Patterns Using Arrays**

This is probably the most important section for interview preparation.

Most array problems can be approached using a few recurring techniques.

## **Pattern 1: Two Pointers**

Maintain two indices that move through the array.

[LeetCode was HARD until I Learned these 15 Patterns](https://images.openai.com/static-rsc-4/HYzN4cNGQf_bQFkem8P2HZDUV0ZCvyNuv6pHDzKizvOe-7icVBQtLuYBVJwnJYjdEc6laQujK0IJr9JHJLJsTA_C4hy6OZpcnswvxpYJFmMR6uE1mi2hAiQcrcH66OgKuNz_98Hw83658bwfRM_RzDTkkz4n4ZgeKqWnJ9OQlcU?purpose=inline)

[blog.algomaster.io](https://blog.algomaster.io/p/15-leetcode-patterns?utm_source=chatgpt.com)

Example: Two Sum II (sorted array).

```
vector<int> twoSum(vector<int>& nums, int target) {
    int left = 0;
    int right = nums.size() - 1;

    while (left < right) {
        int sum = nums[left] + nums[right];

        if (sum == target) {
            return {left + 1, right + 1};
        }

        if (sum < target) {
            left++;
        } else {
            right--;
        }
    }

    return {};
}
```

Time: O(n).

Typical applications:

- Pair sum in sorted arrays.
- Removing duplicates.
- Reversing arrays.
- Container With Most Water.
- Three Sum (with sorting).

## **Pattern 2: Sliding Window**

Used when a problem involves contiguous subarrays or substrings.

Example:

```
[2, 1, 5, 1, 3, 2]
```

Find the maximum sum of a subarray of size 3.

Instead of calculating every window from scratch:

```
Window 1: 2 + 1 + 5 = 8
Window 2: 1 + 5 + 1 = 7
Window 3: 5 + 1 + 3 = 9
Window 4: 1 + 3 + 2 = 6
```

Slide the window by removing the left element and adding the next right element.

```
int maxSum(vector<int>& nums, int k) {
    int sum = 0;
    int ans = INT_MIN;

    for (int i = 0; i < nums.size(); i++) {
        sum += nums[i];

        if (i >= k - 1) {
            ans = max(ans, sum);
            sum -= nums[i - k + 1];
        }
    }

    return ans;
}
```

Time: O(n).

Space: O(1).

[Learn Sliding Window Without Confusion | DSA Made Simple | by A Curious Coder | Medium](https://images.openai.com/static-rsc-4/jacNoV3YFQMWdjc4REdkUfpiOBPAjHBo9uwcuOoIPz7kKmFl11M_9iuFFrxPfaKMOpKQKNtmnuCJ2glFgc2Q0cd0FUdlRUVkvcCse9N-eX78_eJP8tb-5DntQA2-EjC0RtvarJdhU5QoMs2RRcmFUylkIebj48wIFpvlSvBtbco?purpose=inline)

[medium.com](https://medium.com/%40A_Curious_Coder/learn-sliding-window-without-confusion-dsa-made-simple-e7d68bf7deb1?utm_source=chatgpt.com)

## **Pattern 3: Prefix Sum**

Prefix sum stores cumulative sums.

Original array:

```
[2, 4, 1, 5, 3]
```

Prefix sum:

```
[2, 6, 7, 12, 15]
```

Implementation:

```
vector<int> prefixSum(vector<int>& nums) {
    vector<int> prefix(nums.size());

    prefix[0] = nums[0];

    for (int i = 1; i < nums.size(); i++) {
        prefix[i] = prefix[i - 1] + nums[i];
    }

    return prefix;
}
```

To calculate the sum from index `l` to `r`:

\\[ sum(l,r) = prefix[r] - prefix[l-1] \\]

When `l == 0`, simply use `prefix[r]`.

Applications:

- Range sum queries.
- Subarray sum problems.
- Equilibrium index.
- Difference arrays.

## **Pattern 4: Kadane's Algorithm**

Used to find the maximum sum contiguous subarray.

Example:

```
[-2, 1, -3, 4, -1, 2, 1, -5, 4]
```

Answer:

```
[4, -1, 2, 1] = 6
```

Implementation:

```
int maxSubArray(vector<int>& nums) {
    int curr = nums[0];
    int ans = nums[0];

    for (int i = 1; i < nums.size(); i++) {
        curr = max(nums[i], curr + nums[i]);
        ans = max(ans, curr);
    }

    return ans;
}
```

Time: O(n).

Space: O(1).

## **Pattern 5: Hashing / Frequency Counting**

Use a hash map to count occurrences.

```
unordered_map<int, int> freq;

for (int x : nums) {
    freq[x]++;
}
```

Useful for:

- Finding duplicates.
- Frequency queries.
- Two Sum.
- Majority Element.
- Counting subarrays with a given sum.

## **Pattern 6: Binary Search on Answer**

This is a more advanced pattern.

Sometimes you're not searching for an element. You're searching for the minimum or maximum possible answer.

Examples:

- Minimum capacity to ship packages.
- Allocate books.
- Koko Eating Bananas.
- Split Array Largest Sum.

The common idea is a monotonic condition that lets you eliminate half the possible answers.

# **10. Static Arrays vs Dynamic Arrays vs Vectors**

These concepts are often confused.

| Feature          | Static Array         | Dynamic Array             | C++ Vector       |
| ---------------- | -------------------- | ------------------------- | ---------------- |
| Size             | Fixed                | Resizable                 | Resizable        |
| Memory           | Contiguous           | Contiguous                | Contiguous       |
| Random access    | O(1)                 | O(1)                      | O(1)             |
| Insertion at end | Only within capacity | Depends on implementation | Amortized O(1)   |
| Resizing         | No                   | Yes                       | Yes              |
| Bounds checking  | No                   | Depends                   | `at()` available |

Example:

```
int arr[5];                  // Static array

int* dynamicArr = new int[5]; // Dynamic allocation

vector<int> nums;            // Dynamic array abstraction
```

Remember to release manually allocated memory:

```
delete[] dynamicArr;
```

In modern C++, prefer `std::vector` or `std::array` over manually managed dynamic memory.

### **What about&#x20;**`std::array`**?**

C++ also provides:

```
#include <array>

array<int, 5> nums = {1, 2, 3, 4, 5};
```

It has a fixed size like a built-in array but provides useful standard-library features.

For DSA, you'll frequently encounter both `int arr[]` and `vector<int>`.

# **11. Important Array Interview Problems**

Here is a progression of LeetCode problems worth solving.

## **Level 1: Fundamentals**

Beginner

| Problem                             | Link                                                                                               |
| ----------------------------------- | -------------------------------------------------------------------------------------------------- |
| Two Sum                             | [LC 1](https://leetcode.com/problems/two-sum/?utm_source=chatgpt.com)                              |
| Remove Duplicates from Sorted Array | [LC 26](https://leetcode.com/problems/remove-duplicates-from-sorted-array/?utm_source=chatgpt.com) |
| Remove Element                      | [LC 27](https://leetcode.com/problems/remove-element/?utm_source=chatgpt.com)                      |
| Search Insert Position              | [LC 35](https://leetcode.com/problems/search-insert-position/?utm_source=chatgpt.com)              |
| Maximum Subarray                    | [LC 53](https://leetcode.com/problems/maximum-subarray/?utm_source=chatgpt.com)                    |
| Best Time to Buy and Sell Stock     | [LC 121](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/?utm_source=chatgpt.com)    |

## **Level 2: Intermediate**

| Problem                      | Link                                                                                         |
| ---------------------------- | -------------------------------------------------------------------------------------------- |
| Product of Array Except Self | [LC 238](https://leetcode.com/problems/product-of-array-except-self/?utm_source=chatgpt.com) |
| Maximum Product Subarray     | [LC 152](https://leetcode.com/problems/maximum-product-subarray/?utm_source=chatgpt.com)     |
| 3Sum                         | [LC 15](https://leetcode.com/problems/3sum/?utm_source=chatgpt.com)                          |
| Container With Most Water    | [LC 11](https://leetcode.com/problems/container-with-most-water/?utm_source=chatgpt.com)     |
| Subarray Sum Equals K        | [LC 560](https://leetcode.com/problems/subarray-sum-equals-k/?utm_source=chatgpt.com)        |
| Sort Colors                  | [LC 75](https://leetcode.com/problems/sort-colors/?utm_source=chatgpt.com)                   |
| Rotate Array                 | [LC 189](https://leetcode.com/problems/rotate-array/?utm_source=chatgpt.com)                 |

## **Level 3: Advanced**

| Problem                     | Link                                                                                      |
| --------------------------- | ----------------------------------------------------------------------------------------- |
| First Missing Positive      | [LC 41](https://leetcode.com/problems/first-missing-positive/?utm_source=chatgpt.com)     |
| Trapping Rain Water         | [LC 42](https://leetcode.com/problems/trapping-rain-water/?utm_source=chatgpt.com)        |
| Median of Two Sorted Arrays | [LC 4](https://leetcode.com/problems/median-of-two-sorted-arrays/?utm_source=chatgpt.com) |
| Split Array Largest Sum     | [LC 410](https://leetcode.com/problems/split-array-largest-sum/?utm_source=chatgpt.com)   |
| Sliding Window Maximum      | [LC 239](https://leetcode.com/problems/sliding-window-maximum/?utm_source=chatgpt.com)    |

# **12. Quick Revision Cheat Sheet**

| Concept                    | Complexity   |
| -------------------------- | ------------ |
| Array access               | O(1)         |
| Linear search              | O(n)         |
| Binary search              | O(log n)     |
| Traversal                  | O(n)         |
| Reversal                   | O(n)         |
| Two pointers               | Usually O(n) |
| Sliding window             | Usually O(n) |
| Prefix sum construction    | O(n)         |
| Kadane's algorithm         | O(n)         |
| Sorting (comparison-based) | O(n log n)   |

# **13. Test Your Understanding**

Let's check whether you understand the underlying concepts rather than just memorizing code.

**Array knowledge check**

1 / 5

**Why does accessing arr[4] take O(1)?**

Because arrays use pointers to traverse

Because elements are stored contiguously

Because arrays are sorted

Because arrays use hashing

Previous

Check answer

Score: 0 / 0 attempted

## **My recommended learning order**

Since you're also studying linked lists, I'd suggest mastering arrays in this sequence:

1. Array fundamentals and memory representation.
2. Two pointers.
3. Sliding window.
4. Prefix sums.
5. Kadane's algorithm.
6. Hashing and frequency counting.
7. Binary search.
8. Binary search on answer.
9. Advanced array problems.

**One important interview tip:** Learn to identify the pattern before writing code. Recognizing that a problem is a sliding-window or two-pointer problem is often more valuable than memorizing ten individual solutions.
