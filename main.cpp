#include <iostream>
#include <string>
#include "header.h"
using namespace std;

// reads a menu choice, returns -1 if the user typed something that is not a number
int getChoice() {
  int choice;
  cin >> choice;
  if (cin.fail()) {
    cin.clear();
    cin.ignore(1000, '\n');
    return -1;
  }
  return choice;
}

void userManagementMenu(string names[], string passwords[], int &count) {
  int choice = 0;
  while (choice != 3) {
    cout << endl;
    cout << "----- USER MANAGEMENT -----" << endl;
    cout << "1. Create user" << endl;
    cout << "2. View users" << endl;
    cout << "3. Back" << endl;
    cout << "Enter choice: ";
    choice = getChoice();
    switch (choice) {
    case 1:
      createUser(names, passwords, count);
      break;
    case 2:
      viewUsers(names, count);
      break;
    case 3:
      break;
    default:
      cout << "Invalid choice" << endl;
    }
  }
}

int main() {
  string userNames[100];
  string userPasswords[100];
  int userCount = 0;
  string loggedInName;
  int role;
  int attempts;
  int choice = 0;
  int menuChoice;

  loadUsers(userNames, userPasswords, userCount);
  loadTransactions();
  loadStock();

  while (choice != 2) {
    cout << endl;
    cout << "===== BUSINESS MANAGEMENT SYSTEM =====" << endl;
    cout << "1. Login" << endl;
    cout << "2. Exit" << endl;
    cout << "Enter choice: ";
    choice = getChoice();
    switch (choice) {
    case 1:
      role = 0;
      attempts = 0;
      while (attempts < 3 && role == 0) {
        role = login(userNames, userPasswords, userCount, loggedInName);
        if (role == 0) {
          attempts++;
          cout << "Incorrect username or password" << endl;
        }
      }
      if (role == 0) {
        cout << "Too many failed attempts" << endl;
        break;
      }
      menuChoice = -1;
      while (menuChoice != 0) {
        cout << endl;
        cout << "===== MAIN MENU (" << loggedInName << ") =====" << endl;
        cout << "1. Transaction Management" << endl;
        cout << "2. Inventory and Supply Management" << endl;
        cout << "3. Financial Analysis and Reporting" << endl;
        cout << "4. Summary" << endl;
        if (role == 1) {
          cout << "5. Manage Users" << endl;
        }
        cout << "0. Logout" << endl;
        cout << "Enter choice: ";
        menuChoice = getChoice();
        switch (menuChoice) {
        case 1:
          transactionMenu();
          break;
        case 2:
          inventoryMenu();
          break;
        case 3:
          financialMenu();
          break;
        case 4:
          summaryMenu();
          break;
        case 5:
          if (role == 1) {
            userManagementMenu(userNames, userPasswords, userCount);
          } else {
            cout << "Invalid choice" << endl;
          }
          break;
        case 0:
          cout << "Logged out" << endl;
          break;
        default:
          cout << "Invalid choice" << endl;
        }
      }
      break;
    case 2:
      cout << "Exiting..." << endl;
      break;
    default:
      cout << "Invalid choice" << endl;
    }
  }
  return 0;
}
