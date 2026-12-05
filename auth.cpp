#include <iostream>
#include <fstream>
#include <string>
#include "header.h"
using namespace std;

int findUser(string names[], int count, string username)
{
    for(int i = 0; i < count; i++)
    {
        if(names[i] == username)
        {
            return i;
        }
    }
    return -1;
}

void loadUsers(string names[], string passwords[], int &count)
{
    string u;
    string p;
    count = 0;
    ifstream in("users.txt");
    while(count < 100 && in>>u>>p)
    {
        names[count] = u;
        passwords[count] = p;
        count++;
    }
    in.close();
}

void saveUserToFile(string username, string password)
{
    ofstream out("users.txt", ios::app);
    out<<username<<" "<<password<<endl;
    out.close();
}

void createUser(string names[], string passwords[], int &count)
{
    string username;
    string password;
    if(count >= 100)
    {
        cout<<"User limit reached."<<endl;
        return;
    }
    cout<<"Enter new username:";
    cin>>username;
    if(username == "admin" || findUser(names, count, username) != -1)
    {
        cout<<"Username already taken."<<endl;
        return;
    }
    cout<<"Enter new password:";
    cin>>password;
    names[count] = username;
    passwords[count] = password;
    count++;
    saveUserToFile(username, password);
    cout<<"User created successfully."<<endl;
}

void viewUsers(string names[], int count)
{
    cout<<"Registered users:"<<endl;
    if(count == 0)
    {
        cout<<"No users created yet."<<endl;
    }
    for(int i = 0; i < count; i++)
    {
        cout<<i + 1<<". "<<names[i]<<endl;
    }
}

// returns 0 = failed, 1 = admin, 2 = normal user
int login(string names[], string passwords[], int count, string &loggedInName)
{
    string username;
    string password;
    cout<<"Enter username:";
    cin>>username;
    cout<<"Enter password:";
    cin>>password;
    if(username == "admin" && password == "admin123")
    {
        loggedInName = username;
        return 1;
    }
    int index = findUser(names, count, username);
    if(index != -1 && passwords[index] == password)
    {
        loggedInName = username;
        return 2;
    }
    return 0;
}
