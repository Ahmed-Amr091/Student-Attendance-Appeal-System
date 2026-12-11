#pragma once
#include <iostream>
using namespace std;

struct Appeal
{
    int id = 0;
    string StudentName;
    string course;
    string date;
    string reason;
    string status = "pending";

    void display()
    {
        cout << "ID: " << id << endl;
        cout << "| student: " << StudentName << endl;
        cout << "| Date: " << date << endl;
        cout << "| status: " << status << endl;
        cout << "| reason: " << reason << endl;
    }
};
