#include <iostream>
using namespace std;

const int SIZE = 10;

struct Node
{
    int key;
    int value;
    Node *next;
};

Node *table[SIZE];

int hashFunction(int key)
{
    return key % SIZE;
}

void initTable()
{
    for (int i = 0; i < SIZE; i++)
        table[i] = nullptr;
}

void insert(int key, int value)
{
    int index = hashFunction(key);
    Node *newNode = new Node{key, value, table[index]};
    table[index] = newNode;
}

Node *search(int key)
{
    int index = hashFunction(key);
    Node *cur = table[index];
    while (cur != nullptr)
    {
        if (cur->key == key)
            return cur;
        cur = cur->next;
    }
    return nullptr;
}

void removeKey(int key)
{
    int index = hashFunction(key);
    Node *cur = table[index];
    Node *prev = nullptr;
    while (cur != nullptr)
    {
        if (cur->key == key)
        {
            if (prev == nullptr)
                table[index] = cur->next;
            else
                prev->next = cur->next;
            delete cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

void display()
{
    for (int i = 0; i < SIZE; i++)
    {
        cout << i << ": ";
        Node *cur = table[i];
        while (cur != nullptr)
        {
            cout << "(" << cur->key << "," << cur->value << ") -> ";
            cur = cur->next;
        }
        cout << "NULL\n";
    }
}

int main()
{
    initTable();

    insert(1, 100);
    insert(11, 200);
    insert(21, 300);
    insert(2, 400);

    cout << "Isi tabel:\n";
    display();

    Node *result = search(11);
    if (result)
        cout << "\nKey 11 ditemukan, value = " << result->value << endl;
    else
        cout << "\nKey 11 tidak ditemukan\n";

    removeKey(11);
    cout << "\nSetelah menghapus key 11:\n";
    display();

    return 0;
}
