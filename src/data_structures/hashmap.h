
#pragma once

#include <iostream>
#include <stdexcept>
#include <string>
#include <limits>
#include <cstddef>

template <typename T>
class HashMap
{
private:
    struct HashNode
    {
        int Key;
        T Data;
        HashNode* Next;

        HashNode(int key, const T& data)
            : Key(key), Data(data), Next(nullptr) {}
    };

    int Size;
    std::size_t Count;
    HashNode** Arr;

    static constexpr double MAX_LOAD_FACTOR = 0.75;

    // Calculate the bucket index safely
    int HashFunction(int key) const
    {
        int index = key % Size;
        return index < 0 ? index + Size : index;
    }

    // Increase capacity and redistribute existing nodes
    void Rehash()
    {
        if (Size > std::numeric_limits<int>::max() / 2)
            throw std::length_error("Maximum capacity reached");

        int newSize = Size * 2;

        HashNode** newArr = new HashNode*[newSize]();

        for (int i = 0; i < Size; i++)
        {
            HashNode* current = Arr[i];

            while (current != nullptr)
            {
                HashNode* next = current->Next;

                int index = current->Key % newSize;

                if (index < 0)
                    index += newSize;

                current->Next = newArr[index];
                newArr[index] = current;

                current = next;
            }
        }

        delete[] Arr;

        Arr = newArr;
        Size = newSize;
    }

public:

    // Constructor
    explicit HashMap(int size = 10)
        : Size(size), Count(0), Arr(nullptr)
    {
        if (size <= 0)
            throw std::invalid_argument(
                "Size must be positive"
            );

        Arr = new HashNode*[Size]();
    }

    // Prevent shallow copying
    HashMap(const HashMap& other) = delete;
    HashMap& operator=(const HashMap& other) = delete;

    // Insert or update a key
    void Insert(int key, const T& data)
    {
        int index = HashFunction(key);
        HashNode* current = Arr[index];

        // Update existing key
        while (current != nullptr)
        {
            if (current->Key == key)
            {
                current->Data = data;
                return;
            }

            current = current->Next;
        }

        // Check load factor before inserting
        while (static_cast<double>(Count + 1) / Size
               > MAX_LOAD_FACTOR)
        {
            Rehash();
        }

        // Recalculate index after possible rehashing
        index = HashFunction(key);

        HashNode* node = new HashNode(key, data);

        // Insert at the beginning of the chain
        node->Next = Arr[index];
        Arr[index] = node;

        Count++;
    }

    // Search for a key
    const T* Get(int key) const
    {
        int index = HashFunction(key);
        const HashNode* current = Arr[index];

        while (current != nullptr)
        {
            if (current->Key == key)
                return &current->Data;

            current = current->Next;
        }

        return nullptr;
    }

    // Check whether a key exists
    bool Contains(int key) const
    {
        return Get(key) != nullptr;
    }

    // Delete a key
    bool Delete(int key)
    {
        int index = HashFunction(key);

        HashNode* current = Arr[index];
        HashNode* previous = nullptr;

        while (current != nullptr)
        {
            if (current->Key == key)
            {
                if (previous == nullptr)
                    Arr[index] = current->Next;
                else
                    previous->Next = current->Next;

                delete current;
                Count--;

                return true;
            }

            previous = current;
            current = current->Next;
        }

        return false;
    }

    // Return the number of stored elements
    std::size_t GetCount() const
    {
        return Count;
    }

    // Return the number of buckets
    int GetCapacity() const
    {
        return Size;
    }

    // Check whether the HashMap is empty
    bool IsEmpty() const
    {
        return Count == 0;
    }

    // Calculate the current load factor
    double LoadFactor() const
    {
        return static_cast<double>(Count) / Size;
    }

    // Remove all stored elements
    void Clear()
    {
        for (int i = 0; i < Size; i++)
        {
            HashNode* current = Arr[i];

            while (current != nullptr)
            {
                HashNode* next = current->Next;

                delete current;
                current = next;
            }

            Arr[i] = nullptr;
        }

        Count = 0;
    }

    // Destructor
    ~HashMap()
    {
        Clear();
        delete[] Arr;
    }
    void Display() const
    {
        for (int i = 0; i < Size; i++)
        {
            const HashNode* current = Arr[i];
    
            std::cout << "Bucket " << i << ": ";
    
            while (current != nullptr)
            {
                std::cout << "[" << current->Key << "] -> ";
    
                current = current->Next;
            }
    
            std::cout << "nullptr\n";
        }
    }
};
