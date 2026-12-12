#include "Appeal.hpp"
#include "LinkedList.hpp"
#include "BST.h"
#include "queue.h"
#include "Stack.h"
#include <iostream>
using namespace std;
void showMenu(){
        cout<<endl;
        cout<<"=== Student Attendance Appeal System === "<<endl;
        cout<<"1. Submit new appeal "<<endl;
        cout<<"2. Search appeal by id "<<endl;
        cout<<"3. Delete a record "<<endl;
        cout<<"4. Show all records sorted by id "<<endl;
        cout<<"5. Show pending appeals "<<endl;
        cout<<"6. Show all records "<<endl;
        cout<<"7. Review next appeal "<<endl;
        cout<<"8. Show recent decisions "<<endl;
        cout<<"0. Exit "<<endl;
        cout<<"Enter your choice "<<endl;
}
void submitAppeal(BST &tree ,AppealList &list ,AppealQueue &queue){
        Appeal a;
        cout<<"Enter appeal id "<<endl;
        cin>>a.id;
        cout<<"Enter student name "<<endl;
        cin>>a.StudentName;
        cout<<"Enter course "<<endl;
        cin>>a.course;
        cout<<"Enter date "<<endl;
        cin>>a.date;
        cout<<"Enter reason "<<endl;
        cin>>a.reason;
        if(tree.Insert(a)){
        list.Insert(a);
        queue.enqueue(a);
        cout<<"Appeal added successfully "<<endl;
        }
        else{
        cout<<"ID already exists "<<endl;
        }
        }
void searchAppeal(BST &tree){
        int id;
        cout<<"Enter id to search "<<endl;
        cin>>id;
        Appeal *a = tree.Search(id);
        if(a != NULL){
        cout<<"Appeal found "<<endl;
        a->display();
        }
        else{
        cout<<"Appeal not found "<<endl;
        }
        }
void deleteRecord(BST &tree ,AppealList &list ,
                  AppealQueue &queue,Stack &stack){
        int id;
        cout<<"Enter id to delete "<<endl;
        cin>>id;
        if(tree.Remove(id)){
        list.Remove(id); 
        stack.removeByID(id);
        cout<<"Record delete successfully "<<endl;
        }
        else{
        cout<<"Record not found "<<endl;
        }
        }
void showSortedByID(BST &tree){
        if(tree.IsEmpty())
        cout<<"Tree is empty "<<endl;
        else{
        tree.InOrder();
        }
        }
void showPending(AppealList &list){
        string status = "pending ";
        cout<<"Pending appeals "<<endl;
        list.DisplayByStatus(status);
        }
void showAll(AppealList &list){
        cout<<"All appeals "<<endl;
        list.DisplayAll();
        }
void reviewNextAppeal(AppealQueue &queue ,Stack &stack){
        Appeal a;
        if(queue.deque(a)){
        cout<<"Reviewing next appeal "<<endl;
        a.display();
        stack.push(a);
        cout<<"Appeal reviewed succssfully "<<endl;
        }
}
void showRecentDecisions(Stack &stack){
        cout<<"Recent decisions "<<endl;
        stack.display();
}
int main(){
    BST tree;
    AppealList list;
    AppealQueue queue;
    Stack stack;
    int choice;
    do{
        showMenu();
        cin>>choice;
        cout<<endl;
        switch(choice){
            case 1:submitAppeal(tree ,list ,queue); break;
            case 2:searchAppeal(tree); break;
            case 3:deleteRecord(tree , list , queue ,stack); break;
            case 4:showSortedByID(tree); break;
            case 5:showPending(list); break;
            case 6:showAll(list); break;
            case 7:reviewNextAppeal(queue , stack); break;
            case 8:showRecentDecisions(stack); break;
            case 0:cout<<"Goodbye "<<endl; break;
            default:cout<<"Invalid choice "<<endl; 
        }
    } while(choice != 0);
    return 0;
}    