#include <iostream>
#include "stacksll.h"
 template <typename T>
class Node
{
public:
    int Id, Height;
    T data;
    Node<T> *Left;
    Node<T> *Right;
    Node(int _Id) : Id(_Id), Height(0), Left(nullptr), Right(nullptr) {}
    void operator=(Node *n)
    {
        this->Id = n->Id;
    }
};
template <typename T>
class AvlTree
{
private:
    Node<T> *root;

public:
    AvlTree() : root(nullptr) {}
    int GetHeight(Node<T> *node)
    {
        if (node != nullptr)
        {
            return node->Height;
        }
        return -1;
    }
    void UpdateHeight(Node<T> *node)
    {
        int Lh = GetHeight(node->Left);
        int Rh = GetHeight(node->Right);
        node->Height = (1 + ((Lh < Rh) ? Rh : Lh));
    }
    int GetBalanceFactor(Node<T> *node)
    {
        int Lh = GetHeight(node->Left);
        int Rh = GetHeight(node->Right);
        return Lh - Rh;
    }

    // Rotation Functions
    Node<T> *LeftRotation(Node<T> *node)
    {
        Node<T> *temp = node->Right;
        Node<T> *temp2 = temp->Left;

        temp->Left = node;
        node->Right = temp2;

        UpdateHeight(node);
        UpdateHeight(temp);

        return temp;
    }

    Node<T> *RightRotation(Node<T> *node)
    {
        Node<T> *temp = node->Left;
        Node<T> *temp2 = temp->Right;

        temp->Right = node;
        node->Left = temp2;

        UpdateHeight(node);
        UpdateHeight(temp);

        return temp;
    }

    void Insert(int Id)
    {
        Node<T> *NewNode = new Node<T>(Id);
        if (root == nullptr)
        {
            root = NewNode;
            return;
        }
        Node<T> *temp = root;
        StackSLL<Node<T> *> s;
        while (temp != nullptr)
        {
            s.Push(temp);
            if (temp == nullptr)
            {
                break;
            }
            else if (temp->Id == Id)
            {
                delete NewNode;
                return;
            }
            else if (temp->Id < Id)
            {
                temp = temp->Right;
            }
            else if (temp->Id > Id)
            {
                temp = temp->Left;
            }
        }

        temp = s.Top();
        if (temp->Id < Id)
        {
            temp->Right = NewNode;
        }
        else if (temp->Id > Id)
        {
            temp->Left = NewNode;
        }

        while (!s.IsEmpty())
        {
            temp = s.Top();
            Node<T> *oldtemp = s.Top();
            s.Pop();
            UpdateHeight(temp);
            // if(temp == nullptr){return;}
            if (GetBalanceFactor(temp) == 2 && GetBalanceFactor(temp->Left) >= 0)
            {
                temp = RightRotation(temp);
            }
            else if (GetBalanceFactor(temp) == -2 && GetBalanceFactor(temp->Right) <= 0)
            {
                temp = LeftRotation(temp);
            }
            else if (GetBalanceFactor(temp) == 2 && GetBalanceFactor(temp->Left) < 0)
            {
                temp->Left = LeftRotation(temp->Left);
                temp = RightRotation(temp);
            }
            else if (GetBalanceFactor(temp) == -2 && GetBalanceFactor(temp->Right) > 0)
            {
                temp->Right = RightRotation(temp->Right);
                temp = LeftRotation(temp);
            }

            if (temp != oldtemp)
            {
                if (s.IsEmpty())
                {
                    root = temp;
                }
                else if (s.Top()->Left == oldtemp)
                {
                    s.Top()->Left = temp;
                }
                else
                {
                    s.Top()->Right = temp;
                }
            }
        }
    }
    void InsertRecursivly(int Id)
    {
        root = InsertByRecursion(root, Id);
    }

    Node<T> *InsertByRecursion(Node<T> *node, int Id)
    {
        if (node == nullptr)
        {
            return new Node<T>(Id);
        }
        if (node->Id > Id)
        {
            node->Left = InsertByRecursion(node->Left, Id);
        }
        else if (node->Id < Id)
        {
            node->Right = InsertByRecursion(node->Right, Id);
        }
        else
        {
            return node;
        }

        UpdateHeight(node);

        if (GetBalanceFactor(node) == 2 && GetBalanceFactor(node->Left) >= 0)
        {
            node = RightRotation(node);
        }
        else if (GetBalanceFactor(node) == 2 && GetBalanceFactor(node->Left) < 0)
        {
            node->Left = LeftRotation(node->Left);
            node = RightRotation(node);
        }
        else if (GetBalanceFactor(node) == -2 && GetBalanceFactor(node->Right) <= 0)
        {
            node = LeftRotation(node);
        }
        else if (GetBalanceFactor(node) == -2 && GetBalanceFactor(node->Right) > 0)
        {
            node->Right = RightRotation(node->Right);
            node = LeftRotation(node);
        }
        return node;
    }

    void Delete(int Id)
    {
        if (root == nullptr)
        {
            std::cout << "Nothing to Delete";
            return;
        }

        StackSLL<Node<T> *> s;
        Node<T> *temp = root;
        while (temp != nullptr)
        {
            s.Push(temp);
            if (Id < temp->Id)
            {
                temp = temp->Left;
            }
            else if (Id > temp->Id)
            {
                temp = temp->Right;
            }
            else if (Id == temp->Id)
            {
                break;
            }
            else
            {
                return;
            }
        }
        if (temp == nullptr)
        {
            std::cout << "No Node in tree to Delete as " << Id << std::endl;
            return;
        }
        Node<T> *NTD = temp;
        if (NTD->Left == nullptr && NTD->Right == nullptr)
        {
            delete NTD;
        }
        else if (NTD->Left == nullptr || NTD->Right == nullptr)
        {
        }
        else
        {
            while (temp != nullptr)
            {
                s.Push(temp);
                if (temp->Left == nullptr)
                {
                    break;
                }
                temp = temp->Left;
            }

            NTD->Id = temp->Id;
        }

        while (!s.IsEmpty())
        {
            Node<T> *n = s.Top();
            s.Pop();
            UpdateHeight(temp);
            // if(temp == nullptr){return;}
            if (GetBalanceFactor(temp) == 2 && GetBalanceFactor(temp->Left) >= 0)
            {
                temp = RightRotation(temp);
            }
            else if (GetBalanceFactor(temp) == -2 && GetBalanceFactor(temp->Right) <= 0)
            {
                temp = LeftRotation(temp);
            }
            else if (GetBalanceFactor(temp) == 2 && GetBalanceFactor(temp->Left) < 0)
            {
                temp->Left = LeftRotation(temp->Left);
                temp = RightRotation(temp);
            }
            else if (GetBalanceFactor(temp) == -2 && GetBalanceFactor(temp->Right) > 0)
            {
                temp->Right = RightRotation(temp->Right);
                temp = LeftRotation(temp);
            }
        }
        std::cout << "Node " << Id << " in tree is Deleted " << std::endl;
    }

    void Search(int Id)
    {
        if (root == nullptr)
        {
            std::cout << "No Data Found";
            return;
        }
        Node<T> *temp = root;
        do
        {
            if (temp->Id == Id)
            {
                std::cout << "Id: " << Id << " Found in Data" << std::endl;
                return;
            }
            else if (Id < temp->Id)
            {
                temp = temp->Left;
            }
            else if (Id > temp->Id)
            {
                temp = temp->Right;
            }
        } while (temp != nullptr);
        std::cout << "Id: " << Id << " NOT Found in Data" << std::endl;
    }

    void Display()
    {
        std::cout << "\nInOrder: ";
        InOrder(root);
        std::cout << "\nPreOrder: ";
        PreOrder(root);
        std::cout << "\nPostOrder: ";
        PostOrder(root);
        std::cout << "\n";
    }
    void InOrder(Node<T> *node)
    {
        if (node == nullptr)
        {
            return;
        }
        InOrder(node->Left);
        std::cout << "(" << node->Id << ", " << node->Height << ", " << GetBalanceFactor(node) << ") " << " ";
        InOrder(node->Right);
    }
    void PreOrder(Node<T> *node)
    {
        if (node == nullptr)
        {
            return;
        }
        std::cout << "(" << node->Id << ", " << node->Height << ", " << GetBalanceFactor(node) << ") " << " ";
        PreOrder(node->Left);
        PreOrder(node->Right);
    }
    void PostOrder(Node<T> *node)
    {
        if (node == nullptr)
        {
            return;
        }
        PostOrder(node->Left);
        PostOrder(node->Right);
        std::cout << "(" << node->Id << ", " << node->Height << ", " << GetBalanceFactor(node) << ") " << " ";
    }

    ~AvlTree()
    {
        std::cout << "Freeing space" << std::endl;
        PostOrderDelete(root);
    }

private:
    void PostOrderDelete(Node<T> *node)
    {
        if (node == nullptr)
        {
            return;
        }
        PostOrderDelete(node->Left);
        PostOrderDelete(node->Right);
        delete node;
    }
};

int main()
{
    std::cout << "AVL Tree Implementation" << std::endl;
    AvlTree<int> tree;
    tree.InsertRecursivly(50);
    tree.InsertRecursivly(10);
    tree.InsertRecursivly(15);
    tree.InsertRecursivly(70);
    tree.InsertRecursivly(60);
    tree.InsertRecursivly(55);
    tree.InsertRecursivly(5);
    tree.InsertRecursivly(2);
    tree.InsertRecursivly(75);
    tree.InsertRecursivly(72);
    tree.Display();
    tree.Search(15);
    tree.Search(52);
    tree.Delete(15);
    tree.Display();
    tree.Search(15);
    return 0;
}
