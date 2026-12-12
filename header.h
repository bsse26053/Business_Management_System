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
// arrays are created in transactions.cpp, extern lets other files read them
extern string tType[100];
extern double tAmount[100];
extern int tDay[100];
extern int tMonth[100];
extern int tYear[100];
extern int tCount;

void loadTransactions();
bool addTransaction(string type, string category, double amount);
bool addTransaction(string type, string category, double amount, string description);
double totalIncome(double *amounts, string *types, int index);
double totalExpenses(double *amounts, string *types, int index);
void transactionMenu();

// ---------- summary.cpp (reports, no data file of its own) ----------
int dateToDays(int day, int month, int year);
void showProfitLoss(double income, double expenses);
void sevenDaySummary();
void businessOverview();
void financialMenu();
void summaryMenu();

// ---------- inventory.cpp (saved in stock.txt) ----------
void loadStock();
void sellItem();
void restockItem();
double getStockValue();
int getItemCount();
void inventoryMenu();

#endif
