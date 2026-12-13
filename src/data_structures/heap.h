
#pragma once
#include <iostream>
#include <utility>

template <typename T>
struct Node
{
public:
    int Id;
    T Data;
    Node(int Id = -1, const T &Data = T()) : Id(Id), Data(Data) {}
};

template <typename T>
class MinHeap
{
private:
    Node<T> *arr;
    int size;
    int capacity;

    void ShiftUp(int index)
    {
        while (index > 1)
        {
            if (arr[index].Id < arr[Parent(index)].Id)
            {
                std::swap(arr[index], arr[Parent(index)]);
                index = Parent(index);
            }
            else
            {
                break;
            }
        }
    }

    void ShiftDown(int index)
    {
        int li = 0, ri = 0, smallest = 0;
        while (Left(index) <= size)
        {
            smallest = index;
            li = Left(index);
            ri = Right(index);
            if (arr[li].Id < arr[smallest].Id)
            {
                smallest = li;
            }
            if (ri <= size && arr[ri].Id < arr[smallest].Id)
            {
                smallest = ri;
            }
            if (smallest == index)
            {
                break;
            }
            std::swap(arr[smallest], arr[index]);
            index = smallest;
        }
    }

public:
    MinHeap(int capacity)
    {
        arr = new Node<T>[capacity + 1];
        size = 0;
        this->capacity = capacity + 1;
    }

    void buildHeap(Node<T> array[], int s)
    {
        if (s <= 0)
        {
            size = 0;
            return;
        }
        if (s > capacity - 1)
        {
            std::cout << "Array size exceeds heap capacity" << std::endl;
            return;
        }

        for (int i = 0; i < s; i++)
        {
            arr[i + 1] = array[i];
        }
        size = s;

        for (int i = size / 2; i >= 1; i--)
        {
            ShiftDown(i);
        }
    }

    bool IsFull() const
    {
        if (capacity - 1 == size)
        {
            return true;
        }
        return false;
    }

    bool IsEmpty() const
    {
        return (size == 0);
    }

    void insert(int value, const T &data)
    {
        if (IsFull())
        {
            std::cout << "No more space to insert in heap" << std::endl;
            return;
        }
        arr[++size] = Node<T>(value, data);
        ShiftUp(size);
    }

    void PeekMin() const
    {
        if (IsEmpty())
        {
            std::cout << "Nothing to Peek" << std::endl;
            return;
        }
        std::cout << "Min: " << arr[1].Id << std::endl;
    }

    const T ExtractMin()
    {
        if (IsEmpty())
        {
            std::cout << "Nothing to Extract" << std::endl;
            return T();
        }

        T MinItem = arr[1].Data;
        arr[1] = arr[size--];
        if (size > 0)
        {
            ShiftDown(1);
        }
        return MinItem;
    }

    int Parent(int i) { return (i) / 2; }
    int Left(int i) { return (2 * i); }
    int Right(int i) { return (2 * i) + 1; }

    void display() const
    {
        for (int i = 1; i <= size; i++)
        {
            std::cout << arr[i].Id << " ";
        }
        std::cout << std::endl;
    }
    ~MinHeap()
    {
        delete[] arr;
    }
};

template <typename T>
class MaxHeap
{
private:
    Node<T> *arr;
    int size;
    int capacity;

    void ShiftUp(int index)
    {
        while (index > 1)
        {
            if (arr[index].Id > arr[Parent(index)].Id)
            {
                std::swap(arr[index], arr[Parent(index)]);
                index = Parent(index);
            }
            else
            {
                break;
            }
        }
    }

    void ShiftDown(int index)
    {
        int largest = 0, li = 0, ri = 0;
        while (Left(index) <= size)
        {
            largest = index;
            li = Left(index);
            ri = Right(index);

            if (arr[li].Id > arr[largest].Id)
            {
                largest = li;
            }
            if (ri <= size && arr[ri].Id > arr[largest].Id)
            {
                largest = ri;
            }
            if (largest == index)
            {
                break;
            }
            std::swap(arr[index], arr[largest]);
            index = largest;
        }
    }

public:

    void buildHeap(Node<T> array[], int s)
    {
        if (s <= 0)
        {
            size = 0;
            return;
        }
        if (s > capacity - 1)
        {
            std::cout << "Array size exceeds heap capacity" << std::endl;
            return;
        }

        for (int i = 0; i < s; i++)
        {
            arr[i + 1] = array[i];
        }
        size = s;

        for (int i = size / 2; i >= 1; i--)
        {
            ShiftDown(i);
        }
    }

    MaxHeap(int capacity)
    {
        arr = new Node<T>[capacity + 1];
        size = 0;
        this->capacity = capacity + 1;
    }

    bool IsFull()
    {
        if (capacity - 1 == size)
        {
            return true;
        }
        return false;
    }

    bool IsEmpty()
    {
        return (size == 0);
    }

    void insert(int value, const T &data)
    {
        if (IsFull())
        {
            std::cout << "No more space to insert in heap" << std::endl;
            return;
        }
        arr[++size] = Node<T>(value, data);
        ShiftUp(size);
    }

    void PeekMax()
    {
        if (IsEmpty())
        {
            std::cout << "Nothing to Peek" << std::endl;
            return;
        }
        std::cout << "Max: " << arr[1].Id << std::endl;
    }

    const T ExtractMax()
    {
        if (IsEmpty())
        {
            std::cout << "Nothing to Extract" << std::endl;
            return T();
        }
        T MinItem = arr[1].Data;
        arr[1] = arr[size--];
        if (size > 0)
        {
            ShiftDown(1);
        }
        return MinItem;
    }

    int Parent(int i) { return (i) / 2; }
    int Left(int i) { return (2 * i); }
    int Right(int i) { return (2 * i) + 1; }

    void display() const
    {
        for (int i = 1; i <= size; i++)
        {
            std::cout << arr[i].Id << " ";
        }
        std::cout << std::endl;
    }
    ~MaxHeap()
    {
        delete[] arr;
    }
};
