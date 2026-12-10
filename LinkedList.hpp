#include <iostream>
#include "Appeal.hpp"
using namespace std;

class AppealList
{
    struct Node
    {
        Appeal Data;
        Node *Next;
        Node(Appeal &App)
        {
            Next = nullptr;
            Data = App;
        }
    };

    Node *Head = nullptr;
    Node *Tail = nullptr;
    int Count = 0;

    void destroy()
    {
        Node *curr = Head;
        while (curr != nullptr)
        {
            Node *nextNode = curr->Next;
            delete curr;
            curr = nextNode;
        }
        Head = nullptr;
        Tail = nullptr;
        Count = 0;
    }

public:
    AppealList() = default;
    AppealList(AppealList &) = delete;
    AppealList &operator=(AppealList &) = delete;
    ~AppealList()
    {
        destroy();
    }

    bool IsEmpty()
    {
        return Head == nullptr;
    }

    int Size()
    {
        return Count;
    }

    Appeal *Search(int id)
    {
        Node *n = Head;
        while (n != nullptr && n->Data.id != id)
        {
            n = n->Next;
        }
        if (n)
        {
            return &n->Data;
        }
        else
        {
            return nullptr;
        }
    }

    bool Insert(Appeal &a)
    {
        if (Search(a.id) != nullptr)
        {
            return false;
        }
        Node *newNode = new Node(a);
        if (Head == nullptr)
        {
            Head = newNode;
            Tail = newNode;
        }
        else
        {
            Tail->Next = newNode;
            Tail = newNode;
        }
        Count++;
        return true;
    }

    bool Remove(int id)
    {
        // Case 1: empty list
        if (Head == nullptr)
        {
            return false;
        }

        // Case 2: the head is the target
        if (Head->Data.id == id)
        {
            Node *temp = Head;
            Head = Head->Next;
            if (Head == nullptr) // the list had only one node
            {
                Tail = nullptr;
            }
            delete temp;
            Count--;
            return true;
        }

        Node *prev = Head;
        Node *curr = Head->Next;
        while (curr != nullptr)
        {
            if (curr->Data.id == id)
            {
                prev->Next = curr->Next;
                if (curr == Tail) // removed the last node
                {
                    Tail = prev;
                }
                delete curr;
                Count--;
                return true;
            }
            prev = curr;
            curr = curr->Next;
        }

        return false;
    }

    bool UpdateStatus(int id, string &newStatus)
    {
        Appeal *a = Search(id);
        if (a == nullptr)
        {
            return false;
        }
        a->status = newStatus;
        return true;
    }

    void DisplayAll()
    {
        if (Head == nullptr)
        {
            cout << "List is empty." << endl;
            return;
        }
        for (Node *n = Head; n != nullptr; n = n->Next)
        {
            n->Data.display();
        }
    }

    void DisplayByStatus(string &status)
    {
        if (Head == nullptr)
        {
            cout << "List is empty." << endl;
            return;
        }
        for (Node *n = Head; n != nullptr; n = n->Next)
        {
            if (n->Data.status == status)
            {
                n->Data.display();
            }
        }
    }


    void SortByID()
    {
        if (Head == nullptr || Head->Next == nullptr)
        {
            return;
        }
        bool swapped = true;
        Node *lastSorted = nullptr;
        while (swapped)
        {
            swapped = false;
            Node *curr = Head;
            while (curr->Next != lastSorted)
            {
                if (curr->Data.id > curr->Next->Data.id)
                {
                    Appeal temp = curr->Data;
                    curr->Data = curr->Next->Data;
                    curr->Next->Data = temp;
                    swapped = true;
                }
                curr = curr->Next;
            }
            lastSorted = curr;
        }
    }
};