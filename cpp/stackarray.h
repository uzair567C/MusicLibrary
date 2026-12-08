#ifndef STACKARRAY_H
#define STACKARRAY_H

#include <iostream>
#include <string>

using namespace std;

struct NodeArray {
    int id;
    string name;
    NodeArray(int _id = 0, string _name = "") : id(_id), name(_name) {}
};

class StackArray {
private:
    NodeArray* arr;
    int size, capacity;

public:
    StackArray(int _capacity) {
        capacity = _capacity;
        arr = new NodeArray[capacity];
        size = 0;
    }

    void Push(int id, string name) {
        if (isFull()) {
            cout << "Error! size is full no more capacity to store " << name << "." << endl;
            return;
        }
        arr[size].id = id;
        arr[size++].name = name;
    }

    void Pop() {
        if (IsEmpty()) {
            cout << "Error! nothing to Pop." << endl;
            return;
        }
        size--;
    }

    void Peek() {
        if (IsEmpty()) {
            cout << "Error! nothing to Peek." << endl;
            return;
        }
        cout << "Peek | Id: " << arr[size - 1].id << ", Name: " << arr[size - 1].name << endl;
    }

    bool IsEmpty() {
        return size == 0;
    }

    bool isFull() {
        return size == capacity;
    }

    void Display() {
        if (IsEmpty()) {
            cout << "Nothing to Display." << endl;
            return;
        }
        cout << "----------------------------------------" << endl;
        for (int i = size - 1; i >= 0; i--) {
            cout << "Id: " << arr[i].id << ", Name: " << arr[i].name << endl;
        }
        cout << "----------------------------------------" << endl;
    }

    ~StackArray() {
        delete[] arr;
    }
};

#endif // STACKARRAY_H
