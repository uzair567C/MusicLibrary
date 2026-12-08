#ifndef QUEUESLL_H
#define QUEUESLL_H

#include <iostream>
#include <string>

using namespace std;

struct NodeQueue {
    int id;
    string name, discription;
    NodeQueue* next;
    NodeQueue(int _id, string _name, string _discription = "")
        : id(_id), name(_name), discription(_discription), next(nullptr) {}
};

class QueueSLL {
private:
    NodeQueue* front;
    NodeQueue* rear;

public:
    QueueSLL() : front(nullptr), rear(nullptr) {}

    void EnQueue(int id, string name, string discription) {
        if (rear == nullptr) {
            rear = new NodeQueue(id, name, discription);
            front = rear;
            return;
        }
        NodeQueue* NewNode = new NodeQueue(id, name, discription);
        rear->next = NewNode;
        rear = rear->next;
    }

    void DeQueue() {
        if (front == nullptr) {
            cout << "Nothing to DeQueue." << endl;
        } else if (front == rear) {
            delete front;
            front = nullptr;
            rear = nullptr;
        } else {
            NodeQueue* temp = front;
            front = front->next;
            delete temp;
        }
    }

    void Peek() {
        if (front == nullptr) {
            cout << "Nothing to Peek" << endl;
            return;
        }
        cout << "\nId:          " << front->id << endl
             << "Name:        " << front->name << endl
             << "Discription: " << front->discription << endl << endl;
    }

    void Display() {
        if (front == nullptr || rear == nullptr) {
            cout << "Nothing to Display" << endl;
            return;
        }
        NodeQueue* temp = front;
        int i = 0;
        while (temp != nullptr) {
            i++;
            cout << i << "." << endl
                 << "\nId:          " << temp->id << endl
                 << "Name:        " << temp->name << endl
                 << "Discription: " << temp->discription << endl << endl;
            temp = temp->next;
        }
    }

    void Reverse() {
        if (front == nullptr || rear == nullptr) {
            cout << "Reverse Not Possible" << endl;
            return;
        }
        NodeQueue* prev = nullptr, * current = front, * next = nullptr;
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

#endif // QUEUESLL_H
