# Music Playlist Data Structures (C++)

A C++ implementation of custom templated linear data structures—**Array-Based Stack**, **Singly Linked List Stack**, and **Singly Linked List Queue**—built to manage and test `Song` objects in a music playlist system.

---

## Project Structure

```text
├── data_structures/
│   ├── stackarray.h     # Fixed-capacity array-based Stack template
│   ├── stacksll.h       # Dynamic singly linked list Stack template
│   └── queuesll.h       # Dynamic singly linked list Queue template with in-place Reverse
├── models/
│   └── Playlist.h       # Song and Playlist model definitions
└── tests/dsa_demo.cpp   # Original console demo for boundary cases and operations
```

---

## Data Structures Overview

### 1. `StackArray<T>` (`stackarray.h`)
A LIFO (Last-In, First-Out) stack backed by a dynamically allocated array with a fixed maximum capacity.

| Method | Description | Time Complexity |
| :--- | :--- | :---: |
| `StackArray(int _capacity)` | Allocates an array of size `_capacity`. | $O(1)$ |
| `Push(const T& data)` | Inserts an element at the top if not full. | $O(1)$ |
| `Pop()` | Removes the top element if not empty. | $O(1)$ |
| `Peek() const` | Returns the top element without removing it. | $O(1)$ |
| `GetSize() const` | Returns the current number of elements. | $O(1)$ |
| `IsEmpty() const` | Checks whether the stack has zero elements. | $O(1)$ |
| `IsFull() const` | Checks whether the stack has reached capacity. | $O(1)$ |
| `~StackArray()` | Frees the allocated array memory. | $O(1)$ |

---

### 2. `StackSLL<T>` (`stacksll.h`)
A dynamic LIFO (Last-In, First-Out) stack implemented using a singly linked list (`NodeSLL<T>`), allowing unlimited growth until system memory is exhausted.

| Method | Description | Time Complexity |
| :--- | :--- | :---: |
| `StackSLL()` | Initializes an empty linked stack. | $O(1)$ |
| `Push(T data)` | Prepends a new node to the top of the stack. | $O(1)$ |
| `Pop()` | Deletes the top node and updates `top`. | $O(1)$ |
| `Top()` | Returns the data stored in the top node. | $O(1)$ |
| `GetSize()` | Returns the current node count. | $O(1)$ |
| `IsEmpty()` | Returns `true` if the stack contains no nodes. | $O(1)$ |
| `~StackSLL()` | Iteratively pops and frees all nodes. | $O(n)$ |

---

### 3. `QueueSLL<T>` (`queuesll.h`)
A dynamic FIFO (First-In, First-Out) queue implemented with `front` and `rear` pointers over a singly linked list (`NodeQueue<T>`).

| Method | Description | Time Complexity |
| :--- | :--- | :---: |
| `QueueSLL()` | Initializes an empty queue. | $O(1)$ |
| `EnQueue(const T& data)` | Appends a new node at `rear`. | $O(1)$ |
| `DeQueue()` | Removes and deletes the node at `front`. | $O(1)$ |
| `Peek() const` | Returns the front element without removing it. | $O(1)$ |
| `Reverse()` | Reverses the queue order in-place using three pointers. | $O(n)$ |
| `GetSize() const` | Returns the current number of queued elements. | $O(1)$ |
| `IsEmpty() const` | Checks whether `front` is `nullptr`. | $O(1)$ |
| `~QueueSLL()` | Dequeues and frees all remaining nodes. | $O(n)$ |

---

## Compilation & Execution

Run the demo from the project root with `build.cmd test` on Windows or `make test` on Linux. To compile it directly with GCC:

```bash
g++ -std=c++17 -Isrc tests/dsa_demo.cpp -o playlist_test
./playlist_test
```

---

## Demo Coverage (`tests/dsa_demo.cpp`)
The test suite validates each container using `Song` objects across the following scenarios:
* **Insertion & Retrieval:** Pushing/enqueuing 11 tracks and inspecting the active element via `Top()` / `Peek()`.
* **Capacity Overflow (`StackArray`):** Attempting to push an 11th song into a stack initialized with capacity `10`.
* **Empty-State Safety:** Calling `Pop()`, `DeQueue()`, `Top()`, and `Peek()` on empty containers to verify safe error handling.
* **Container Reuse:** Draining each structure completely and repopulating it to confirm pointer and size resets.
