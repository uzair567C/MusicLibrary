#include <iostream>
using namespace std;

template <typename T>
struct Node
{
public:
    int Id;
    T Data;
    Node(int Id = -1) : Id(Id) {}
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
                swap(arr[index], arr[Parent(index)]);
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
            swap(arr[smallest], arr[index]);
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
        if (s == 0)
        {
            return;
        }
        for (int i = s; i > 0; i--)
        {
            if (array[Parent(i)].Id > array[i].Id)
            {
                ShiftDown(i);
            }
        }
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

    void insert(int value)
    {
        if (IsFull())
        {
            cout << "No more space to insert in heap" << endl;
            return;
        }
        arr[++size] = Node<T>(value);
        ShiftUp(size);
    }

    void PeekMin()
    {
        if (IsEmpty())
        {
            cout << "Nothing to Peek" << endl;
            return;
        }
        cout << "Min: " << arr[1].Id << endl;
    }

    void ExtractMin(Node<T> &MinItem)
    {
        if (IsEmpty())
        {
            cout << "Nothing to Extract" << endl;
            return;
        }

        MinItem = arr[1];
        arr[1] = arr[size--];
        ShiftDown(1);
    }

    int Parent(int i) { return (i) / 2; }
    int Left(int i) { return (2 * i); }
    int Right(int i) { return (2 * i) + 1; }

    void display() const
    {
        for (int i = 1; i <= size; i++)
        {
            cout << arr[i].Id << " ";
        }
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
                swap(arr[index], arr[Parent(index)]);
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
            swap(arr[index], arr[largest]);
            index = largest;
        }
    }

public:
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

    void insert(int value)
    {
        if (IsFull())
        {
            cout << "No more space to insert in heap" << endl;
            return;
        }
        arr[++size] = Node<T>(value);
        ShiftUp(size);
    }

    void PeekMax()
    {
        if (IsEmpty())
        {
            cout << "Nothing to Peek" << endl;
            return;
        }
        cout << "Max: " << arr[1].Id << endl;
    }

    void ExtractMax(Node<T> &MinItem)
    {
        if (IsEmpty())
        {
            cout << "Nothing to Extract" << endl;
            return;
        }

        MinItem = arr[1];
        arr[1] = arr[size--];
        ShiftDown(1);
    }

    int Parent(int i) { return (i) / 2; }
    int Left(int i) { return (2 * i); }
    int Right(int i) { return (2 * i) + 1; }

    void display() const
    {
        for (int i = 1; i <= size; i++)
        {
            cout << arr[i].Id << " ";
        }
        cout << endl;
    }
    ~MaxHeap()
    {
        delete[] arr;
    }
};

int main()
{
    MinHeap<int> h1(4);
    cout << h1.IsEmpty() << endl;
    Node<int> i;
    h1.ExtractMin(i);
    cout << "Min Extracted: " << i.Id << ", " << i.Data << endl;
    h1.insert(30);
    h1.PeekMin();
    h1.insert(20);
    h1.PeekMin();
    h1.ExtractMin(i);
    cout << "Min Extracted: " << i.Id << ", " << i.Data << endl;
    h1.insert(40);
    h1.insert(35);
    h1.display();

    cout << "\n:-----------------:" << endl;

    MaxHeap<int> h2(4);
    Node<int> j;
    h2.insert(30);
    h2.PeekMax();
    h2.insert(20);
    h2.PeekMax();
    h2.display();
    h2.ExtractMax(j);
    cout << "Max Extracted: " << j.Id << ", " << j.Data << endl;
    h2.insert(40);
    h2.insert(35);
    h2.display();
}