#include <iostream>
#include <fstream>
#include <string>
#include "header.h"
using namespace std;

// Stock items are stored in parallel arrays (same index = same item)
// and saved in stock.txt

string sName[100];
int sQuantity[100];
double sCostPrice[100];
double sSellPrice[100];
int sCount = 0;


// 0. File handling

void loadStock() {

    string name;
    int quantity;
    double costPrice, sellPrice;

    sCount = 0;

    ifstream in("stock.txt");

    while (sCount < 100 && in >> name >> quantity >> costPrice >> sellPrice) {

        sName[sCount] = name;
        sQuantity[sCount] = quantity;
        sCostPrice[sCount] = costPrice;
        sSellPrice[sCount] = sellPrice;

        sCount++;
    }

    in.close();
}

// quantities change when items are sold or restocked, so the whole file is rewritten

void saveStock() {

    ofstream out("stock.txt");
    out.precision(10);

    for (int i = 0; i < sCount; i++) {

        out << sName[i] << " " << sQuantity[i] << " "
            << sCostPrice[i] << " " << sSellPrice[i] << endl;
    }

    out.close();
}


// 1. Find Item (returns index, or -1 if not found)

int findItem(string name) {

    for (int i = 0; i < sCount; i++) {

        if (sName[i] == name) {
            return i;
        }
    }

    return -1;
}


// 2. Display One Item

void printItem(int i) {

    cout << "\nName: " << sName[i];
    cout << "\nQuantity: " << sQuantity[i];
    cout << "\nCost Price: Rs. " << sCostPrice[i];
    cout << "\nSelling Price: Rs. " << sSellPrice[i] << endl;

    cout << "----------------------" << endl;
}


// 2b. List Item Names (short list, shown before selling or restocking)

void listItems() {

    cout << "\nAvailable items:" << endl;

    for (int i = 0; i < sCount; i++) {

        cout << sName[i] << " - " << sQuantity[i] << " units - Sell Rs. " << sSellPrice[i]
             << " - Cost Rs. " << sCostPrice[i] << endl;
    }

    cout << endl;
}


// 3. Display All Stock (Recursion - Overloading - 1)

void displayStock(int index) {

    if (index == sCount) {
        return;
    }

    printItem(index);

    displayStock(index + 1);
}


// 4. Display One Item by Name (Overloading - 2)

void displayStock(string name) {

    int i = findItem(name);

    if (i == -1) {
        cout << "Item not found!" << endl;
    } else {
        printItem(i);
    }
}


// 5. Calculate Total Stock Value at cost price (Recursion + Pointer)

double stockValue(int *quantities, double *costs, int index) {

    if (index == sCount) {
        return 0;
    }

    return quantities[index] * costs[index] + stockValue(quantities, costs, index + 1);
}


// 5b. Used by other modules (financial overview)

double getStockValue() {

    return stockValue(sQuantity, sCostPrice, 0);
}

int getItemCount() {

    return sCount;
}


// 6. Add New Item (the opening stock is bought, so it is recorded as an expense)

void addNewItem() {

    string name;
    int quantity = 0;
    double costPrice = 0;
    double sellPrice = 0;

    if (sCount >= 100) {
        cout << "Stock limit reached!" << endl;
        return;
    }

    cout << "Enter item name (one word): ";
    cin >> name;

    if (findItem(name) != -1) {
        cout << "Item already exists! Use Restock instead." << endl;
        return;
    }

    cout << "Enter quantity: ";
    cin >> quantity;

    cout << "Enter cost price (per unit): ";
    cin >> costPrice;

    cout << "Enter selling price (per unit): ";
    cin >> sellPrice;

    if (quantity < 0 || costPrice <= 0 || sellPrice <= 0) {
        cout << "Invalid quantity or price!" << endl;
        return;
    }

    if (quantity > 0) {

        if (!addTransaction("Expense", "Stock", quantity * costPrice, "Purchase_" + name)) {
            cout << "Item not added because the purchase could not be recorded." << endl;
            return;
        }
    }

    sName[sCount] = name;
    sQuantity[sCount] = quantity;
    sCostPrice[sCount] = costPrice;
    sSellPrice[sCount] = sellPrice;
    sCount++;

    saveStock();

    cout << "Item added successfully!" << endl;
}


// 7. Restock Item (supply, recorded as an expense)
// Also used by Transaction Management > Record Purchase

void restockItem() {

    string name;
    int quantity = 0;

    if (sCount == 0) {
        cout << "No items in stock! Add items in Inventory first." << endl;
        return;
    }

    listItems();

    cout << "Enter item name: ";
    cin >> name;

    int i = findItem(name);

    if (i == -1) {
        cout << "Item not found!" << endl;
        return;
    }

    cout << "Enter quantity to add: ";
    cin >> quantity;

    if (quantity <= 0) {
        cout << "Quantity must be greater than 0!" << endl;
        return;
    }

    if (!addTransaction("Expense", "Stock", quantity * sCostPrice[i], "Restock_" + name)) {
        cout << "Restock cancelled because the purchase could not be recorded." << endl;
        return;
    }

    sQuantity[i] = sQuantity[i] + quantity;

    saveStock();

    cout << "Stock updated! " << name << " now has " << sQuantity[i] << " units." << endl;
}


// 8. Sell Item (reduces stock, recorded as income)
// Also used by Transaction Management > Record Sale

void sellItem() {

    string name;
    int quantity = 0;

    if (sCount == 0) {
        cout << "No items in stock! Add items in Inventory first." << endl;
        return;
    }

    listItems();

    cout << "Enter item name: ";
    cin >> name;

    int i = findItem(name);

    if (i == -1) {
        cout << "Item not found!" << endl;
        return;
    }

    cout << "Enter quantity to sell: ";
    cin >> quantity;

    if (quantity <= 0) {
        cout << "Quantity must be greater than 0!" << endl;
        return;
    }

    if (quantity > sQuantity[i]) {
        cout << "Not enough stock! Available: " << sQuantity[i] << endl;
        return;
    }

    double total = quantity * sSellPrice[i];

    if (!addTransaction("Income", "Sales", total, "Sale_" + name)) {
        cout << "Sale cancelled because it could not be recorded." << endl;
        return;
    }

    sQuantity[i] = sQuantity[i] - quantity;

    saveStock();

    cout << "Sold " << quantity << " x " << name << " for Rs. " << total << endl;
    cout << "Remaining stock: " << sQuantity[i] << endl;
}


// 9. Low Stock Report

void lowStockReport() {

    int limit = 0;
    int found = 0;

    cout << "Show items with quantity below: ";
    cin >> limit;

    for (int i = 0; i < sCount; i++) {

        if (sQuantity[i] < limit) {
            printItem(i);
            found++;
        }
    }

    if (found == 0) {
        cout << "No items below " << limit << " units." << endl;
    }
}


// 10. Inventory and Supply Management Menu

void inventoryMenu() {

    int choice;

    do {

        cout << "\n===== INVENTORY AND SUPPLY MANAGEMENT =====";
        cout << "\n1. Add New Item";
        cout << "\n2. Display All Stock";
        cout << "\n3. Search Item";
        cout << "\n4. Restock Item";
        cout << "\n5. Sell Item";
        cout << "\n6. Low Stock Report";
        cout << "\n7. Total Stock Value";
        cout << "\n0. Back to Main Menu";

        cout << "\nEnter choice: ";
        choice = getChoice();

        switch (choice) {

            case 1:

                addNewItem();

                break;

            case 2:

                if (sCount == 0)
                    cout << "No items in stock!" << endl;
                else
                    displayStock(0);

                break;

            case 3: {

                string name;

                cout << "Enter item name: ";
                cin >> name;

                displayStock(name);

                break;
            }

            case 4:

                restockItem();

                break;

            case 5:

                sellItem();

                break;

            case 6:

                lowStockReport();

                break;

            case 7:

                cout << "Total Stock Value: Rs. "
                     << stockValue(sQuantity, sCostPrice, 0) << endl;

                break;

            case 0:

                cout << "Returning to main menu..." << endl;

                break;

            default:

                cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);
}
