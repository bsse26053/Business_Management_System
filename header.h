#ifndef HEADER_H
#define HEADER_H

#include <string>
using namespace std;

// ---------- main.cpp ----------
int getChoice();

// ---------- auth.cpp (login and users, saved in users.txt) ----------
int findUser(string names[], int count, string username);
void loadUsers(string names[], string passwords[], int &count);
void saveUserToFile(string username, string password);
void createUser(string names[], string passwords[], int &count);
void viewUsers(string names[], int count);
int login(string names[], string passwords[], int count, string &loggedInName);

// ---------- transactions.cpp (saved in transactions.txt) ----------
void loadTransactions();
bool addTransaction(string type, string category, double amount);
bool addTransaction(string type, string category, double amount, string description);
void transactionMenu();
void financialMenu();

// ---------- inventory.cpp (saved in stock.txt) ----------
void loadStock();
void sellItem();
void restockItem();
double getStockValue();
int getItemCount();
void inventoryMenu();

#endif
