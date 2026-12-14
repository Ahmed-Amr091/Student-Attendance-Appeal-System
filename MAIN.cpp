#include "Appeal.hpp"
#include "LinkedList.hpp"
#include "BST.h"
#include "queue.h"
#include "Stack.h"
#include <iostream>
using namespace std;
int readInt()
{
        string line;
        while (true)
        {
                getline(cin, line);
                try
                {
                        size_t pos;
                        int x = stoi(line, &pos);
                        if (pos == line.size())
                                return x;
                }
                catch (...)
                {
                }
                cout << "Invalid number, try again " << endl;
        }
}
void showMenu()
{
        cout << endl;
        cout << "=== Student Attendance Appeal System === " << endl;
        cout << "1. Submit new appeal " << endl;
        cout << "2. Search appeal by id " << endl;
        cout << "3. Delete a record " << endl;
        cout << "4. Show all records sorted by id " << endl;
        cout << "5. Show pending appeals " << endl;
        cout << "6. Show all records " << endl;
        cout << "7. Review next appeal " << endl;
        cout << "8. Show recent decisions " << endl;
        cout << "0. Exit " << endl;
        cout << "Enter your choice " << endl;
}
void submitAppeal(BST &tree, AppealList &list, AppealQueue &queue)
{
        Appeal a;
        cout << "Enter appeal id " << endl;
        a.id = readInt();
        if (tree.Search(a.id) != NULL)
        {
                cout << "ID already exists " << endl;
                return;
        }
        cout << "Enter student name " << endl;
        getline(cin, a.StudentName);
        cout << "Enter course " << endl;
        getline(cin, a.course);
        cout << "Enter date " << endl;
        getline(cin, a.date);
        cout << "Enter reason " << endl;
        getline(cin, a.reason);
        a.status = "Pending";
        if (tree.Insert(a))
        {
                list.Insert(a);
                queue.enqueue(a);
                cout << "Appeal added successfully " << endl;
        }
        else
        {
                cout << "ID already exists " << endl;
        }
}
void searchAppeal(BST &tree)
{
        int id;
        cout << "Enter id to search " << endl;
        id = readInt();
        Appeal *a = tree.Search(id);
        if (a != NULL)
        {
                cout << "Appeal found " << endl;
                a->display();
        }
        else
        {
                cout << "Appeal not found " << endl;
        }
}
void deleteRecord(BST &tree, AppealList &list, Stack &stack)
{
        int id;
        cout << "Enter id to delete " << endl;
        id = readInt();
        if (tree.Remove(id))
        {
                list.Remove(id);
                stack.removeByID(id);
                cout << "Record delete successfully " << endl;
        }
        else
        {
                cout << "Record not found " << endl;
        }
}
void showSortedByID(BST &tree)
{
        if (tree.IsEmpty())
                cout << "Tree is empty " << endl;
        else
        {
                tree.InOrder();
        }
}
void showPending(AppealList &list)
{
        string status = "Pending";
        cout << "Pending appeals " << endl;
        list.DisplayByStatus(status);
}
void showAll(AppealList &list)
{
        cout << "All appeals " << endl;
        list.DisplayAll();
}
void reviewNextAppeal(AppealQueue &queue, Stack &stack, BST &tree, AppealList &list)
{
        Appeal a;
        if (!queue.deque(a))
        {
                cout << "No appeals to review " << endl;
                return;
        }
        a.display();
        char c;
        string input;
        do
        {
                cout << "Approve (A) or Reject (R)? " << endl;
                getline(cin, input);
                if (input.empty())
                {
                        c = ' ';
                }
                else{
                        c = input[0];
                }
                
        } while (c != 'A' && c != 'a' && c != 'R' && c != 'r');

        if (c == 'A' || c == 'a')
        {
                a.status = "Approved";
        }
        else
        {
                a.status = "Rejected";
        }

        Appeal *t = tree.Search(a.id);
        if (t != NULL)
                t->status = a.status;
        list.UpdateStatus(a.id, a.status);
        stack.push(a);
        cout << "Appeal reviewed successfully " << endl;
}
void showRecentDecisions(Stack &stack)
{
        cout << "Recent decisions " << endl;
        stack.display();
}
int main()
{
        BST tree;
        AppealList list;
        AppealQueue queue;
        Stack stack;
        int choice;
        do
        {
                showMenu();
                choice = readInt();
                cout << endl;
                switch (choice)
                {
                case 1:
                        submitAppeal(tree, list, queue);
                        break;
                case 2:
                        searchAppeal(tree);
                        break;
                case 3:
                        deleteRecord(tree, list, stack);
                        break;
                case 4:
                        showSortedByID(tree);
                        break;
                case 5:
                        showPending(list);
                        break;
                case 6:
                        showAll(list);
                        break;
                case 7:
                        reviewNextAppeal(queue, stack, tree, list);
                        break;
                case 8:
                        showRecentDecisions(stack);
                        break;
                case 0:
                        cout << "Goodbye " << endl;
                        break;
                default:
                        cout << "Invalid choice " << endl;
                }
        } while (choice != 0);
        return 0;
}