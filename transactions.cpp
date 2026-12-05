#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include "header.h"
using namespace std;

// Transactions are stored in parallel arrays (same index = same transaction)
// and saved in transactions.txt

int tId[100];
string tType[100];
string tCategory[100];
double tAmount[100];
string tDescription[100];
int tDay[100];
int tMonth[100];
int tYear[100];
int tCount = 0;
int nextTransactionID = 1;


// 0. File handling

void loadTransactions() {

    int id, day, month, year;
    string type, category, description;
    double amount;

    tCount = 0;
    nextTransactionID = 1;

    ifstream in("transactions.txt");

    while (tCount < 100 && in >> id >> type >> category >> amount >> description >> day >> month >> year) {

        tId[tCount] = id;
        tType[tCount] = type;
        tCategory[tCount] = category;
        tAmount[tCount] = amount;
        tDescription[tCount] = description;
        tDay[tCount] = day;
        tMonth[tCount] = month;
        tYear[tCount] = year;

        if (id >= nextTransactionID) {
            nextTransactionID = id + 1;
        }

        tCount++;
    }

    in.close();
}

void saveTransactionToFile(int i) {

    ofstream out("transactions.txt", ios::app);
    out.precision(10);

    out << tId[i] << " " << tType[i] << " " << tCategory[i] << " "
        << tAmount[i] << " " << tDescription[i] << " "
        << tDay[i] << " " << tMonth[i] << " " << tYear[i] << endl;

    out.close();
}


// 1. Add Transaction (Function Overloading - 1)

bool addTransaction(string type, string category, double amount, string description, int day, int month, int year) {

    if (tCount >= 100) {
        cout << "Transaction limit reached!" << endl;
        return false;
    }

    if (type != "Income" && type != "Expense") {
        cout << "Type must be Income or Expense!" << endl;
        return false;
    }

    if (amount <= 0) {
        cout << "Amount must be greater than 0!" << endl;
        return false;
    }

    if (day < 1 || day > 31 || month < 1 || month > 12 || year < 2000) {
        cout << "Invalid date!" << endl;
        return false;
    }

    tId[tCount] = nextTransactionID;
    tType[tCount] = type;
    tCategory[tCount] = category;
    tAmount[tCount] = amount;
    tDescription[tCount] = description;
    tDay[tCount] = day;
    tMonth[tCount] = month;
    tYear[tCount] = year;

    tCount++;
    nextTransactionID++;

    saveTransactionToFile(tCount - 1);

    cout << "Transaction added successfully!" << endl;

    return true;
}


// 2. Add Transaction (Function Overloading - 2)
// Takes today's date from the system, used by other modules (for example inventory)

bool addTransaction(string type, string category, double amount, string description) {

    time_t now = time(0);
    tm *today = localtime(&now);

    int day = today->tm_mday;
    int month = today->tm_mon + 1;
    int year = today->tm_year + 1900;

    return addTransaction(type, category, amount, description, day, month, year);
}


// 2b. Add Transaction (Function Overloading - 3)

bool addTransaction(string type, string category, double amount) {

    return addTransaction(type, category, amount, "Added_by_another_module");
}


// 3. Display One Transaction

void printTransaction(int i) {

    cout << "\nID: " << tId[i];
    cout << "\nType: " << tType[i];
    cout << "\nCategory: " << tCategory[i];
    cout << "\nAmount: " << tAmount[i];
    cout << "\nDescription: " << tDescription[i];

    cout << "\nDate: " << tDay[i] << "/"
         << tMonth[i] << "/"
         << tYear[i] << endl;

    cout << "----------------------" << endl;
}


// 4. Display All Transactions (Recursion)

void displayTransactions(int index) {

    if (index == tCount) {
        return;
    }

    printTransaction(index);

    displayTransactions(index + 1);
}


// 5. Display Transactions by Type (Overloading - 1)

void displayTransactions(string type) {

    for (int i = 0; i < tCount; i++) {

        if (tType[i] == type) {
            printTransaction(i);
        }
    }
}


// 6. Display Transactions by Category (Overloading - 2)

void displayTransactions(string type, string category) {

    for (int i = 0; i < tCount; i++) {

        if (tType[i] == type && tCategory[i] == category) {
            printTransaction(i);
        }
    }
}


// 7. Calculate Total Income (Recursion + Pointer)

double totalIncome(double *amounts, string *types, int index) {

    if (index == tCount) {
        return 0;
    }

    if (types[index] == "Income") {
        return amounts[index] + totalIncome(amounts, types, index + 1);
    }

    return totalIncome(amounts, types, index + 1);
}


// 8. Calculate Total Expenses (Recursion + Pointer)

double totalExpenses(double *amounts, string *types, int index) {

    if (index == tCount) {
        return 0;
    }

    if (types[index] == "Expense") {
        return amounts[index] + totalExpenses(amounts, types, index + 1);
    }

    return totalExpenses(amounts, types, index + 1);
}


// 9. Transaction Management Menu
// Sales and purchases are linked with inventory:
// the stock changes and the transaction is recorded together

void transactionMenu() {

    int choice;

    do {

        cout << "\n===== TRANSACTION MANAGEMENT =====";
        cout << "\n1. Record Sale (reduces stock)";
        cout << "\n2. Record Purchase (adds stock)";
        cout << "\n3. Add Other Transaction (rent, salary, etc.)";
        cout << "\n4. Display All Transactions";
        cout << "\n5. Display Income";
        cout << "\n6. Display Expenses";
        cout << "\n7. Search by Category";
        cout << "\n8. Total Income";
        cout << "\n9. Total Expenses";
        cout << "\n0. Back to Main Menu";

        cout << "\nEnter choice: ";
        choice = getChoice();

        switch (choice) {

            case 1:

                sellItem();

                break;

            case 2:

                restockItem();

                break;

            case 3: {

                string type, category, description;
                double amount = 0;
                int day = 0, month = 0, year = 0;

                cout << "Enter type (Income/Expense): ";
                cin >> type;

                cout << "Enter category: ";
                cin >> category;

                if (category == "Sales" || category == "Stock") {
                    cout << "Use Record Sale or Record Purchase for stock items!" << endl;
                    break;
                }

                cout << "Enter amount: ";
                cin >> amount;

                cout << "Enter description (one word): ";
                cin >> description;

                cout << "Enter day: ";
                cin >> day;

                cout << "Enter month: ";
                cin >> month;

                cout << "Enter year: ";
                cin >> year;

                addTransaction(type, category, amount, description, day, month, year);

                break;
            }

            case 4:

                if (tCount == 0)
                    cout << "No transactions found!" << endl;
                else
                    displayTransactions(0);

                break;

            case 5:

                displayTransactions("Income");

                break;

            case 6:

                displayTransactions("Expense");

                break;

            case 7: {

                string type, category;

                cout << "Enter type: ";
                cin >> type;

                cout << "Enter category: ";
                cin >> category;

                displayTransactions(type, category);

                break;
            }

            case 8:

                cout << "Total Income: Rs. "
                     << totalIncome(tAmount, tType, 0) << endl;

                break;

            case 9:

                cout << "Total Expenses: Rs. "
                     << totalExpenses(tAmount, tType, 0) << endl;

                break;

            case 0:

                cout << "Returning to main menu..." << endl;

                break;

            default:

                cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);
}


// 10. Date to day number (used for the seven-day summary)

int dateToDays(int day, int month, int year) {

    int monthDays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    int y = year;

    if (month <= 2) {
        y = year - 1;
    }

    int days = 365 * year + y / 4 - y / 100 + y / 400;

    for (int m = 0; m < month - 1; m++) {
        days = days + monthDays[m];
    }

    return days + day;
}


// 11. Profit / Loss

void showProfitLoss(double income, double expenses) {

    cout << "\nTotal Income: Rs. " << income;
    cout << "\nTotal Expenses: Rs. " << expenses;

    if (income > expenses) {
        cout << "\nProfit: Rs. " << income - expenses << endl;
    } else if (expenses > income) {
        cout << "\nLoss: Rs. " << expenses - income << endl;
    } else {
        cout << "\nNo profit, no loss" << endl;
    }
}


// 12. Seven-Day Summary

void sevenDaySummary() {

    int day, month, year;
    int found = 0;
    double income = 0;
    double expenses = 0;

    cout << "Enter start day: ";
    cin >> day;

    cout << "Enter start month: ";
    cin >> month;

    cout << "Enter start year: ";
    cin >> year;

    if (day < 1 || day > 31 || month < 1 || month > 12 || year < 2000) {
        cout << "Invalid date!" << endl;
        return;
    }

    int start = dateToDays(day, month, year);

    for (int i = 0; i < tCount; i++) {

        int d = dateToDays(tDay[i], tMonth[i], tYear[i]);

        if (d >= start && d <= start + 6) {

            found++;

            if (tType[i] == "Income") {
                income = income + tAmount[i];
            } else {
                expenses = expenses + tAmount[i];
            }
        }
    }

    cout << "\n----- 7 Days from " << day << "/" << month << "/" << year << " -----";
    cout << "\nTransactions in this period: " << found;

    showProfitLoss(income, expenses);
}


// 13. Business Overview (uses both transactions and inventory)

void businessOverview() {

    cout << "\n===== BUSINESS OVERVIEW =====";
    cout << "\nTotal Transactions: " << tCount;
    cout << "\nItems in Stock: " << getItemCount();
    cout << "\nStock Value (at cost): Rs. " << getStockValue();

    showProfitLoss(totalIncome(tAmount, tType, 0), totalExpenses(tAmount, tType, 0));
}


// 14. Financial Analysis and Reporting Menu

void financialMenu() {

    int choice;

    do {

        cout << "\n===== FINANCIAL ANALYSIS AND REPORTING =====";
        cout << "\n1. Total Income";
        cout << "\n2. Total Expenses";
        cout << "\n3. Profit / Loss";
        cout << "\n4. Seven-Day Summary";
        cout << "\n5. Business Overview";
        cout << "\n0. Back to Main Menu";

        cout << "\nEnter choice: ";
        choice = getChoice();

        switch (choice) {

            case 1:

                cout << "Total Income: Rs. "
                     << totalIncome(tAmount, tType, 0) << endl;

                break;

            case 2:

                cout << "Total Expenses: Rs. "
                     << totalExpenses(tAmount, tType, 0) << endl;

                break;

            case 3:

                showProfitLoss(totalIncome(tAmount, tType, 0), totalExpenses(tAmount, tType, 0));

                break;

            case 4:

                sevenDaySummary();

                break;

            case 5:

                businessOverview();

                break;

            case 0:

                cout << "Returning to main menu..." << endl;

                break;

            default:

                cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);
}
