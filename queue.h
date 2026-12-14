#ifndef QUEUE_H
#define QUEUE_H
#include <iostream>
#include <string>
#include "Appeal.hpp"
using namespace std;
struct QueueNode
{
    Appeal data;
    QueueNode *next;
    QueueNode(const Appeal &appeal)
    {
        data = appeal;
        next = nullptr;
    }
};
class AppealQueue
{
private:
    QueueNode *frontPtr;
    QueueNode *rearPtr;
    int count;

public:
    AppealQueue()
    {
        frontPtr = nullptr;
        rearPtr = nullptr;
        count = 0;
    }
    ~AppealQueue()
    {
        while (!isEmpty())
        {
            Appeal temp;
            deque(temp);
        }
    }
    bool isEmpty() const
    {
        return (frontPtr == nullptr || count == 0);
    }
    int size() const
    {
        return count;
    }
    void enqueue(const Appeal &appeal)
    {
        QueueNode *newNode =
            new QueueNode(appeal);
        if (isEmpty())
        {
            frontPtr = newNode;
            rearPtr = newNode;
        }
        else
        {
            rearPtr->next =
                newNode;
            rearPtr = newNode;
        }
        count++;
    }
    bool deque(Appeal &outAppeal)
    {
        if (isEmpty())
        {
            cout << "Queue is empty!No appeals awaiting review.\n";
            return false;
        }
        QueueNode *temp = frontPtr;
        outAppeal = frontPtr->data;
        frontPtr = frontPtr->next;
        if (frontPtr == nullptr)
        {
            rearPtr = nullptr;
        }
        delete temp;
        count--;
        return true;
    }
    bool front(Appeal &outAppeal) const
    {
        if (isEmpty())
        {
            cout << "queue is empty! No front appeal.\n";
            return false;
        }
        outAppeal = frontPtr->data;
        return true;
    }
    void sortByDate()
    {
        if (frontPtr == nullptr || frontPtr->next == nullptr)
        {
            cout << "Queue has 0 or 1 appeal; no sorting needed.\n";
            return;
        }
        bool swapped;
        do
        {
            swapped = false;
            QueueNode *current =
                frontPtr;
            while (current->next != nullptr)
            {
                if (current->data.date > current->next->data.date)
                {
                    Appeal tempData = current->data;
                    current->data = current->next->data;
                    current->next->data = tempData;
                    swapped = true;
                }
                current = current->next;
            }
        } while (swapped);
        cout << "Appeals in queue sorted by date.\n";
    }
    void display() const
    {
        if (isEmpty())
        {
            cout << "Queue is empty!No appeals awaiting review.\n";
            return;
        }
        cout << "\n---Appeals Awaiting Review(Front to Rear)---\n";
        QueueNode *current = frontPtr;
        int index = 1;
        while (current != nullptr)
        {
            cout << index << ".[Appeal ID:" << current->data.id
                 << "| student ID:" << current->data.id
                 << "|Course:" << current->data.course
                 << "|Date:" << current->data.date
                 << "|status:" << current->data.status << "]\n";
            index++;
            current = current->next;
        }
    }
};
#endif
