#include <iostream>

/**
 * @brief HashNode is structure for data to store in hashMaps
 * @param Key is the parameter to to find value or data
 * @tparam Data is the user define any type of data to store value with pair of key
 */
template <typename T>
struct HashNode
{
    int Key;
    T Data;
    HashNode *Next;
    HashNode(int _key, T _Data = T()) : Key(_key), Data(_Data), Next(nullptr) {}
};

/**
 * @brief This is a data structure using hashing technique to find data inside of array in minimum possible time
 * @param Size the size of your array but data can be store mre then its size via chaining
 */
template <typename T>
class hashMap
{
private:
    int Size;
    HashNode<T> **Arr;
    const int HashFunction(const int &Key) const
    {
        return (Key <= 0) ? ((-1 * Key) % Size) : (Key % Size);
    }

public:
    hashMap(int _Size)
    {
        this->Size = _Size;
        try
        {
            Arr = new HashNode<T>*[Size]();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            Arr = new HashNode<T>*[10]();
        }
    }

    void Insert(int Key, T Data = T())
    {
        int index = 0;
        index = HashFunction(Key);
        HashNode<T> *NewHashNode = new HashNode<T>(Key, Data);
        HashNode<T> *temp = Arr[index];
        if (temp == nullptr)
        {
            Arr[index] = NewHashNode;
            return;
        }
        while (temp->Next != nullptr)
        {
            temp = temp->Next;
        }
        temp->Next = NewHashNode;
    }

    void Display()
    {
        for (int i = 0; i < Size; i++)
        {
            HashNode<T> *temp = Arr[i];
            if(temp != nullptr){
                while (temp != nullptr)
                {
                    std::cout << "Id: " << temp->Key << " | ";
                    temp = temp->Next;
                }
            }
            std::cout<<std::endl;
        }
    }
};

int main()
{
    hashMap<int> Hm(7);
    Hm.Insert(0);
    Hm.Insert(1);
    Hm.Insert(2);
    Hm.Insert(3);
    Hm.Insert(4);
    Hm.Insert(5);
    Hm.Insert(6);
    Hm.Insert(7);
    Hm.Insert(8);
    Hm.Insert(9);
    Hm.Insert(10);
    Hm.Insert(17);
    Hm.Display();
    return 0;
}