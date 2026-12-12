#include <iostream>
#include "header.h"
using namespace std;

// Summary module: financial analysis and reporting
// It only reads the data of the transactions and inventory modules


// 1. Date to day number (used for the seven-day summary)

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


// 2. Profit / Loss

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


// 3. Seven-Day Summary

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


// 4. Business Overview (uses both transactions and inventory)

void businessOverview() {

    cout << "\n===== BUSINESS OVERVIEW =====";
    cout << "\nTotal Transactions: " << tCount;
    cout << "\nItems in Stock: " << getItemCount();
    cout << "\nStock Value (at cost): Rs. " << getStockValue();

    showProfitLoss(totalIncome(tAmount, tType, 0), totalExpenses(tAmount, tType, 0));
}


// 5. Financial Analysis and Reporting Menu

void financialMenu() {

    int choice;

    do {

        cout << "\n===== FINANCIAL ANALYSIS AND REPORTING =====";
        cout << "\n1. Total Income";
        cout << "\n2. Total Expenses";
        cout << "\n3. Profit / Loss";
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

            case 0:

                cout << "Returning to main menu..." << endl;

                break;

            default:

                cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);
}


// 6. Summary Menu

void summaryMenu() {

    int choice;

    do {

        cout << "\n===== SUMMARY =====";
        cout << "\n1. Seven-Day Summary";
        cout << "\n2. Business Overview";
        cout << "\n0. Back to Main Menu";

        cout << "\nEnter choice: ";
        choice = getChoice();

        switch (choice) {

            case 1:

                sevenDaySummary();

                break;

            case 2:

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
