#pragma once
#include "Appeal.hpp"
#include <iostream>
using namespace std;

class BST
{
    struct Node
    {
        Appeal Data;
        Node *Left;
        Node *Right;
        Node(Appeal &App)
        {
            Left = nullptr;
            Right = nullptr;
            Data = App;
        }
    };

    Node *Root = nullptr;

    Node *Insert(Node *node, Appeal &App, bool &inserted)
    {
        if (node == nullptr)
        {
            inserted = true;
            return new Node(App);
        }
        if (App.id < node->Data.id)
        {
            node->Left = Insert(node->Left, App, inserted);
        }
        else if (App.id > node->Data.id)
        {
            node->Right = Insert(node->Right, App, inserted);
        }
        return node;
    }

    Node *Search(Node *node, int id)
    {
        if (node == nullptr || node->Data.id == id)
        {
            return node;
        }
        if (id < node->Data.id)
        {
            return Search(node->Left, id);
        }
        return Search(node->Right, id);
    }

    Node *FindMin(Node *node)
    {
        while (node->Left != nullptr)
            node = node->Left;
        return node;
    }

    Node *Remove(Node *node, int id, bool &removed)
    {
        if (node == nullptr)
        {
            return nullptr;
        }
        if (id < node->Data.id)
        {
            node->Left = Remove(node->Left, id, removed);
        }
        else if (id > node->Data.id)
        {
            node->Right = Remove(node->Right, id, removed);
        }
        else
        {
            removed = true;
            if (node->Left == nullptr)
            {
                Node *R = node->Right;
                delete node;
                return R;
            }
            if (node->Right == nullptr)
            {
                Node *L = node->Left;
                delete node;
                return L;
            }
            Node *succ = FindMin(node->Right);
            node->Data = succ->Data;
            bool Temp = false;
            node->Right = Remove(node->Right, succ->Data.id, Temp);
        }
        return node;
    }

    void InOrder(Node *node)
    {
        if (node == nullptr)
        {
            return;
        }
        InOrder(node->Left);
        node->Data.display();
        InOrder(node->Right);
    }

    void destroy(Node *node)
    {
        if (node == nullptr)
        {
            return;
        }
        destroy(node->Left);
        destroy(node->Right);
        delete node;
    }

public:
    BST() = default;
    BST(BST &) = delete;
    BST &operator=(BST &) = delete;
    ~BST()
    {
        destroy(Root);
    }

    bool IsEmpty()
    {
        return Root == nullptr;
    }

    bool Insert(Appeal &a)
    {
        bool inserted = false;
        Root = Insert(Root, a, inserted);
        return inserted;
    }

    Appeal *Search(int id)
    {
        Node *n = Search(Root, id);
        if (n)
        {
            return &n->Data;
        }
        else
        {
            return nullptr;
        }
    }

    bool Remove(int id)
    {
        bool removed = false;
        Root = Remove(Root, id, removed);
        return removed;
    }

    void InOrder()
    {
        if (Root == nullptr)
        {
            cout << "Tree is empty." << endl;
            return;
        }
        InOrder(Root);
    }
};
