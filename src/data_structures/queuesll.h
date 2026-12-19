#ifndef QUEUESLL_H
#define QUEUESLL_H

#include <iostream>

/// @brief Represents a single node in a singly linked list queue.
/// @tparam T The type of data stored in the node.
template <typename T>
struct NodeQueue
{
    T data;
    NodeQueue *next;
    NodeQueue(const T &_data) : data(_data), next(nullptr) {}
};

/// @brief A singly linked list implementation of a queue.
/// @tparam T The type of data stored in the queue.
template <typename T>
class QueueSLL
{
private:
    NodeQueue<T> *front;
    NodeQueue<T> *rear;
    int size;

public:
    /// @brief Initializes an empty queue.
    QueueSLL() : front(nullptr), rear(nullptr) { size = 0; }
    QueueSLL(const QueueSLL&) = delete;
    QueueSLL& operator=(const QueueSLL&) = delete;

    /// @brief Returns the number of elements in the queue.
    /// @return The number of elements in the queue.
    int GetSize() const
    {
        return size;
    }

    /// @brief Adds an element to the rear of the queue.
    /// @param data The data to be added.
    void EnQueue(const T &data)
    {
        if (rear == nullptr)
        {
            rear = new NodeQueue<T>(data);
            size++;
            front = rear;
            return;
        }
        NodeQueue<T> *NewNode = new NodeQueue<T>(data);
        rear->next = NewNode;
        size++;
        rear = rear->next;
    }

    /// @brief Removes an element from the front of the queue. Dont forget to Peek() before DeQueue() to get the data of the element being removed.
    /// @brief The data to be removed.
    void DeQueue()
    {
        if (front == nullptr)
        {
            std::cout << "Nothing to DeQueue." << std::endl;
        }
        else if (front == rear)
        {
            delete front;
            size = 0;
            front = nullptr;
            rear = nullptr;
        }
        else
        {
            NodeQueue<T> *temp = front;
            front = front->next;
            size--;
            delete temp;
        }
    }

    /// @brief Returns the data of the element at the front of the queue without removing it.
    /// @return The data of the element at the front of the queue.
    T Peek()const
    {
        if (front == nullptr)
        {
            std::cout << "Nothing to Peek" << std::endl;
            return T();
        }
        return front->data;
    }

    /// @brief Reverses the order of the elements in the queue.
    void Reverse()
    {
        if (front == nullptr || rear == nullptr)
        {
            std::cout << "Reverse Not Possible" << std::endl;
            return;
        }
        NodeQueue<T> *prev = nullptr, *current = front, *next = nullptr;
        rear = front;
        while (current != nullptr)
        {
            next = current->next;
            current->next = prev;
            prev = current;
            current = next;
        }
        front = prev;
    }

    /// @brief Checks if the queue is empty.
    bool IsEmpty()const
    {
        return front == nullptr;
    }

    /// @brief Destructor for the queue.
    ~QueueSLL()
    {
        while (front != nullptr)
        {
            DeQueue();
        }
    }
};

#endif // QUEUESLL_H
