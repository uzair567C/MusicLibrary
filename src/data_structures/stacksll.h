#ifndef STACKSLL_H
#define STACKSLL_H

#include <iostream>

/**
 * @brief Represents a single node in a singly linked list stack.
 * @tparam T The type of data stored in the node.
 */
template <typename T>
struct NodeSLL
{
    T data;
    NodeSLL *next;

    /**
     * @brief Constructs a new node with the given data.
     * @param _data The value to store in the node.
     */
    NodeSLL(T _data) : data(_data), next(nullptr) {}
};

/**
 * @brief A singly linked list-based Stack implementation.
 * @tparam T Store user type data.
 */
template <typename T>
class StackSLL
{
private:
    NodeSLL<T> *root;
    NodeSLL<T> *top;
    int size;

public:
    /**
     * @brief Initializes an empty stack.
     */
    StackSLL()
    {
        root = nullptr;
        top = nullptr;
        size = 0;
    }

    /**
     * @brief Pushes a new element onto the top of the stack.
     * @param data The element to insert at the top.
     */
    void Push(T data)
    {
        if (root == nullptr)
        {
            root = new NodeSLL<T>(data);
            top = root;
            ++size;
            return;
        }
        NodeSLL<T> *NewNode = new NodeSLL<T>(data);
        NewNode->next = top;
        top = NewNode;
        ++size;
    }

    /**
     * @brief Removes the top element from the stack.
     */
    void Pop()
    {
        if (IsEmpty())
        {
            std::cout << "Nothing to Pop" << std::endl;
        }
        else if (top == root)
        {
            delete top;
            top = nullptr;
            root = nullptr;
            size--;
        }
        else
        {
            NodeSLL<T> *temp = top;
            top = top->next;
            delete temp;
            size--;
        }
    }

    /**
     * @brief Retrieves the element at the top of the stack without removing it.
     * @return The top element of type T, or a default-constructed T() if empty.
     */
    T Top() const
    {
        if (IsEmpty())
        {
            std::cout << "Nothing in stack" << std::endl;
            return T();
        }
        return top->data;
    }

    /**
     * @brief Returns the total number of elements currently in the stack.
     * @return The current element count.
     */
    int GetSize() const { return size; }
    StackSLL(const StackSLL&) = delete;
    StackSLL& operator=(const StackSLL&) = delete;
    const NodeSLL<T>* First() const { return top; }

    /**
     * @brief Checks whether the stack contains no elements.
     * @return True if the stack is empty, false otherwise.
     */
    bool IsEmpty() const
    {
        if (top == nullptr || root == nullptr)
        {
            return true;
        }
        return false;
    }

    /**
     * @brief Destroys the stack and frees all allocated list nodes.
     */
    ~StackSLL()
    {
        while (!IsEmpty())
        {
            Pop();
        }
    }
};

#endif // STACKSLL_H
