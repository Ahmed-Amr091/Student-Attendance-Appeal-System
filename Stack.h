#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <string>
using namespace std;

struct Appeal {
    int id;
  string studentName;
  string courseCode;
  string reason;
  string date;
  string status;
};

struct Node {
 Appeal data;
 Node* next;
};

class Stack {
private:
Node* top;
int count;

public:
  Stack() {
 top = NULL;
 count = 0;
    }

  bool isEmpty() {
   if (top == NULL)
  return true;
   else
  return false;
    }

  int size() {
  return count;
    }

  void push(Appeal val) {
 Node* newNode = new Node();
 newNode->data = val;
 newNode->next = top;
 top = newNode;
  count++;
    }

bool pop(Appeal& removedItem) {
 if (top == NULL) {
 cout << "Stack is empty" << endl;
  return false;
        }
  Node* temp = top;
  removedItem = temp->data;
  top = top->next;
  delete temp;
  count--;
  return true;
    }

 bool peek(Appeal& topItem) {
  if (top == NULL) {
   cout << "Stack is empty" << endl;
    return false;
   }
  topItem = top->data;
   return true;
    }

    bool removeByID(int id) {
     if (top == NULL)
    return false;

    if (top->data.id == id) {
       Node* temp = top;
       top = top->next;
        delete temp;
       count--;
      return true;
        }

        Node* prev = top;
        Node* curr = top->next;

        while (curr != NULL) {
       if (curr->data.id == id) {
       prev->next = curr->next;
        delete curr;
         count--;
         return true;
         }
          prev = curr;
          curr = curr->next;
        }

        return false;
    }

 void display() {
  if (top == NULL) 
  cout << "Stack is empty" << endl;
   return;
   
   Node* curr = top;
    while (curr != NULL) {
   cout << "ID: " << curr->data.id
    << " | Student: " << curr->data.studentName
    << " | Status: " << curr->data.status << endl;
     curr = curr->next;
        }
    }
};

#endif
