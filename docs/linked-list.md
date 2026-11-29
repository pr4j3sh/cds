# **Linked List in Data Structures and Algorithms (DSA)**

A linked list is one of the fundamental data structures you should understand before moving deeper into DSA. I'll cover it from the basics to implementation, complexity analysis, common patterns, and interview problems, primarily using **C++**.

# **1. What is a Linked List?**

A **Linked List** is a linear data structure where elements (called nodes) are stored at different memory locations and connected using pointers.

Unlike arrays, linked lists do not require contiguous memory allocation.

Each node contains:

1. **Data:** The value stored in the node.
2. **Pointer:** The address of the next node.

[Complete DSA Series Part 6: Linked Lists - Wasil Zafar](https://images.openai.com/static-rsc-4/YvxxakfDZJY1nhQZ-X76yZwS4Fvuq4mnwEQ8ndbTQkDtfoyroGHZ_zosc2sr2T_ALx57_N4IPC2b3BGXYPXRdfuKgO-s79jQfmAvHoTzkkJfoOBrabYyZxRI6imFho1CuTvHA1vHFJ5i06JUHS8nVEREkHUlUCYg-2SQAIp6E0Y?purpose=inline)

[wasilzafar.com](https://www.wasilzafar.com/pages/series/data-structures/dsa-linked-lists-guide.html?utm_source=chatgpt.com)

For example:

```
HEAD
  |
  v
[10 | *] -> [20 | *] -> [30 | *] -> NULL
```

Here:

- `HEAD` points to the first node.
- Each node points to the next node.
- The last node points to `NULL`.
- `NULL` indicates the end of the list.

# **2. Array vs Linked List**

This is one of the most important comparisons.

| Property            | Array                        | Linked List          |
| ------------------- | ---------------------------- | -------------------- |
| Memory              | Contiguous                   | Non-contiguous       |
| Size                | Usually fixed (static array) | Dynamic              |
| Random access       | O(1)                         | O(n)                 |
| Search              | O(n)                         | O(n)                 |
| Insert at beginning | O(n)                         | O(1)                 |
| Delete at beginning | O(n)                         | O(1)                 |
| Insert at end       | O(1)\*                       | O(n)\*\*             |
| Memory overhead     | Low                          | Extra pointer memory |
| Cache locality      | Good                         | Poor                 |

\* Amortized O(1) for a dynamic array such as `vector`.

\*\* O(1) if we maintain a tail pointer.

### **Why is random access O(n)?**

Consider an array:

```
int arr[] = {10, 20, 30, 40};

cout << arr[2]; // Direct access
```

The computer calculates the address directly.

In a linked list:

```
10 -> 20 -> 30 -> 40
```

To access `30`, you must:

1. Start from the head.
2. Visit `10`.
3. Follow its next pointer.
4. Visit `20`.
5. Follow its next pointer.
6. Finally reach `30`.

You cannot directly access the third element.

# **3. Types of Linked Lists**

There are four important variations.

## **A. Singly Linked List**

Each node contains:

- Data
- Pointer to the next node

[An Introduction to Linked Lists | Definition | Representation | Types | by Pepcoding | Medium](https://images.openai.com/static-rsc-4/Us0egj4x-mrsxVYdb5ShYe-qVad3u0gSr25sosBK9xsHb7deFCOMIj8IwtIcIAcOjHvwhxowOFgcZ47k12hgHGung4R_qZnxw_Ocn25-hv-PHkDGN7pdPNQtWV2eSzYz8I6g0TQdTWm6lr34bFdJdp23bQ0WESwMXbWy_jUoxOs?purpose=inline)

[medium.com](https://medium.com/%40pepcoding/an-introduction-to-linked-lists-definition-representation-types-a5337b908855?utm_source=chatgpt.com)

```
HEAD
  |
  v
[10] -> [20] -> [30] -> NULL
```

You can only traverse in one direction.

**Use cases:**

- Implementing stacks.
- Hash table chaining.
- Simple dynamic data structures.

## **B. Doubly Linked List**

Each node contains:

- Data
- Pointer to the next node.
- Pointer to the previous node.

[Doubly Linked Lists: The Two-Way Street Your Data Will Love | by Shubham Bhalerao | Medium](https://images.openai.com/static-rsc-4/okF1kZFzypaejnYIOePly15pu_xaaHLCVAxZM74NjcJmKSzR22smgmQGYJur7IFRZ1dOgVeNu43lun9aORrzSX_ZFwzXvHA-PRgIxqgPFpSC-qTN8LzpQIOYRiXWlX5KgORMZr-kTa9Jc-PB54JXDFL0KiBMeZ_T1ugGZpQwBns?purpose=inline)

[medium.com](https://medium.com/%40sbshubham09/doubly-linked-lists-the-two-way-street-your-data-will-love-bd29780df6de?utm_source=chatgpt.com)

```
NULL <- [10] <-> [20] <-> [30] -> NULL
```

You can traverse in both directions.

**Advantages:**

- Forward traversal.
- Backward traversal.
- Easier deletion when you already have the node.

**Disadvantages:**

- Extra memory for another pointer.
- More pointer manipulation.

Use cases:

- Browser history.
- LRU cache.
- Undo/redo functionality.

## **C. Circular Singly Linked List**

The last node points back to the first node instead of `NULL`.

[Linked List in Data Structure | Types of Linked List - Scaler Topics](https://images.openai.com/static-rsc-4/BFEkv1_qA4D0LgT0VHcQnvQp6TogxPW9KWCQN2xt1sZOlfgR04YWov2pJTIjxZaToE7JwN2dt9bTbk2xuspFaWwnsYMVSG2a6R5T2tNpZTha3LUGtcGduezMrbvW96_8ir0xU8YSdpsVCjXoOAP-2UGO9NKVk_UdSd-S45nWoDY?purpose=inline)

[scaler.com](https://www.scaler.com/topics/linked-list/?utm_source=chatgpt.com)

```
       +-----------------------+
       |                       |
       v                       |
HEAD -> [10] -> [20] -> [30] --+
```

There is no `NULL` at the end.

Use cases:

- Round-robin scheduling.
- Circular queues.
- Multiplayer turn systems.

## **D. Circular Doubly Linked List**

Each node has previous and next pointers, and the first and last nodes are connected.

[Deep Dive into Data structures using Javascript - Circular Doubly Linked List - Şahin Arslan](https://images.openai.com/static-rsc-4/FDLD_VqRkFIWHToaP5TNmmbA1wrG1ti61sxIi7bbEiiP9t_3FwRMPHkcD1XNkTiGMLy-WGWv9IhL4IQj2zduT0cuujMF7KTZC6nnA8ziitch4nb60vOavyCTz_4brgwjcYk6338dSEc9XJJzkjeVYjLUaWfmKxrynDtZ5FPAD2E?purpose=inline)

[sahinarslan.tech](https://www.sahinarslan.tech/posts/deep-dive-into-data-structures-using-javascript-circular-doubly-linked-list/?utm_source=chatgpt.com)

```
       +---------------------------+
       |                           |
       v                           |
      [10] <-> [20] <-> [30] -------+
       ^                           |
       +---------------------------+
```

Useful when you need circular traversal in both directions.

# **4. Implementing a Linked List in C++**

Let's implement a singly linked list from scratch.

### **Step 1: Define a Node**

```
struct Node {
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = nullptr;
    }
};
```

Explanation:

- `data` stores the value.
- `next` stores the address of the next node.
- `nullptr` means there is no next node.

### **Step 2: Create Nodes**

```
Node* first = new Node(10);
Node* second = new Node(20);
Node* third = new Node(30);
```

### **Step 3: Connect Nodes**

```
first->next = second;
second->next = third;
```

Our linked list:

```
first
  |
  v
[10] -> [20] -> [30] -> NULL
```

### **Step 4: Traverse the List**

```
Node* temp = first;

while (temp != nullptr) {
    cout << temp->data << " ";
    temp = temp->next;
}
```

Output:

```
10 20 30
```

**Important concept:**

```
temp = temp->next;
```

This moves the pointer to the next node.

You should understand this operation extremely well because almost every linked list problem uses it.

# **5. Basic Linked List Operations**

Let's understand the operations you will encounter in DSA interviews.

## **A. Insertion**

**1. Insert at beginning**

Before:

```
HEAD -> [20] -> [30] -> NULL
```

Insert `10`.

```
Node* newNode = new Node(10);

newNode->next = head;
head = newNode;
```

After:

```
HEAD -> [10] -> [20] -> [30] -> NULL
```

Time complexity: O(1).

**2. Insert at end**

```
Node* newNode = new Node(40);

if (head == nullptr) {
    head = newNode;
} else {
    Node* temp = head;

    while (temp->next != nullptr) {
        temp = temp->next;
    }

    temp->next = newNode;
}
```

Time complexity: O(n).

If you maintain a tail pointer, insertion at the end becomes O(1).

**3. Insert at a given position**

Suppose you want to insert `25` after `20`.

Before:

```
10 -> 20 -> 30 -> NULL
```

```
Node* newNode = new Node(25);

Node* temp = head;

while (temp != nullptr && temp->data != 20) {
    temp = temp->next;
}

if (temp != nullptr) {
    newNode->next = temp->next;
    temp->next = newNode;
}
```

After:

```
10 -> 20 -> 25 -> 30 -> NULL
```

Time complexity: O(n) to find the position, O(1) to insert once you have the node.

## **B. Deletion**

**1. Delete from beginning**

```
if (head != nullptr) {
    Node* temp = head;
    head = head->next;
    delete temp;
}
```

Time complexity: O(1).

**2. Delete from end**

```
if (head == nullptr) {
    return;
}

if (head->next == nullptr) {
    delete head;
    head = nullptr;
} else {
    Node* temp = head;

    while (temp->next->next != nullptr) {
        temp = temp->next;
    }

    delete temp->next;
    temp->next = nullptr;
}
```

Time complexity: O(n).

**3. Delete a node by value**

```
void deleteNode(Node*& head, int value) {
    if (head == nullptr) return;

    if (head->data == value) {
        Node* temp = head;
        head = head->next;
        delete temp;
        return;
    }

    Node* temp = head;

    while (temp->next != nullptr &&
           temp->next->data != value) {
        temp = temp->next;
    }

    if (temp->next != nullptr) {
        Node* toDelete = temp->next;
        temp->next = toDelete->next;
        delete toDelete;
    }
}
```

# **6. Important Pointer Concepts**

You need to be comfortable with these before solving medium/hard linked list problems.

### `Node*`

A pointer to a Node.

```
Node* head;
```

### `head->next`

Accesses the `next` member of the node pointed to by `head`.

Equivalent to:

```
(*head).next;
```

### `temp = temp->next`

Moves the pointer forward.

### `temp->next = nullptr`

Disconnects the current node from the next node.

### `Node*& head`

A reference to the head pointer.

This is important because modifying `head` inside a function should modify the original head pointer.

Compare:

```
void change(Node* head);
```

With:

```
void change(Node*& head);
```

The second allows you to change the caller's head pointer.

### `new`**&#x20;and&#x20;**`delete`

```
Node* node = new Node(10);

delete node;
```

- `new` allocates memory dynamically.
- `delete` releases dynamically allocated memory.

Failing to release memory can cause memory leaks.

In production C++, smart pointers and standard containers are generally preferable to manual ownership.

# **7. Important Linked List Interview Patterns**

This is where linked lists become interesting.

Most interview problems are variations of a handful of techniques.

## **Pattern 1: Fast and Slow Pointers**

Also called the Tortoise and Hare algorithm.

Maintain two pointers:

```
Node* slow = head;
Node* fast = head;
```

Move them at different speeds:

```
slow = slow->next;
fast = fast->next->next;
```

[Fast and slow pointers are a great technique to manipulate linked lists. It comes in very handy in... - Fernando 🇮🇹🇨🇭 | Rattibha](https://images.openai.com/static-rsc-4/9sK55PbGJwmDtClvnrVnqwivdqggUvQVDrNOfwbS2NGFajU74SJcrvCi3VHJi9MDMtF07vKJ03jUvMctmSzTqr7U8OmJ36N99Ih-I-EtEjdxPMN3vibgPhiJatQAJUpI-8HPwosruKk3ESZE4mIG59YjRmP9XVcqmbZG0soycgc?purpose=inline)

[en.rattibha.com](https://en.rattibha.com/thread/1613198544889954305?utm_source=chatgpt.com)

**Applications:**

- Find middle of linked list.
- Detect cycles.
- Find starting point of a cycle.
- Check whether a linked list is a palindrome.

Example: Find the middle node.

```
Node* middleNode(Node* head) {
    Node* slow = head;
    Node* fast = head;

    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}
```

Time: O(n).

Space: O(1).

## **Pattern 2: Reversing a Linked List**

One of the most important linked list problems.

Before:

```
10 -> 20 -> 30 -> 40 -> NULL
```

After:

```
40 -> 30 -> 20 -> 10 -> NULL
```

[Software Engineer Interview Questions to Know (Entry Level) — LinkedLists | by Andrew Oliver | Medium](https://images.openai.com/static-rsc-4/lO_ZGGfho5F7F_OGZKuxFxl_VG1I_5q79-IAJ8gFfhmSKHknygc6Qk8jGLnyR3wPAT79EVZllkBCstmHjxlBuc-yeAIl41jMJJ5GBXCe9jv6XC-dB6Gyq_JSBDjdTy4L-Qeb52MAmxR-aMPLa3vNjV5IgZl-fdSFjaA0JQECztg?purpose=inline)

[medium.com](https://medium.com/%40andrewjoliver/the-software-bakers-dozen-linkedlists-3e97fd14ad12?utm_source=chatgpt.com)

Implementation:

```
Node* reverseList(Node* head) {
    Node* prev = nullptr;
    Node* curr = head;

    while (curr != nullptr) {
        Node* nextNode = curr->next;

        curr->next = prev;

        prev = curr;
        curr = nextNode;
    }

    return prev;
}
```

Understand these three pointers:

| Pointer    | Responsibility      |
| ---------- | ------------------- |
| `prev`     | Previous node       |
| `curr`     | Current node        |
| `nextNode` | Saves the next node |

Why do we need `nextNode`?

Because when we execute:

```
curr->next = prev;
```

We overwrite the original next pointer.

Without saving it, we lose access to the remaining list.

Time: O(n).

Space: O(1).

## **Pattern 3: Dummy Node**

A dummy node is an extra node placed before the actual head.

```
DUMMY -> 10 -> 20 -> 30 -> NULL
```

Example:

```
Node dummy(0);
dummy.next = head;
```

Why use it?

It simplifies edge cases, particularly when:

- The head itself needs to be deleted.
- Inserting at the beginning.
- Merging two lists.
- Removing nodes based on conditions.

Instead of separately handling the head, you can operate through the dummy node.

## **Pattern 4: Merge Two Sorted Linked Lists**

Given:

```
List 1: 1 -> 3 -> 5
List 2: 2 -> 4 -> 6
```

Expected:

```
1 -> 2 -> 3 -> 4 -> 5 -> 6
```

Implementation:

```
Node* mergeTwoLists(Node* list1, Node* list2) {
    Node dummy(0);
    Node* tail = &dummy;

    while (list1 != nullptr && list2 != nullptr) {
        if (list1->data < list2->data) {
            tail->next = list1;
            list1 = list1->next;
        } else {
            tail->next = list2;
            list2 = list2->next;
        }

        tail = tail->next;
    }

    tail->next = (list1 != nullptr) ? list1 : list2;

    return dummy.next;
}
```

Time: O(n + m).

Space: O(1) auxiliary space.

## **Pattern 5: Cycle Detection**

A linked list can contain a cycle.

```
10 -> 20 -> 30 -> 40
       ^          |
       |__________|
```

Use Floyd's Cycle Detection Algorithm.

```
bool hasCycle(Node* head) {
    Node* slow = head;
    Node* fast = head;

    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast) {
            return true;
        }
    }

    return false;
}
```

Why does it work?

If a cycle exists, the fast pointer eventually catches up with the slow pointer.

If there is no cycle, the fast pointer eventually reaches `nullptr`.

Time: O(n).

Space: O(1).

# **8. Complexity Cheat Sheet**

| Operation                      | Singly Linked List |
| ------------------------------ | ------------------ |
| Access by index                | O(n)               |
| Search                         | O(n)               |
| Insert at head                 | O(1)               |
| Insert at tail                 | O(n)               |
| Delete head                    | O(1)               |
| Delete tail                    | O(n)               |
| Insert after known node        | O(1)               |
| Delete after known predecessor | O(1)               |
| Reverse                        | O(n)               |
| Find middle                    | O(n)               |
| Detect cycle                   | O(n)               |

# **9. Must-Solve LeetCode Problems**

These are excellent problems for building your linked list fundamentals.

I've arranged them in a progression so you don't jump into hard problems before understanding the basics.

## **Level 1: Fundamentals**

Start here

| Problem                      | LeetCode                                                                                  |
| ---------------------------- | ----------------------------------------------------------------------------------------- |
| Reverse Linked List          | [206](https://leetcode.com/problems/reverse-linked-list/?utm_source=chatgpt.com)          |
| Middle of the Linked List    | [876](https://leetcode.com/problems/middle-of-the-linked-list/?utm_source=chatgpt.com)    |
| Linked List Cycle            | [141](https://leetcode.com/problems/linked-list-cycle/?utm_source=chatgpt.com)            |
| Remove Linked List Elements  | [203](https://leetcode.com/problems/remove-linked-list-elements/?utm_source=chatgpt.com)  |
| Merge Two Sorted Lists       | [21](https://leetcode.com/problems/merge-two-sorted-lists/?utm_source=chatgpt.com)        |
| Delete Node in a Linked List | [237](https://leetcode.com/problems/delete-node-in-a-linked-list/?utm_source=chatgpt.com) |

## **Level 2: Intermediate**

| Problem                  | LeetCode                                                                                     |
| ------------------------ | -------------------------------------------------------------------------------------------- |
| Remove Nth Node From End | [19](https://leetcode.com/problems/remove-nth-node-from-end-of-list/?utm_source=chatgpt.com) |
| Palindrome Linked List   | [234](https://leetcode.com/problems/palindrome-linked-list/?utm_source=chatgpt.com)          |
| Linked List Cycle II     | [142](https://leetcode.com/problems/linked-list-cycle-ii/?utm_source=chatgpt.com)            |
| Add Two Numbers          | [2](https://leetcode.com/problems/add-two-numbers/?utm_source=chatgpt.com)                   |
| Odd Even Linked List     | [328](https://leetcode.com/problems/odd-even-linked-list/?utm_source=chatgpt.com)            |
| Swap Nodes in Pairs      | [24](https://leetcode.com/problems/swap-nodes-in-pairs/?utm_source=chatgpt.com)              |

## **Level 3: Advanced**

| Problem                  | LeetCode                                                                             |
| ------------------------ | ------------------------------------------------------------------------------------ |
| Reverse Nodes in K-Group | [25](https://leetcode.com/problems/reverse-nodes-in-k-group/?utm_source=chatgpt.com) |
| Merge K Sorted Lists     | [23](https://leetcode.com/problems/merge-k-sorted-lists/?utm_source=chatgpt.com)     |
| LRU Cache                | [146](https://leetcode.com/problems/lru-cache/?utm_source=chatgpt.com)               |
| Sort List                | [148](https://leetcode.com/problems/sort-list/?utm_source=chatgpt.com)               |
| Reorder List             | [143](https://leetcode.com/problems/reorder-list/?utm_source=chatgpt.com)            |

# **10. What You Should Remember for Interviews**

These are the concepts interviewers commonly expect you to understand:

1. Difference between arrays and linked lists.
2. Singly vs doubly linked lists.
3. Pointer manipulation.
4. Insertion and deletion.
5. Reversing a linked list.
6. Fast and slow pointer technique.
7. Floyd's cycle detection.
8. Dummy node technique.
9. Merging sorted linked lists.
10. Finding the nth node from the end.
11. Reversing a sublist.
12. LRU cache implementation using a doubly linked list and hash map.

**My recommendation:** Don't memorize the solutions. Draw the nodes on paper and trace how every pointer changes.

# **11. Let's Practice**

Since you're learning DSA in C++, I'd recommend following this order:

## **Linked List Learning Roadmap**

1. **Understand nodes and pointers**

   Create nodes, connect them, traverse them.

2. **Implement basic operations**

   Insert, delete, search, and update.

3. **Master pointer patterns**

   Fast/slow pointers, dummy nodes, pointer reversal.

4. **Solve fundamental problems**

   Reverse, middle, cycle, merge.

5. **Move to advanced problems**

   K-group reversal, LRU cache, merge K lists.

**Let's start with a small question:**

**Question 1:**

Given this linked list:

```
10 -> 20 -> 30 -> 40 -> NULL
```

What is the time complexity of accessing the element at index `2` (value `30`)?

O(1)

O(n)

O(log n)

O(n²)

Check answer

We can work through linked lists interactively, one concept and one problem at a time, until you're comfortable solving interview-level questions independently.
