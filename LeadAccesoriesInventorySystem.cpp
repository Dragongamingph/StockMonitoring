#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <ctime>
#include <iomanip>

using namespace std;

struct Item {
    int id;
    string name;
    int quantity;
};

vector<Item> inventory;

const string FILE_NAME = "inventory.csv";
const string LOG_FILE = "logs.txt";


// ================= LOG SYSTEM =================
void writeLog(string action) {
    ofstream logFile(LOG_FILE, ios::app);

    time_t now = time(0);
    char* dt = ctime(&now);

    logFile << "\n" << dt;
    logFile << action << endl;
    logFile.seekp(-1, ios_base::cur); // remove newline
    logFile << "\n==========================\n";
    logFile.close();
}


// ================= FIND ITEM =================
int findItem(int id) {
    for (int i = 0; i < inventory.size(); i++) {
        if (inventory[i].id == id) {
            return i;
        }
    }
    return -1;
}


// ================= SAVE FILE =================
void saveToFile() {
    ofstream file(FILE_NAME);

    for (const auto& item : inventory) {
        file << item.id << ","
             << item.name << ","
             << item.quantity << endl;
    }

    file.close();
}


// ================= LOAD FILE =================
void loadFromFile() {
    ifstream file(FILE_NAME);

    if (!file) return;

    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string temp;

        Item item;

        getline(ss, temp, ',');
        item.id = stoi(temp);

        getline(ss, item.name, ',');

        getline(ss, temp, ',');
        item.quantity = stoi(temp);

        inventory.push_back(item);
    }

    file.close();
}


// ================= ADD ITEM =================
void addItem() {
    Item item;

    cout << "\nEnter Item ID: ";
    cin >> item.id;

    if (findItem(item.id) != -1) {
        cout << "Item ID already exists!\n";
        return;
    }

    cin.ignore();

    cout << "Enter Item Name: ";
    getline(cin, item.name);

    cout << "Enter Quantity: ";
    cin >> item.quantity;

    inventory.push_back(item);

    saveToFile();

    writeLog("Added Item: " + item.name);

    cout << "Item added successfully!\n";
}


// ================= EDIT ITEM =================
void editItem() {
    int id;

    cout << "\nEnter Item ID to Edit: ";
    cin >> id;

    int index = findItem(id);

    if (index == -1) {
        cout << "Item not found!\n";
        return;
    }

    cin.ignore();

    cout << "Enter New Name: ";
    getline(cin, inventory[index].name);

    cout << "Enter New Quantity: ";
    cin >> inventory[index].quantity;

    saveToFile();

    writeLog("Edited Item ID: " + to_string(id));

    cout << "Item updated successfully!\n";
}


// ================= DELETE ITEM =================
void deleteItem() {
    int id;

    cout << "\nEnter Item ID to Delete: ";
    cin >> id;

    int index = findItem(id);

    if (index == -1) {
        cout << "Item not found!\n";
        return;
    }

    string deletedName = inventory[index].name;

    inventory.erase(inventory.begin() + index);

    saveToFile();

    writeLog("\nDeleted Item: " + deletedName);

    cout << "Item deleted successfully!\n";
}


// ================= SEARCH ITEM =================
void searchItem() {
    int id;

    cout << "\nEnter Item ID to Search: ";
    cin >> id;

    int index = findItem(id);

    if (index == -1) {
        cout << "Item not found!\n";
        return;
    }

    cout << "\n===== ITEM FOUND =====\n";
    cout << "ID: " << inventory[index].id << endl;
    cout << "Name: " << inventory[index].name << endl;
    cout << "Quantity: " << inventory[index].quantity << endl;
}


// ================= STOCK IN =================
void stockIn() {
    int id, qty;

    cout << "\nEnter Item ID: ";
    cin >> id;

    int index = findItem(id);

    if (index == -1) {
        cout << "Item not found!\n";
        return;
    }

    cout << "Enter Quantity to Add: ";
    cin >> qty;

    inventory[index].quantity += qty;

    saveToFile();

    writeLog("Stock IN: " + inventory[index].name +
             " +" + to_string(qty));

    cout << "Stock updated successfully!\n";
}


// ================= STOCK OUT =================
void stockOut() {
    int id, qty;
    string dtn;

    cout << "\nEnter Item ID: ";
    cin >> id;

    int index = findItem(id);

    if (index == -1) {
        cout << "Item not found!\n";
        return;
    }

    cout << "Enter Quantity to Remove: ";
    cin >> qty;

    if (qty > inventory[index].quantity) {
        cout << "Not enough stock!\n";
        return;
    }

    cout << "Enter The Destination : "; 
    cin >> dtn;
    

    inventory[index].quantity -= qty;

    saveToFile();

    writeLog("Stock OUT: " + inventory[index].name +
             " -"  + to_string(qty) + "\nDestination : " + dtn);

    cout << "Stock updated successfully!\n";
}


// ================= DISPLAY INVENTORY =================
void displayInventory() {

    cout << "\n================ INVENTORY ================\n";

    if (inventory.empty()) {
        cout << "No items available.\n";
        return;
    }

    // TABLE HEADER
    cout << left
         << setw(10) << "ID"
         << setw(25) << "NAME"
         << setw(15) << "QUANTITY"
         << setw(15) << "STATUS"
         << endl;

    cout << "------------------------------------------------------------\n";

    // TABLE DATA
    for (const auto& item : inventory) {

        string status = "OK";

        if (item.quantity <= 5) {
            status = "LOW STOCK";
        }

        cout << left
             << setw(10) << item.id
             << setw(25) << item.name
             << setw(15) << item.quantity
             << setw(15) << status
             << endl;
    }

    cout << "------------------------------------------------------------\n";
}

// ================= MAIN =================
int main() {
    loadFromFile();

    int choice;

    do {
        displayInventory();
        cout << "=================================================\n\n";
        cout << "   LEAD ACCESSORIES STOCK MANAGEMENT SYSTEM\n";
        cout << "   by. Rafael Rodriguez\n\n";
        cout << "=================================================\n\n";
        cout << "1. Add Item\n";
        cout << "2. Edit Item\n";
        cout << "3. Delete Item\n";
        cout << "4. Search Item\n";
        cout << "5. Stock IN\n";
        cout << "6. Stock OUT\n";
        cout << "7. Display Inventory\n";
        cout << "8. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addItem();
                break;

            case 2:
                editItem();
                break;

            case 3:
                deleteItem();
                break;

            case 4:
                searchItem();
                break;

            case 5:
                stockIn();
                break;

            case 6:
                stockOut();
                break;

            case 7:
                displayInventory();
                break;

            case 8:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 8);

    return 0;
}