#pragma once

template <typename T>
class DynamicArray
{
private:
    T* data = nullptr;
    int count = 0;
    int capacity = 0;

    void Grow()
    {
        int newCapacity = capacity == 0 ? 8 : capacity * 2;
        T* newData = new T[newCapacity];

        try
        {
            for (int i = 0; i < count; ++i)
                newData[i] = data[i];
        }
        catch (...)
        {
            delete[] newData;
            throw;
        }

        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    DynamicArray() = default;

    // Deep copy: each array must own its own memory.
    DynamicArray(const DynamicArray& other)
    {
        if (other.capacity == 0)
            return;

        T* copy = new T[other.capacity];
        try
        {
            for (int i = 0; i < other.count; ++i)
                copy[i] = other.data[i];
        }
        catch (...)
        {
            delete[] copy;
            throw;
        }

        data = copy;
        count = other.count;
        capacity = other.capacity;
    }

    DynamicArray& operator=(const DynamicArray& other)
    {
        if (this == &other)
            return *this;

        DynamicArray copy(other);
        delete[] data;
        data = copy.data;
        count = copy.count;
        capacity = copy.capacity;
        copy.data = nullptr;
        copy.count = copy.capacity = 0;
        return *this;
    }

    ~DynamicArray()
    {
        delete[] data;
    }

    void Add(const T& value)
    {
        if (count == capacity)
        {
            // Copy first in case value refers to an existing element.
            T saved = value;
            Grow();
            data[count] = saved;
        }
        else
        {
            data[count] = value;
        }

        ++count;
    }

    bool RemoveAt(int index)
    {
        if (index < 0 || index >= count)
            return false;

        for (int i = index; i + 1 < count; ++i)
            data[i] = data[i + 1];

        data[count - 1] = T{};
        --count;
        return true;
    }

    void Clear()
    {
        for (int i = 0; i < count; ++i)
            data[i] = T{};
        count = 0;
    }

    int Size() const { return count; }
    bool IsEmpty() const { return count == 0; }

    // The caller must provide a valid index.
    T& operator[](int index) { return data[index]; }
    const T& operator[](int index) const { return data[index]; }

    // These allow range-based for loops without using STL iterators.
    T* begin() { return data; }
    T* end() { return data ? data + count : nullptr; }
    const T* begin() const { return data; }
    const T* end() const { return data ? data + count : nullptr; }
};
