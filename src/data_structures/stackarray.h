#ifndef STACKARRAY_H
#define STACKARRAY_H

#include <iostream>

/// @brief A simple stack implementation using an array.
/// @tparam T The type of elements stored in the stack.
/// @param _capacity The maximum number of elements the stack can hold.
template <typename T>
class StackArray {
private:
    T* arr;
    int size, capacity;

public:
    /// @brief Constructor for the StackArray class.
    /// @param _capacity The maximum number of elements the stack can hold.
    StackArray(int _capacity) {
        capacity = _capacity;
        arr = new T[capacity];
        size = 0;
    }

    void Push(T &data) {
        if (IsFull()) {
            cout << "Error! size is full no more capacity to store elements." << endl;
            return;
        }
        arr[size++] = data;
    }
    /// @brief Removes the top element from the stack.
    void Pop() {
        if (IsEmpty()) {
            cout << "Error! nothing to Pop." << endl;
            return;
        }
        size--;
    }

    /// @brief Returns the current number of elements in the stack.
    /// @return The current number of elements in the stack.
    int GetSize() const  {
        return size;
    }

    /// @brief Returns the top element of the stack without removing it.
    /// @return The top element of the stack.
    T Peek()  const {
        if (IsEmpty()) {
            cout << "Error! nothing to Peek." << endl;
            return T();
        }
        return arr[size - 1];
    }

    /// @brief Checks if the stack is empty.
    /// @return True if the stack is empty, false otherwise.
    bool IsEmpty()  const {
        return size == 0;
    }

    /// @brief Checks if the stack is full.
    /// @return True if the stack is full, false otherwise.
    bool IsFull()  const {
        return size == capacity;
    }

    /// @brief Destructor for the StackArray class.
    ~StackArray() {
        delete[] arr;
    }
};

#endif // STACKARRAY_H
