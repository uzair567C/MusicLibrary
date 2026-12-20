#pragma once

template <typename T>
struct NodeQueue
{
    T data;
    NodeQueue* next;
    NodeQueue(const T& value) : data(value), next(nullptr) {}
};

template <typename T>
class QueueSLL
{
private:
    NodeQueue<T>* front;
    NodeQueue<T>* rear;
    int size;

public:
    QueueSLL() : front(nullptr), rear(nullptr), size(0) {}
    QueueSLL(const QueueSLL&) = delete;
    QueueSLL& operator=(const QueueSLL&) = delete;

    int GetSize() const { return size; }
    bool IsEmpty() const { return front == nullptr; }
    T Peek() const { return front ? front->data : T(); }
    const NodeQueue<T>* First() const { return front; }

    void EnQueue(const T& data)
    {
        NodeQueue<T>* added = new NodeQueue<T>(data);
        if (rear == nullptr)
            front = added;
        else
            rear->next = added;
        rear = added;
        ++size;
    }

    void DeQueue()
    {
        if (front == nullptr)
            return;
        NodeQueue<T>* temp = front;
        front = front->next;
        delete temp;
        if (!front)
            rear = nullptr;
        --size;
    }

    // A position is one-based, as in the queue menu.
    bool RemoveAt(int position)
    {
        if (position < 1 || position > size)
            return false;
        if (position == 1)
        {
            DeQueue();
            return true;
        }
        NodeQueue<T>* before = front;
        for (int i = 2; i < position; ++i)
            before = before->next;
        NodeQueue<T>* removed = before->next;
        before->next = removed->next;
        if (removed == rear)
            rear = before;
        delete removed;
        --size;
        return true;
    }

    void Reverse() {
        if (front == nullptr || rear == nullptr) {
            return;
        }
        NodeQueue<T>* prev = nullptr, * current = front, * next = nullptr;
        rear = front;
        while (current != nullptr) {
            next = current->next;
            current->next = prev;
            prev = current;
            current = next;
        }
        front = prev;
    }

    ~QueueSLL() {
        while (front != nullptr) {
            DeQueue();
        }
    }
};
