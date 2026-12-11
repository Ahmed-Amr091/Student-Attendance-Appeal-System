#include "Appeal.hpp"
#include "LinkedList.hpp"
#include "BST.h"
#include <iostream>
using namespace std;
int main()
{
    BST tree;
    AppealList list;
    int choice , id;
    do{
        cout<<"=== Student Attendance Appeal System === "<<endl;
        cout<<"1. Submit new appeal "<<endl;
        cout<<"2. Search appeal by id "<<endl;
        cout<<"3. Delete a record "<<endl;
        cout<<"4. Show all records sorted by id "<<endl;
        cout<<"5. Show pending appeals "<<endl;
        cout<<"6. Show all records "<<endl;
        cout<<"0. Exit "<<endl;

        cout<<"Enter your choice "<<endl;
        cin>>choice;
        switch (choice){
            case 1:{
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
            cout<<"Appeal added successfully "<<endl;
            }
            else{
             cout<<"ID already exists "<<endl;
            }
            break;
        }
           case 2:{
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
            break;
        }
           case 3:{
            cout<<"Enter id to delete "<<endl;
            cin>>id;
            if(tree.Remove(id)){
               list.Remove(id); 
            cout<<"Record delete successfully "<<endl;
            }
            else{
                cout<<"Record not found "<<endl;
            }
            break;
           }
           case 4:{
            if(tree.IsEmpty())
            cout<<"Tree is empty "<<endl;
            else{
                tree.InOrder();
            }
            break;
           }
           case 5:{
            string status = "pending ";
            cout<<"Pending appeals "<<endl;
            list.DisplayByStatus(status);
            break;
           }
           case 6:{
            cout<<"All appeals "<<endl;
            list.DisplayAll();
            break;
           }
           case 0:{
            cout<<"Goodbye "<<endl;
            break;
           }
           default:
           cout<<"Invalid choice "<<endl;
        }
    } while(choice != 0);
     return 0;   
}
