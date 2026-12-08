#include<iostream>
using namespace std;


struct NodeSLL {
	int id;
	string name;
	NodeSLL* next;
	NodeSLL(int _id, string _name):id(_id),name(_name),next(nullptr){}
 };

class StackSLL {
private:
	NodeSLL* root, *top;
	int size;
public:
	StackSLL() {
		root = nullptr;
		top = nullptr;
		size = 0;
	}

	void Push(int id, string name) {
		size++;
		if (root == nullptr) {
			root = new NodeSLL(id, name);
			top = root;
			return;
		}
		NodeSLL* NewNode = new NodeSLL(id, name);
		NewNode->next = top;
		top = NewNode;
	}

	void Pop() {
		if(IsEmpty()){
			cout << "Nothing to Pop" << endl;
		}
		else if (top == root) {
			delete top;
			top = nullptr;
			root = nullptr;
			size--;
		}
		else {
			NodeSLL* temp = top;
			top = top->next;
			delete temp;
			size--;
		}
	}

	void Peek() {
		if (IsEmpty()) {
			cout << "Nothing to Peek" << endl;
			return;
		}
		cout << "Peek | Id: " << top->id << " Name: " << top->name << endl;
	}

	bool IsEmpty() {
		if (top == nullptr || root == nullptr) { 
			return true;
		}
		return false;
	 }

	void Display() {
		if (IsEmpty()) {
			cout << "Nothing to Display" << endl;
			return;
		}
		NodeSLL *temp = top;
		cout << "----------------------------------------" << endl;
		while (temp != nullptr) {
			cout << "Id: " << temp->id << ", Name: " << temp->name << endl;
			temp = temp->next;
		}
		cout << "----------------------------------------" << endl;
	}

	~StackSLL() {
		while (!IsEmpty()) {
			Pop();
		}
	}
 };