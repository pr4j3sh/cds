# **Dynamic Arrays in DSA (C++)**

Dynamic arrays are the natural next step after static arrays.

You already know that static arrays have a fixed size. Dynamic arrays solve that limitation by allowing the array to grow or shrink at runtime.

In C++, the most important implementation of a dynamic array is `std::vector`.

We'll cover the fundamentals, memory allocation, capacity management, internal implementation, time complexity, amortized analysis, common patterns, and interview problems.

# **1. What is a Dynamic Array?**

A dynamic array is a data structure that:

- Stores elements in contiguous memory.
- Allows its logical size to change at runtime.
- Supports constant-time random access.
- Allocates additional memory when its capacity is exhausted.

Example:

```
vector<int> nums;

nums.push_back(10);
nums.push_back(20);
nums.push_back(30);
```

Result:

```
[10, 20, 30]
```

Unlike a static array, you didn't have to decide the final size beforehand.

**Dynamic array visualization**

SIZE: 3

CAPACITY: 4

**10**

[0]

**20**

[1]

**30**

[2]

empty

[3]

Three elements are occupied, but memory for four elements is allocated.

This brings us to two extremely important concepts.

# **2. Size vs Capacity**

These are not the same thing.

**Size:** Number of elements currently present.

**Capacity:** Number of elements that can fit in the currently allocated storage without reallocating.

Example:

```
vector<int> nums;

nums.push_back(10);
nums.push_back(20);
nums.push_back(30);

cout << nums.size();
cout << nums.capacity();
```

Possible output:

```
3
4
```

The exact capacity growth strategy is implementation-dependent.

Visualize it:

## **Interactive dynamic array**

**Current array**

3 / 4

**10**

[0]

**20**

[1]

**30**

[2]

empty

[3]

Size: 3

Capacity: 4

Pop back

Push back

Illustrative model: doubles capacity when full. Real std::vector growth is implementation-dependent.

Notice:

- Removing elements decreases size.
- Removing elements does not necessarily decrease capacity.
- Adding elements within capacity does not require new allocation.
- Adding an element when full requires reallocation.

This is the foundation of dynamic arrays.

# **3. How Does a Dynamic Array Work Internally?**

Let's understand what's happening behind `push_back()`.

Suppose we start with:

```
vector<int> nums;
```

Initially, the vector has zero elements.

Now:

```
nums.push_back(10);
nums.push_back(20);
nums.push_back(30);
```

Conceptually, the vector maintains:

```
int* data;       // Pointer to allocated memory
size_t size;     // Number of elements
size_t capacity; // Allocated slots
```

A simplified representation:

```
VECTOR
  |
  +---- data ------> [10][20][30][_]
  |
  +---- size ------> 3
  |
  +---- capacity --> 4
```

The vector object stores metadata and manages a separate dynamically allocated memory block.

## **What happens when capacity is exhausted?**

Suppose:

```
Capacity = 4
Size     = 4

[10][20][30][40]
```

Now execute:

```
nums.push_back(50);
```

There is no available space.

The vector typically performs these steps:

**Reallocation process**

1. **Allocate new memory**

   A larger contiguous memory block is allocated.

   &#x20;10&#x20;

   &#x20;20&#x20;

   &#x20;30&#x20;

   &#x20;40&#x20;

2. **Move or copy existing elements**

   Existing elements are transferred to the new memory.

3. **Insert the new element**

   The new value is added.

   10

   20

   30

   40

   50

   \_

   \_

   \_

4. **Release old memory**

   The old allocation is destroyed and deallocated.

This operation is expensive because multiple elements may need to be transferred.

However, it doesn't happen on every insertion.

That's where amortized complexity comes in.

# **4. Amortized Time Complexity**

This is one of the most important concepts in dynamic arrays and backend engineering.

Consider repeated `push_back()` operations.

Assume a simplified capacity-doubling strategy:

| Insertion | Size | Capacity | Reallocation? |
| --------- | ---- | -------- | ------------- |
| 1         | 1    | 1        | Yes           |
| 2         | 2    | 2        | Yes           |
| 3         | 3    | 4        | Yes           |
| 4         | 4    | 4        | No            |
| 5         | 5    | 8        | Yes           |
| 6         | 6    | 8        | No            |
| 7         | 7    | 8        | No            |
| 8         | 8    | 8        | No            |
| 9         | 9    | 16       | Yes           |

The important observation:

Most insertions are cheap. Only occasional insertions require transferring existing elements.

### **Complexity of push_back()**

| Case                      | Complexity |
| ------------------------- | ---------- |
| Best case                 | O(1)       |
| Worst case (reallocation) | O(n)       |
| Amortized                 | O(1)       |

Why is amortized O(1)?

With doubling, the total number of elements transferred across N insertions is bounded by a geometric series:

\\[ 1+2+4+8+\dots+2^k < 2N \\]

Therefore, total work across N insertions is O(N).

Average cost per insertion:

\\[ \frac{O(N)}{N}=O(1) \\]

This is called **amortized O(1)**.

Remember:

Amortized complexity is not the same as average-case complexity. It analyzes the total cost of a sequence of operations.

# **5. Creating Dynamic Arrays in C++**

There are two primary approaches.

## **A. Using&#x20;**`new`**&#x20;and&#x20;**`delete[]`

```
int n = 5;

int* arr = new int[n];

arr[0] = 10;
arr[1] = 20;
arr[2] = 30;

delete[] arr;
```

Here:

- Memory is allocated dynamically.
- The array size is determined at runtime.
- You must manage memory manually.
- You cannot directly resize the allocation.

To resize, you would need to allocate a new array and transfer elements yourself.

## **B. Using&#x20;**`std::vector`

```
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> nums;

    nums.push_back(10);
    nums.push_back(20);
    nums.push_back(30);

    for (int x : nums) {
        cout << x << " ";
    }
}
```

This is generally the preferred approach in modern C++.

The vector manages allocation, construction, destruction, and resizing for you.

# **6. Important Vector Operations**

Let's cover the operations you should know.

### **A. Initialization**

```
vector<int> a;                 // Empty vector
vector<int> b(5);              // Five zero-initialized integers
vector<int> c(5, 10);           // Five elements, all 10
vector<int> d = {1, 2, 3, 4};  // Initializer list
```

### **B. Accessing elements**

```
vector<int> nums = {10, 20, 30};

cout << nums[1];     // 20
cout << nums.at(1);  // 20
cout << nums.front(); // 10
cout << nums.back();  // 30
```

Difference:

- does not perform bounds checking.
- `.at()` performs bounds checking and throws `std::out_of_range` when invalid.

### **C. Adding elements**

```
nums.push_back(40);
```

Adds an element to the end.

```
nums.emplace_back(50);
```

Constructs an element directly at the end.

`emplace_back()` is particularly useful for vectors of custom objects.

### **D. Removing elements**

```
nums.pop_back();
```

Removes the last element.

Important: `pop_back()` returns `void`.

### **E. Inserting at a position**

```
vector<int> nums = {10, 20, 40};

nums.insert(nums.begin() + 2, 30);
```

Result:

```
[10, 20, 30, 40]
```

Time complexity: O(n) due to shifting.

### **F. Erasing elements**

```
nums.erase(nums.begin() + 1);
```

Removes the element at index 1.

To remove a range:

```
nums.erase(nums.begin() + 1, nums.begin() + 3);
```

### **G. Clearing the vector**

```
nums.clear();
```

Removes all elements.

Important: `clear()` does not necessarily release allocated capacity.

### **H. Resizing**

```
vector<int> nums = {10, 20, 30};

nums.resize(5);
```

Result:

```
[10, 20, 30, 0, 0]
```

You can also specify the new values:

```
nums.resize(7, 100);
```

### **I. Reserving capacity**

```
vector<int> nums;

nums.reserve(100);
```

This requests capacity for at least 100 elements without changing the vector's size.

This is useful when you know approximately how many elements you'll insert.

### **J. Shrinking capacity**

```
nums.shrink_to_fit();
```

Requests that the vector reduce its capacity to fit its size.

This is a non-binding request; the implementation is not required to shrink.

# **7. Size vs Resize vs Reserve**

This is a common C++ interview question.

| Operation         | Changes size? | Changes capacity? |
| ----------------- | ------------- | ----------------- |
| `push_back()`     | Yes           | Possibly          |
| `pop_back()`      | Yes           | Usually no        |
| `resize()`        | Yes           | Possibly          |
| `reserve()`       | No            | Possibly          |
| `clear()`         | Yes, to zero  | Usually no        |
| `shrink_to_fit()` | No            | Possibly          |

Consider:

```
vector<int> nums;

nums.reserve(10);

cout << nums.size();     // 0
cout << nums.capacity(); // At least 10
```

Now:

```
nums.resize(5);

cout << nums.size();     // 5
```

The vector now contains five elements.

**Remember this distinction:**

- `reserve()` allocates storage.
- `resize()` changes the number of actual elements.

# **8. Vector Memory and Pointers**

Since you have already studied pointers and linked lists, this is important.

A vector stores its elements contiguously.

```
vector<int> nums = {10, 20, 30, 40};
```

You can get the pointer to its underlying storage:

```
int* ptr = nums.data();
```

Now:

```
cout << *(ptr + 2); // 30
```

The following are equivalent:

```
nums[2]
*(nums.data() + 2)
```

This is why vectors support constant-time random access.

### **Important: Iterator and pointer invalidation**

Consider:

```
vector<int> nums = {10, 20, 30};

int* ptr = nums.data();

nums.push_back(40);
```

If `push_back()` causes reallocation, the old pointer becomes invalid.

The same applies to iterators and references to existing elements.

This can lead to dangling pointers and undefined behavior.

A common mistake:

```
vector<int> nums = {1, 2, 3};

int& ref = nums[0];

nums.push_back(4); // May reallocate

cout << ref;       // Potentially undefined behavior
```

Never assume pointers, references, or iterators remain valid after vector modifications.

# **9. Time and Space Complexity Cheat Sheet**

| Operation              | Complexity                                                                                |
| ---------------------- | ----------------------------------------------------------------------------------------- |
| Access by index        | O(1)                                                                                      |
| Update by index        | O(1)                                                                                      |
| Search unsorted vector | O(n)                                                                                      |
| Search sorted vector   | O(log n) with binary search                                                               |
| `push_back()`          | Amortized O(1)                                                                            |
| `pop_back()`           | O(1)                                                                                      |
| Insert at beginning    | O(n)                                                                                      |
| Insert in middle       | O(n)                                                                                      |
| Erase at beginning     | O(n)                                                                                      |
| Erase in middle        | O(n)                                                                                      |
| `reserve()`            | O(n) if reallocation occurs                                                               |
| `resize()`             | O(k) for k newly constructed or destroyed elements, excluding possible reallocation costs |
| `clear()`              | O(n)                                                                                      |
| Reverse                | O(n)                                                                                      |
| Sort                   | O(n log n)                                                                                |

The space complexity is O(n), where n is the allocated capacity for storage purposes.

# **10. Static Array vs Dynamic Array vs Linked List**

Now that you've studied all three, understand their differences.

| Property            | Static Array   | Dynamic Array     | Linked List      |
| ------------------- | -------------- | ----------------- | ---------------- |
| Memory layout       | Contiguous     | Contiguous        | Non-contiguous   |
| Size                | Fixed          | Resizable         | Resizable        |
| Random access       | O(1)           | O(1)              | O(n)             |
| Search              | O(n)           | O(n)              | O(n)             |
| Insert at beginning | O(n)           | O(n)              | O(1)             |
| Insert at end       | Fixed capacity | Amortized O(1)    | O(n)\*           |
| Memory overhead     | Low            | Capacity overhead | Pointer overhead |
| Cache locality      | Good           | Good              | Usually poor     |

\* O(1) when a tail pointer is maintained.

### **When should you use which?**

- Static array: Fixed-size data, predictable memory requirements.
- Dynamic array: General-purpose collections, frequent indexing, appending.
- Linked list: Frequent insertions/deletions when you already have the relevant node, and when stable node addresses are useful.

In real-world software, vectors are often the default choice because of their cache locality and low overhead.

# **11. Dynamic Array Implementation From Scratch**

This is an excellent exercise because it helps you understand how `std::vector` works internally.

Let's implement a simplified dynamic array.

```
#include <iostream>
using namespace std;

class DynamicArray {
private:
    int* data;
    int sz;
    int cap;

    void grow() {
        int newCap = (cap == 0) ? 1 : cap * 2;

        int* newData = new int[newCap];

        for (int i = 0; i < sz; i++) {
            newData[i] = data[i];
        }

        delete[] data;

        data = newData;
        cap = newCap;
    }

public:
    DynamicArray() {
        data = nullptr;
        sz = 0;
        cap = 0;
    }

    void push_back(int val) {
        if (sz == cap) {
            grow();
        }

        data[sz++] = val;
    }

    void pop_back() {
        if (sz > 0) {
            sz--;
        }
    }

    int get(int index) {
        if (index < 0 || index >= sz) {
            throw out_of_range("Invalid index");
        }

        return data[index];
    }

    int size() {
        return sz;
    }

    int capacity() {
        return cap;
    }

    ~DynamicArray() {
        delete[] data;
    }
};

int main() {
    DynamicArray nums;

    nums.push_back(10);
    nums.push_back(20);
    nums.push_back(30);

    cout << nums.get(1) << endl;
    cout << nums.size() << endl;
    cout << nums.capacity() << endl;
}
```

Output under this particular doubling strategy:

```
20
3
4
```

Simplified implementation

This is an educational implementation, not a production-ready replacement for `std::vector`.

A production implementation must also handle:

- Copy construction and copy assignment.
- Move construction and move assignment.
- Exception safety.
- Proper object construction and destruction.
- Non-trivial element types.
- Capacity overflow.

These are important C++ memory-management concepts.

# **12. Common DSA Patterns Using Dynamic Arrays**

Most dynamic array interview problems use the same algorithmic patterns as static arrays.

The difference is that you'll generally use `vector<int>` instead of `int arr[]`.

## **A. Two Pointers**

Example: Remove duplicates from a sorted vector.

```
int removeDuplicates(vector<int>& nums) {
    int i = 0;

    for (int j = 1; j < nums.size(); j++) {
        if (nums[i] != nums[j]) {
            nums[++i] = nums[j];
        }
    }

    return nums.empty() ? 0 : i + 1;
}
```

Time: O(n).

Space: O(1).

## **B. Sliding Window**

Example: Maximum sum of a fixed-size subarray.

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

## **C. Prefix Sum**

```
vector<int> buildPrefix(vector<int>& nums) {
    vector<int> prefix(nums.size());

    for (int i = 0; i < nums.size(); i++) {
        prefix[i] = nums[i] + (i > 0 ? prefix[i - 1] : 0);
    }

    return prefix;
}
```

## **D. Sorting**

```
vector<int> nums = {5, 2, 8, 1, 3};

sort(nums.begin(), nums.end());
```

Result:

```
[1, 2, 3, 5, 8]
```

Time: O(n log n).

Descending:

```
sort(nums.begin(), nums.end(), greater<int>());
```

## **E. Binary Search**

```
int index = lower_bound(
    nums.begin(),
    nums.end(),
    30
) - nums.begin();
```

`lower_bound()` returns an iterator to the first element not less than 30.

Requires sorted data and runs in O(log n) for vector iterators.

# **13. Must-Solve LeetCode Problems**

Since you're learning DSA for software engineering interviews, here's a progression.

## **Level 1: Fundamentals**

Beginner

| Problem                             | LeetCode                                                                                           |
| ----------------------------------- | -------------------------------------------------------------------------------------------------- |
| Concatenation of Array              | [LC 1929](https://leetcode.com/problems/concatenation-of-array/?utm_source=chatgpt.com)            |
| Build Array from Permutation        | [LC 1920](https://leetcode.com/problems/build-array-from-permutation/?utm_source=chatgpt.com)      |
| Running Sum of 1d Array             | [LC 1480](https://leetcode.com/problems/running-sum-of-1d-array/?utm_source=chatgpt.com)           |
| Remove Duplicates from Sorted Array | [LC 26](https://leetcode.com/problems/remove-duplicates-from-sorted-array/?utm_source=chatgpt.com) |
| Move Zeroes                         | [LC 283](https://leetcode.com/problems/move-zeroes/?utm_source=chatgpt.com)                        |
| Contains Duplicate                  | [LC 217](https://leetcode.com/problems/contains-duplicate/?utm_source=chatgpt.com)                 |

## **Level 2: Intermediate**

| Problem                      | LeetCode                                                                                     |
| ---------------------------- | -------------------------------------------------------------------------------------------- |
| Rotate Array                 | [LC 189](https://leetcode.com/problems/rotate-array/?utm_source=chatgpt.com)                 |
| Product of Array Except Self | [LC 238](https://leetcode.com/problems/product-of-array-except-self/?utm_source=chatgpt.com) |
| Maximum Subarray             | [LC 53](https://leetcode.com/problems/maximum-subarray/?utm_source=chatgpt.com)              |
| 3Sum                         | [LC 15](https://leetcode.com/problems/3sum/?utm_source=chatgpt.com)                          |
| Subarray Sum Equals K        | [LC 560](https://leetcode.com/problems/subarray-sum-equals-k/?utm_source=chatgpt.com)        |
| Container With Most Water    | [LC 11](https://leetcode.com/problems/container-with-most-water/?utm_source=chatgpt.com)     |

## **Level 3: Advanced**

| Problem                     | LeetCode                                                                                  |
| --------------------------- | ----------------------------------------------------------------------------------------- |
| Sliding Window Maximum      | [LC 239](https://leetcode.com/problems/sliding-window-maximum/?utm_source=chatgpt.com)    |
| First Missing Positive      | [LC 41](https://leetcode.com/problems/first-missing-positive/?utm_source=chatgpt.com)     |
| Trapping Rain Water         | [LC 42](https://leetcode.com/problems/trapping-rain-water/?utm_source=chatgpt.com)        |
| Median of Two Sorted Arrays | [LC 4](https://leetcode.com/problems/median-of-two-sorted-arrays/?utm_source=chatgpt.com) |

# **14. Interview Questions You Should Know**

These are particularly important for C++ interviews.

1. What is the difference between size and capacity?
2. Why is vector `push_back()` amortized O(1)?
3. What happens internally when a vector reallocates?
4. Why are vector elements stored contiguously?
5. What is the difference between `reserve()` and `resize()`?
6. What is the difference between `push_back()` and `emplace_back()`?
7. What happens to iterators after vector reallocation?
8. Why is insertion at the beginning O(n)?
9. Can a vector store custom objects?
10. What is the difference between `std::array` and `std::vector`?
11. What is iterator invalidation?
12. How would you implement a dynamic array from scratch?

# **15. Quick Revision Cheat Sheet**

## **Dynamic Array Essentials**

| Concept           | Remember                   |
| ----------------- | -------------------------- |
| Storage           | Contiguous                 |
| Size              | Number of elements         |
| Capacity          | Allocated slots            |
| Access            | O(1)                       |
| `push_back()`     | Amortized O(1)             |
| `pop_back()`      | O(1)                       |
| Middle insertion  | O(n)                       |
| Reallocation      | O(n)                       |
| `reserve()`       | Changes capacity           |
| `resize()`        | Changes size               |
| `clear()`         | Removes elements           |
| `data()`          | Returns underlying pointer |
| `shrink_to_fit()` | Requests reduced capacity  |

# **16. Test Your Understanding**

**Dynamic Array Quiz**

1 / 5

## **What is the difference between size and capacity?**

They are always equal

Size is occupied elements; capacity is allocated slots

Capacity is occupied elements; size is allocated slots

Both represent allocated bytes

Previous

Check answer

Correct answers: 0 / 0 attempted

## **What I recommend learning next**

You've now covered three important data structures:

1. Static arrays.
2. Dynamic arrays.
3. Linked lists.

I'd recommend moving to **Stacks and Queues** next.

They'll help you understand LIFO/FIFO behavior, monotonic stacks, deque-based sliding windows, and several frequently asked interview problems.
