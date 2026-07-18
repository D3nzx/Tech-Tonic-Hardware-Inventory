#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm> 
#include <limits>
#include <sstream>
#include <cmath>

//#ifdef _WIN32
//#include <cstdlib> // For system("cls") on Windows
//#else
//#include <cstdlib> // For system("clear") on Unix-like systems
//#endif


using namespace std;

struct InventoryItem {
public:
    string name;
    int quantity;
    double price;

    InventoryItem(const string& n, int q, double p) : name(n), quantity(q), price(p) {}
};

struct SalesRecord {
public:
    int cashierNumber;
    int day;
    int customerNumber; 
    string itemName;
    int quantity;
    double price;
    double totalCost;
    double amountPaid;
    double change;

    SalesRecord(int cashier, int d, int customer, const string& item, int q, double p, double total, double paid, double c)
        : cashierNumber(cashier), day(d), customerNumber(customer), itemName(item), quantity(q), price(p), totalCost(total), amountPaid(paid), change(c) {}

    int getDay() const {
        return day;
    }

    int getCustomerNumber() const {
        return customerNumber;
    }

};

class PointOfSale {
private:
    vector<InventoryItem> inventory;
    vector<SalesRecord> salesRecords; 
    int day;
    int cashierNumber;
    int customerNumber; 
bool isValidItemName(const string& name) {
    if (name.empty() || name.length() < 2) {
        cout << "Invalid item name. Please enter a valid name with more than one character." << endl;
        return false;
    }

    for (char c : name) {
        if (!isalpha(c) && !isspace(c)) {
            cout << "Invalid item name. Please enter a name without numbers or special characters." << endl;
            return false;
        }
    }
    return true;
}
bool isValidPrice(const string &input) {
    stringstream ss(input);
    double price;
    if (!(ss >> price) || price <= 0 || ss.peek() != EOF || price != static_cast<int>(price) || input.find('.') != string::npos) {
        return false;
    }
    return true;
}
bool isValidPositiveInteger(const string& str) {
    for (char ch : str) {
        if (!isdigit(ch)) {
            return false;
        }
    }
    return !str.empty();
}
bool isValidChoice(const string& str) {
    return str.size() == 1 && str[0] >= '0' && str[0] <= '3';
}
bool containsSpecialCharactersOrNumbers(const string& str) {
    for (char ch : str) {
        if (!isalpha(ch) && !isspace(ch)) {
            return true;  
        }
    }
    return false;
}
bool isPositiveInteger(const string& str) {
    for (char ch : str) {
        if (!isdigit(ch)) {
            return false;  
        }
    }
    return true;
}
bool isPositiveNumber(const std::string& str) {
    if (str.empty() || str.find_first_not_of("0123456789") != std::string::npos) {
        return false;
    }

    return str.find('.') == std::string::npos && std::stoll(str) >= 0 && str.front() != '0';
}
bool containsInvalidFormat(const string& input) {
    if (input.length() > 1 && input[0] == '0' && input[1] == '-') {
        return true;
    }
    return false;
}
bool isInteger(const string &s) {
    if (s.empty() || ((!isdigit(s[0])) && (s[0] != '-') && (s[0] != '+'))) {
        return false;
    }

    char *p;
    strtol(s.c_str(), &p, 10);

    return (*p == 0);
}
bool isValidInput(const string& str) {
    if (str.empty()) {
        return false;
    }

    for (char c : str) {
        if (!isdigit(c)) {
            return false;
        }
    }

    return true;
}
bool isValidYN(char input) {
    return (input == 'Y' || input == 'y' || input == 'N' || input == 'n');
}

bool authenticate() {
    const string correctUsername = "d";
    const string correctPassword = "1";

    string enteredUsername, enteredPassword;

    cout << "Enter username: ";
    cin >> enteredUsername;

    cout << "Enter password: ";
    cin >> enteredPassword;

    while (enteredUsername != correctUsername || enteredPassword != correctPassword) {
        char tryAgain;
        cout << "\nAuthentication failed.";

        if (enteredUsername != correctUsername && enteredPassword != correctPassword) {
            cout << " Both username and password are invalid.\n" << endl;
        } else if (enteredUsername != correctUsername) {
            cout << " Invalid username.\n" << endl;
        } else {
            cout << " Invalid password.\n" << endl;
        }

        cout << "Do you want to try again? ('Y'or y'/'N' or 'n'): ";
        cin >> tryAgain;

        while (!isValidYN(tryAgain) || cin.fail() || cin.peek() != '\n') {
            cout << "\nInvalid input. Please enter 'Y' or 'y' / 'N' or 'n' ." << endl;

            cin.clear();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Do you want to try again? ('Y' or 'y' / 'N' or 'n'): ";
            cin >> tryAgain;
        }

        if (tryAgain == 'N' || tryAgain == 'n') {
            return false;  
        }

        cout << "Enter username: ";
        cin >> enteredUsername;

        cout << "Enter password: ";
        cin >> enteredPassword;
    }
    cout << "\n * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *" << endl;
    cout << "*                                                                                             *" << endl;
    cout << "*   Welcome back, Administrator! Your access has been granted. How may I assist you today?    *" << endl;
    cout << "*                                                                                             *" << endl;
    cout << "* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * " << endl;

    displayReportsMenu();

    return true;
}
    bool isAdmin() {
    string isAdmin;

    cout << "\nAre you the administrator? ('Y' or 'y' / 'N' or 'n'): ";
    cin >> isAdmin;

    transform(isAdmin.begin(), isAdmin.end(), isAdmin.begin(), ::toupper);

    while (isAdmin != "Y" && isAdmin != "N") {
        cout << "Invalid input. Please enter ('Y' or 'y' / 'N' or 'n'): ";
        cin >> isAdmin;
        transform(isAdmin.begin(), isAdmin.end(), isAdmin.begin(), ::toupper);
    }

    return (isAdmin == "Y");
}



bool performAuthentication() {
    const string correctUsername = "denz123";
    const string correctPassword = "1234";

    string enteredUsername, enteredPassword;

    cout << "Enter username: ";
    cin >> enteredUsername;

    cout << "Enter password: ";
    cin >> enteredPassword;

    while (enteredUsername != correctUsername || enteredPassword != correctPassword) {
        char tryAgain;
        cout << "\nAuthentication failed.";

        if (enteredUsername != correctUsername && enteredPassword != correctPassword) {
            cout << " Both username and password are invalid.\n" << endl;
        } else if (enteredUsername != correctUsername) {
            cout << " Invalid username.\n" << endl;
        } else {
            cout << " Invalid password.\n" << endl;
        }

        cout << "Do you want to try again? ('Y' or 'y' / 'N' or 'n'): ";
        cin >> tryAgain;

        while (!isValidYN(tryAgain) || cin.fail() || cin.peek() != '\n') {
            cout << "\nInvalid input. Please enter ('Y' or 'y' / 'N' or 'n')" << endl;

            cin.clear();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Do you want to try again? ('Y' or 'y' / 'N' or 'n'): ";
            cin >> tryAgain;
        }

        if (tryAgain == 'N' || tryAgain == 'n') {
            return false;  
        }

        cout << "Enter username: ";
        cin >> enteredUsername;

        cout << "Enter password: ";
        cin >> enteredPassword;
    }
    cout << "\n * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *" << endl;
    cout << "*                                                                                             *" << endl;
    cout << "*   Welcome back, Administrator! Your access has been granted. How may I assist you today?    *" << endl;
    cout << "*                                                                                             *" << endl;
    cout << " * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * " << endl;

    return true;
}

bool checkIfAdmin() {
    const string correctAnswer = "Y";

    string isAdmin;

    cout << "\nAre you the administrator? ('Y' or 'y' / 'N' or 'n'): ";
    cin >> isAdmin;

    transform(isAdmin.begin(), isAdmin.end(), isAdmin.begin(), ::toupper);

    while (isAdmin != correctAnswer && isAdmin != "N") {
        cout << "Invalid input. Please enter ('Y' or 'y' / 'N' or 'n'): ";
        cin >> isAdmin;
        transform(isAdmin.begin(), isAdmin.end(), isAdmin.begin(), ::toupper);
    }

    return (isAdmin == correctAnswer);
}
bool isInventoryEmpty() {
    return inventory.empty();
}
bool areRecordsAvailable() {
    return !salesRecords.empty();
}
public:
    PointOfSale() : day(1), cashierNumber(1), customerNumber(1) {
        loadInventory(); 
        loadSalesRecords();
    }

    ~PointOfSale() {
        saveInventory();
    }
    void loadInventory() {
        ifstream file("inventory.txt");

        if (file.is_open()) {
            inventory.clear();

            string name;
            int quantity;
            double price;

            while (file >> name >> quantity >> price) {
                InventoryItem item(name, quantity, price);
                inventory.push_back(item);
            }

            file.close();
        }
    }

    void saveInventory() {
    ofstream file("inventory.txt");

    if (file.is_open()) {
        for (const auto& item : inventory) {
            file << item.name << " " << item.quantity << " " << item.price << "\n";
        }

        file.close();
    }
}

void deleteAllSalesRecords() {
    cout << "Are you sure you want to delete all sales records? This action is irreversible. ('Y' or 'y' / 'N' or 'n'): ";
    char confirmation;
    cin >> confirmation;

    if (isValidYN(confirmation) && (confirmation == 'Y' || confirmation == 'y')) {
        salesRecords.clear();
        cout << "All sales records have been deleted." << endl;
        saveSalesRecords();
    } else {
        cout << "Operation canceled. No records were deleted." << endl;
    }
}

    void deleteSpecificSalesRecord() {
        cout << "Enter the day of the sales record to delete: ";
        int dayToDelete;
        cin >> dayToDelete;

        auto it = remove_if(salesRecords.begin(), salesRecords.end(),
                            [dayToDelete](const SalesRecord& record) { return record.getDay() == dayToDelete; });

        if (it != salesRecords.end()) {
            salesRecords.erase(it, salesRecords.end());
            cout << "Sales records for day " << dayToDelete << " have been deleted." << endl;
        } else {
            cout << "No sales records found for day " << dayToDelete << "." << endl;
        }
    }
    
//void clearScreen() {
//#ifdef _WIN32
  //  system("cls");
//#else
  //  system("clear");
//#endif
 //clearScreen();//
//}


void displayMenu() {
    cout << "\n--------------------------------" << endl;
    cout << "    * * * Tech Tonic * * *       "<< endl;
    cout << "--------------------------------" << endl;
    cout << "[ 1 ] Browse Inventory (Discover our top tech picks)" << endl;
    cout << "[ 2 ] Make a Purchase (Let's build your tech dream!)" <<endl;
    cout << "[ 3 ] View Reports (Analyze sales and make informed decisions)" <<endl;
    cout << "[ 0 ] Save Changes and Exit (Secure your progress and come back soon!)" << endl;

}

int getChoice() {
    int choice;
    while (true) {  
        cout << "What's your next move? (Enter 0 - 3): ";
        if (cin >> choice) {
            if (choice >= 0 && choice <= 3) {
                char c;
                if (cin.get(c) && (isspace(c) || c == '\n')) {
                    if (choice == 0) {
                        cout << "\n------------------------------------------------------------------------------" << endl;
                        cout << "    We are glad that we could assist you. Thanks for using the system!\n" << endl;
                        cout <<"For more information or support, visit our Facebook page or contact our team."<<endl;
                        cout << "-------------------------------------------------------------------------------\n" << endl;

                        return choice;  
                    }
                    if (choice != 0) {
                    }
                    return choice;
                } else {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "\nFriendly reminder: The choice field only accepts whole numbers without any extra spaces, letters, or symbols. Could you please re-enter your selection?\n" << endl;
                }
            } else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nInvalid choice. No worries, it happens! Just take another look at the options and enter the corresponding number.\n" << endl;
            }
        } else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nFriendly reminder: To make a choice, please enter the corresponding whole number from the options provided.\n" << endl;
        }
    }
}
void handleChoice(int choice) {
    switch (choice) {
       case 1:
            if (checkIfAdmin()) {
                if (performAuthentication()) {
                    displayInventory();
                    displayItemMenu();
                } else {
                    cout << "\nAuthentication failed. Access terminated." << endl;
                }
            } else {
                cout << "\nAccess denied. Only Adminstartor can access the Inventory." << endl;
            }
            break;
        case 2:
            buyItems();
            break;
        case 3:
            if (isAdmin()) {
                if (authenticate()) {
                    int result;
                    while (result == 0) {
                        result = displayReportsMenu();
                    }
                } else {
                    cout << "\nAuthentication failed. Access terminated." << endl;
                }
            } else {
                cout << "\nAccess denied. Only Administrator can access Reports." << endl;
            }
            break;
        case 0:
            cout << "\n------------------------------------------------------------------------------" << endl;
            cout << "    We are glad that we could assist you. Thanks for using the system!\n" << endl;
            cout << "For more information or support, visit our Facebook page or contact our team." << endl;
            cout << "-------------------------------------------------------------------------------\n" << endl;
            break;
        default:
            cout << "Invalid choice." << endl;
            break;
    }
}
int displayReportsMenu() {
    int reportChoice;

    while (true) {
        cout << "\n-----------------------------" << endl;
        cout << "          Reports" << endl;
        cout << "-----------------------------" << endl;
        cout << "[ 1 ] View Sales Records" << endl;
        cout << "[ 2 ] Search by Day" << endl;
        cout << "[ 3 ] Search by Customer No." << endl;
        cout << "[ 4 ] Search by Day Range" << endl;
        cout << "[ 5 ] Delete a Record" << endl;
        cout << "[ 6 ] Return to the Main Menu" << endl;
        cout << "Enter your choice (1-6): ";
  
        string input;
        cin >> input;

        while (!isInteger(input) || stoi(input) < 1 || stoi(input) > 6) {
            cout << "\nTip: To make a choice, simply enter the corresponding number from the options provided.\n" << endl;

            cout << "Enter your choice (1-6): ";
            cin.clear();  
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  
            cin >> input;
        }

        reportChoice = stoi(input);

        switch (reportChoice) {
            case 1:
                if (areRecordsAvailable()) {
                    viewSalesRecords();
                } else {
                    cout << "\nYour purchase history is currently blank. Begin creating your record by exploring our exciting products and making your first purchase today!" << endl;
                }
                break;
            case 2:
                if (areRecordsAvailable()) {
                    searchByDay();
                } else {
                    cout << "\nUnfortunately, there are no records available for this search. We apologize for any inconvenience." << endl;
                }
                break;
            case 3:
                if (areRecordsAvailable()) {
                    searchByCustomer();
                } else {
                    cout << "\nUnfortunately, there are no records available for this search. We apologize for any inconvenience." << endl;
                }
                break;
            case 4:
                if (areRecordsAvailable()) {
                    searchByDayRange();
                } else {
                    cout << "\nUnfortunately, there are no records available for this search. We apologize for any inconvenience." << endl;
                }
                break;
            case 5:
                if (areRecordsAvailable()) {
                    deleteRecordSubMenu();
                } else {
                    cout << "\nThe system has detected no records that meet the deletion requirements at this time." << endl;
                }
                break;
            case 6:
                return 0; 
        }
    }
}

void searchByDayRange() {
    int startDay, endDay;

    cout << "Enter the start day of the range: ";
    while (!(cin >> startDay) || startDay < 1 || cin.peek() != '\n') {
        cout << "Invalid input. Please enter a positive integer for the start day: ";

        cin.clear();

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Enter the end day of the range: ";
    while (!(cin >> endDay) || endDay < startDay || cin.peek() != '\n') {
        cout << "Invalid input. Please enter a positive integer greater than or equal to the start day: ";

        cin.clear();

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "\n----------------------------------------------------------------------------------------------------------" << endl;
    cout << "                          Sales Records for Day Range " << startDay << " to " << endDay << "     " << endl;
    cout << "-------------------------------------------------------------------------------------------------------------" << endl;
    cout << "Cashier No.\tDay\tCustomer No.\tItem\tQuantity\tPrice\tTotal Cost\tAmount Paid\tChange" << endl;
    cout << "---------------------------------------------------------------------------------------------------------------" << endl;

    bool foundRecords = false;

    for (const auto& record : salesRecords) {
        if (record.getDay() >= startDay && record.getDay() <= endDay) {
            displaySalesRecord(record);
            foundRecords = true;
        }
    }

    if (!foundRecords) {
        cout << "No records found for the specified day range." << endl;
    }
}
void deleteRecordSubMenu() {
    cout << "\n-----------------------------" << endl;
    cout << "   Remove a Record" << endl;
    cout << "-----------------------------" << endl;
    cout << "[ 1 ] Remove by Day" << endl;
    cout << "[ 2 ] Remove by Customer" << endl;
    cout << "[ 3 ] Remove All Records" << endl; 
    cout << "[ 0 ] Cancel" << endl;
    cout << "Enter your choice: ";

    int deleteChoice;
    
    while (!(cin >> deleteChoice) || cin.peek() != '\n' || deleteChoice < 0) {
        cout << "Invalid input. Please enter a non-negative integer for your choice." << endl;

        cin.clear();

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter your choice: ";
    }

    switch (deleteChoice) {
        case 1:
            deleteRecordByDay();
            break;
        case 2:
            deleteRecordByCustomer();
            break;
        case 3:
            deleteAllRecords(); 
            break;
        case 0:
            cout << "Delete canceled." << endl;
            break;
        default:
            cout << "Invalid choice." << endl;
    }
}

void deleteAllRecords() {
    salesRecords.clear();
    cout << "\nAll records have been removed." << endl;
}
void deleteRecordByDay() {
    cout << "\n-----------------------------------------------------------------------------------------------------------" << endl;
    cout << "                                          All Sales Records     " << endl;
    cout << "------------------------------------------------------------------------------------------------------------" << endl;
    cout << "Cashier No.\tDay\tCustomer No.\tItem\tQuantity\tPrice\tTotal Cost\tAmount Paid\tChange" << endl;

    for (const auto& record : salesRecords) {
        displaySalesRecord(record);
    }

    int deleteDay;

    while (true) {
        cout << "\nEnter the day to delete records (or enter 0 to go back): ";

        while (!(cin >> deleteDay) || cin.peek() != '\n' || deleteDay < 0) {
            cout << "\nTip: Think of the numbers you'd see on a calendar when selecting the day. It's like counting the squares!"<< endl;

            cin.clear();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter the day to delete records (or enter 0 to go back): ";
        }

        if (deleteDay == 0) {
            cout << "\nOperation canceled." << endl;
            return;
        }

        cout << "\n-----------------------------------------------------------------------------------------------------------------" << endl;
        cout << "                                                Sales Records for Day " << deleteDay << "  " << endl;
        cout << "------------------------------------------------------------------------------------------------------------------" << endl;
        cout << "Cashier No.\tDay\tCustomer No.\tItem\tQuantity\tPrice\tTotal Cost\tAmount Paid\tChange" << endl;

        bool foundRecords = false;

        for (const auto& record : salesRecords) {
            if (record.getDay() == deleteDay) {
                displaySalesRecord(record);
                foundRecords = true;
            }
        }
if (!foundRecords) {
            cout << "\nNo records found for day " << deleteDay << "." << endl;
            continue;
        }

        while (true) {
            cout << "\nDo you want to delete records for day " << deleteDay << "? ('Y' or 'y' / 'N' or 'n'): ";
            string confirmDeleteInput;
            cin >> confirmDeleteInput;

            if (confirmDeleteInput.length() == 1 && (confirmDeleteInput[0] == 'y' || confirmDeleteInput[0] == 'Y' || confirmDeleteInput[0] == 'n' || confirmDeleteInput[0] == 'N')) {
                char confirmDelete = confirmDeleteInput[0];

                if (confirmDelete == 'y' || confirmDelete == 'Y') {
                    auto it = remove_if(salesRecords.begin(), salesRecords.end(), [deleteDay](const SalesRecord& record) {
                        return record.getDay() == deleteDay;
                    });

                    salesRecords.erase(it, salesRecords.end());

                    cout << "\nRecords for day " << deleteDay << " deleted successfully." << endl;

                    saveSalesRecords();
                    viewSalesRecords();
                    return;
                } else {
                    cout << "\nDelete canceled." << endl;
                    return;
                }
            } else {
                cout << "\nInvalid input. Please enter 'y' or 'n'." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }
}
void deleteRecordByCustomer() {
   cout << "\n-----------------------------------------------------------------------------------------------------------" << endl;
    cout << "                                          All Sales Records     " << endl;
    cout << "------------------------------------------------------------------------------------------------------------" << endl;
    cout << "Cashier No.\tDay\tCustomer No.\tItem\tQuantity\tPrice\tTotal Cost\tAmount Paid\tChange" << endl;

    for (const auto& record : salesRecords) {
        displaySalesRecord(record);
    }

    int deleteCustomer;

    while (true) {
        cout << "\nEnter the customer number to delete records (or enter 0 to go back): ";

        while (!(cin >> deleteCustomer) || cin.peek() != '\n' || deleteCustomer < 0) {
            cout << "\nTip: A non-negative integer is a whole number without decimals or negative signs. Think of counting items without going below zero!" << endl;

            cin.clear();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter the customer number to remove records (or enter 0 to go back): ";
        }

        if (deleteCustomer == 0) {
            cout << "\nOperation canceled." << endl;
            return;
        }
        cout << "\n--------------------------------------------------------------------------------------------------------------" << endl;
        cout << "                                        Sales Records for Customer No. " << deleteCustomer << "  " << endl;
        cout << "----------------------------------------------------------------------------------------------------------------" << endl;
        cout << "Cashier No.\tDay\tCustomer No.\tItem\tQuantity\tPrice\tTotal Cost\tAmount Paid\tChange" << endl;

        bool foundRecords = false;
        for (const auto& record : salesRecords) {
            if (record.getCustomerNumber() == deleteCustomer) {
                displaySalesRecord(record);
                foundRecords = true;
            }
        }

       if (!foundRecords) {
            cout << "\nNo records found for customer " << deleteCustomer << "." << endl;
            continue;
        }

        while (true) {
            cout << "\nDo you want to remove records for customer " << deleteCustomer << "? ('Y' or 'y' / 'N' or 'n'): ";
            string confirmDeleteInput;
            cin >> confirmDeleteInput;

            if (confirmDeleteInput.length() == 1 && (confirmDeleteInput[0] == 'y' || confirmDeleteInput[0] == 'Y' || confirmDeleteInput[0] == 'n' || confirmDeleteInput[0] == 'N')) {
                char confirmDelete = confirmDeleteInput[0];

                if (confirmDelete == 'y' || confirmDelete == 'Y') {
                    auto it = remove_if(salesRecords.begin(), salesRecords.end(), [deleteCustomer](const SalesRecord& record) {
                        return record.getCustomerNumber() == deleteCustomer;
                    });

                    salesRecords.erase(it, salesRecords.end());
                    cout << "\nRecords for customer " << deleteCustomer << " removed successfully." << endl;
                    viewSalesRecords();
                    saveSalesRecords();
                    return;
                } else {
                    cout << "removed canceled." << endl;
                    return;
                }
            } else {
                cout << "\nInvalid input. Please enter ('Y' or 'y' / 'N' or 'n')." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }
}
void clearInventory() {
    inventory.clear();
}


void displayItemMenu() {
    while (true) {
        cout << "\n--------------------------------------------------" << endl;
        cout << "I'm here to help you manage your items efficiently." << endl;
        cout << "---------------------------------------------------" << endl;
        cout << "[ 1 ] Add New Item" << endl;
        cout << "[ 2 ] Edit Item" << endl;
        cout << "[ 3 ] Remove Item" << endl;
        cout << "[ 0 ] Return to Main Menu" << endl;
        cout << "Your selection: ";

        int itemChoice;
        cin >> itemChoice;

        if (cin.fail() || cin.peek() != '\n' || itemChoice < 0 || itemChoice > 3 || to_string(itemChoice).length() > 1) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid choice. No worries, it happens! Just take another look at the options and enter the corresponding number." << endl;
            continue;
        }

        switch (itemChoice) {
            case 1:
                addItem();
                break;
            case 2:
                if (isInventoryEmpty()) {
                    cout << "\nNo items to edit. Please add items first." << endl;
                } else {
                    editItem();
                }
                break;
            case 3:
                if (isInventoryEmpty()) {
                    cout << "\nNo items to remove. Please add items first." << endl;
                } else {
                    removeOptions();
                }
                break;
            case 0:
                return;
        }
    }
}

void addItem() {
    string name;
    int quantity;
    double price;
   
    cout << "\n-----------------------------------" << endl;
    cout << "Adding a new item to the inventory..." << endl;
    cout << "-----------------------------------" << endl;

    do {
        cout << "\nEnter item name: ";
        cin.ignore();
        getline(cin, name);

        if (containsSpecialCharactersOrNumbers(name) || name.empty() || name.length() < 1) {
            cout << "\nInvalid item name. Friendly reminder: Item names need to be at least one character long and can only contain letters. This helps us keep things organized and easy to find!" << endl;
            continue;
        }
        break;
    } while (true);


    do {
        cout << "Enter quantity: ";
        cin >> quantity;

        if (cin.fail() || quantity <= 0 || cin.peek() != '\n') {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nI'm here to help! For quantities, please enter a positive integer (a whole number greater than zero). Let's give it another shot.\n" << endl;
        } else {
            break;
        }
    } while (true);

do {
    cout << "Enter price: ";
    cin >> price;

    if (cin.fail() || price <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid input. Please enter a positive number with or without decimals.\n" << endl;
    } else {
        break;
    }
} while (true);


cout<<"\nPlease confirm the following details:"<<endl;
cout << setw(15) << left << "Item Name" << setw(15) << left << "Quantity" << setw(15) << left << "Price" << endl;
cout << setw(15) << left << name << setw(15) << left << quantity << fixed << setprecision(2) << setw(15) << left << price << endl;

char addToInventory;
do {
    cout <<"\nWould you like to proceed with the addition?"; 
    cout<<"\nPlease confirm with ('Y' / 'y') for yes or ('N' or 'n') for no. : ";
    cin >> addToInventory;

    if ((addToInventory != 'y' && addToInventory != 'Y' && addToInventory != 'n' && addToInventory != 'N') ||
        cin.peek() != '\n') {
        cout << "\nLet's get this choice right together! Please enter ('Y' / 'y') for yes or ('N' / 'n') for no, and we'll be on our way." << endl;
        cin.clear(); 
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
    } else {
        break; 
    }
} while (true);

if (tolower(addToInventory) == 'y') {
    InventoryItem newItem(name, quantity, price);
    inventory.push_back(newItem);

    cout << "\nItem added successfully." << endl;
    displayInventory();  
    cout << endl;  
} else {
    cout << "\nItem not added to the inventory." << endl;
}
}

void editPriceAndQuantity(int index) {
    std::string editChoice;
    double newPrice;
    int newQuantity;

    std::cout << "Current Price: " << inventory[index].price << std::endl;
    std::cout << "Current Quantity: " << inventory[index].quantity << std::endl;

    while (true) {
        std::cout << "Edit Price and Quantity? (1 for yes, 0 for no): ";
        std::cin >> editChoice;

        if (editChoice == "1" || editChoice == "0") {
            if (editChoice == "1") {
                while (true) {
                    std::cout << "Enter new price: ";
                    std::cin >> newPrice;

                    if (std::cin.fail() || newPrice <= 0) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cout << "\nInvalid input. Please enter a positive number for the new price.\n" << std::endl;
                        continue;
                    }

                    std::cout << "Enter new quantity: ";
                    std::cin >> newQuantity;

                    if (std::cin.fail() || newQuantity <= 0) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cout << "\nInvalid input. Please enter a positive whole number for the new quantity.\n" << std::endl;
                        continue;
                    }

                    inventory[index].price = newPrice;
                    inventory[index].quantity = newQuantity;
                    std::cout << "\nPrice and Quantity updated successfully." << std::endl;
                    displayInventory();
                    break;
                }
            } else {
                std::cout << "\nEdit canceled." << std::endl;
            }
            break;
        } else {
            std::cout << "\nFriendly reminder from your digital pal: I only speak binary when it comes to choices! Please enter 1 for yes or 0 for no.\n" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}
void editItem() {
    string input;
    bool continueEditing = true;

    while (continueEditing) {
        displayInventory();
        cout << "\nPlease enter the item number you'd like to edit. (Enter 0 to return to the previous menu): ";
        cin >> input;

        if (input == "0") {
            cout << "\nEdit canceled. Returning to the main menu." << endl;
            return;
        }

        if (input.size() > 1 && input[0] == '0') {
            cout << "\nPlease enter a valid item number without leading zeros." << endl;
            continue;
        }

        if (!isValidPositiveInteger(input) || input.find('-') != string::npos || input.find('.') != string::npos) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nFriendly reminder: Item numbers need to be positive integers (whole numbers greater than zero) and should match one of the items in our inventory.";
            cout << "This helps us find the right item for you quickly! Decimals are not allowed." << endl;
        } else {
            int itemNumber = stoi(input);
            int index = itemNumber - 1;

            if (index < 0 || index >= inventory.size()) {
                cout << "\nFriendly reminder: The selected item does not exist. Please enter a valid item number." << endl;
                continue;
            }

            while (true) {
                cout << "\n------------------------------------------------------------------" << endl;
                cout << " I'm here to assist with your edits! What would you like to modify?" << endl;
                cout << "-----------------------------------------------------------------" << endl;
                cout << "[ 1 ] Item Name" << endl;
                cout << "[ 2 ] Quantity" << endl;
                cout << "[ 3 ] Price" << endl;
                cout << "[ 4 ] Price and Quantity" << endl;
                cout << "[ 0 ] Cancel Operation" << endl;
                cout << "Please select the item you'd like to edit: ";

                string editChoiceInput;
                cin >> editChoiceInput;

                if (editChoiceInput.find('.') != string::npos || !isValidPositiveInteger(editChoiceInput)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "\n\nInvalid choice. Please enter a whole number between 0 and 4." << endl;
                    continue;
                }

                int editChoice = stoi(editChoiceInput);

                if (editChoice < 0 || editChoice > 4) {
                    cout << "\n\nInvalid choice. Please enter a number between 0 and 4." << endl;
                    continue;
                }

                switch (editChoice) {
                    case 0:
                        return;
                    case 1:
                        editName(index);
                        break;
                    case 2:
                        editQuantity(index);
                        break;
                    case 3:
                        editPrice(index);
                        break;
                    case 4:
                        editPriceAndQuantity(index);
                        break;
                    default:
                        cout << "\n\nInvalid choice. Please enter a number between 0 and 4." << endl;
                        continue;
                }
            }
        }
    }
}

  void editName(int index) {
    string newName;
    cin.ignore();  

    while (true) {
        cout << "Current Name: " << inventory[index].name << endl;
        cout << "Edit Name? (1 for yes, 0 for no): ";
        int editChoice;
        cin >> editChoice;

        if (cin.fail() || (editChoice != 0 && editChoice != 1)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nFriendly reminder from your digital pal: I only speak binary when it comes to choices! Please enter 1 for yes or 0 for no.\n" << endl;
            continue;
        }

        if (editChoice == 0) {
            cout << "\nEdit canceled." << endl;
            return;
        }

        cout << "Enter new name: ";
        cin.ignore();  
        getline(cin, newName);

        if (containsSpecialCharactersOrNumbers(newName)) {
            cout << "\nInvalid item name. Friendly reminder: Item names need to be at least two characters long and can only contain letters. This helps us keep things organized and easy to find!\n" << endl;
            continue;
        }

        if (newName.empty()) {
            cout << "Friendly reminder: Every item needs a name to make it unique and special. Could you please provide one?"<< endl;
            continue;
        }

        inventory[index].name = newName;
        cout << "\nName updated successfully." << endl;
        displayInventory();  
        break;
    }
}
   void editQuantity(int index) {
    string newQuantityStr;
    int newQuantity;

    while (true) {
        cout << "Current Quantity: " << inventory[index].quantity << endl;
        cout << "Edit Quantity? (1 for yes, 0 for no): ";
        int editChoice;
        cin >> editChoice;

        if (cin.fail() || (editChoice != 0 && editChoice != 1)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nFriendly reminder from your digital pal: I only speak binary when it comes to choices! Please enter 1 for yes or 0 for no.\n" << endl;
            continue;
        }

        if (editChoice == 0) {
            cout << "\nEdit canceled." << endl;
            return;
        }

        cout << "Enter new quantity: ";
        cin >> newQuantityStr;

        if (!isPositiveInteger(newQuantityStr)) {
            cout << "\nInvalid quantity. I'm here to help! For quantities, please enter a positive integer (a whole number greater than zero). Let's give it another shot.\n" << endl;
            continue;
        }

        newQuantity = stoi(newQuantityStr);

        if (newQuantity <= 0) {
            cout << "\nInvalid quantity. I'm here to help! For quantities, please enter a positive integer (a whole number greater than zero). Let's give it another shot.\n" << endl;
            continue;
        }

        inventory[index].quantity = newQuantity;
        cout << "\nQuantity updated successfully." << endl;
         displayInventory();  
        break;
    }
}
void editPrice(int index) {
    std::string editChoice;
    double newPrice;  

    std::cout << "Current Price: " << inventory[index].price << std::endl;

    while (true) {
        std::cout << "Edit Price? (1 for yes, 0 for no): ";
        std::cin >> editChoice;

        if (editChoice == "1" || editChoice == "0") {
            if (editChoice == "1") {
                while (true) {
                    std::cout << "Enter new price: ";
                    std::cin >> newPrice;

                    if (std::cin.fail() || newPrice <= 0) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cout << "\nInvalid input. Please enter a positive number for the new price.\n" << std::endl;
                        continue;
                    }

                    inventory[index].price = newPrice;
                    std::cout << "\nPrice updated successfully." << std::endl;
                    displayInventory();  
                    break;
                }
            } else {
                std::cout << "\nEdit canceled." << std::endl;
            }
            break;
        } else {
            std::cout << "\nFriendly reminder from your digital pal: I only speak binary when it comes to choices! Please enter 1 for yes or 0 for no.\n" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}
void removeOptions() {
    if (inventory.empty()) {
        cout << "\nInventory is empty. There are no items to remove." << endl;
        return;
    }

    int removeOption;

    while (true) {
         displayInventory();
        cout << "\n---------------------------------------------------" << endl;
        cout << "I'm here to help you manage your items efficiently." << endl;
        cout <<"         What would you like to do?"<<endl;
        cout << "---------------------------------------------------" << endl;
        cout << "[ 1 ] Remove All Items" << endl;
        cout << "[ 2 ] Remove a Specific Item" << endl;
        cout << "[ 0 ] Return to Menu" << endl;
        cout << "Please select your desired action: ";

        cin >> removeOption;

        if (cin.fail() || (removeOption < 0 || removeOption > 2) || cin.peek() != '\n') {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid choice. No worries, it happens! Just take another look at the options and enter the corresponding number."<< endl;
        } else {
            break;
        }
    }

    switch (removeOption) {
        case 1:
            clearInventory();
            cout <<  "\nAll items have been cleared out successfully." << endl;
            break;
        case 2:
            removeItem();
            break;
        case 0:
            return;
        default:
            cout << "Invalid choice." << endl;
    }
}




void removeItem() {
    int itemNumber;

    while (true) {
        displayInventory();
        cout << "\nEnter an item number to removed: ";
        string input;
        cin >> input;

        if (all_of(input.begin(), input.end(), ::isdigit) && !containsInvalidFormat(input)) {
            itemNumber = stoi(input);

            if (itemNumber >= 1 && itemNumber <= inventory.size()) {
                int index = itemNumber - 1;

                while (true) {
                    cout << "\n--------------------------------" << endl;
                    cout << " What would you like to do next?" << endl;
                    cout << "---------------------------------" << endl;
                    cout << "[ 1 ] Remove the Item" << endl;
                    cout << "[ 0 ] Change My Mind" << endl;
                    cout << "Please select your desired action: ";

                    int removeChoice;
                    cin >> removeChoice;

                    if (cin.fail() || (removeChoice != 0 && removeChoice != 1) || cin.peek() != '\n') {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "\nFriendly reminder from your digital pal: I only speak binary when it comes to choices! Please enter 1 for yes or 0 for no.\n" << endl;
                    } else {
                        switch (removeChoice) {
                            case 1:
                                removePermanently(index);
                                displayInventory();
                                return; 
                            case 0:
                                cout << "\nRemove canceled." << endl;
                                return;
                            default:
                                cout << "Invalid choice." << endl;
                        }
                    }
                }
            } else {
                cout <<  "\nI'm here to help, but I'm not able to locate that item number in my inventory database. Could you please provide a different one?" << endl;
            }
        } else {
            cout << "\nFriendly reminder: Item numbers here only use whole numbers, like counting apples! Please try again without any decimals or special characters." << endl;
            cin.clear();
            while (cin.get() != '\n');  
        }
    }
}
void removePermanently(int index) {
    int remove;
    cout << "Are you sure you want to delete the item permanently? (1 for yes, 0 for no): ";

    while (true) {
        cin >> remove;
        if (cin.fail() || (remove != 0 && remove != 1) || cin.peek() != '\n') {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nBleep bloop, I'm only programmed to understand binary choices! Please enter 1 for 'yes' or 0 for 'no' to help me compute your answer.";
        } else {
            break;
        }
    }

    if (remove == 1) {
        inventory.erase(inventory.begin() + index);
        cout << "\nItem successfully deleted! It's now permanently removed from your inventory. You can rest assured it won't reappear." << endl;
    } else {
        cout << "Item removal canceled." << endl;
    }
}




void buyItems() {
    double totalCost = 0;
    vector<pair<string, int>> itemsPurchased;

do {
    
    bool itemsAvailable = displayCurrentInventory(true);

    if (!itemsAvailable) {
            cout << "\n  * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *" << endl;
            cout << "*                                                                      *" << endl;
            cout << "*              There are currently no items available.                 *"<< endl;
            cout << "*                   Please come back again later                       *"<< endl;
            cout << "*                                                                      *" << endl;
            cout << " * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *  " << endl;
        return;
    }
    

    

    int itemNumber;
    do {
        cout << "\nTo proceed with your purchase, kindly indicate the number of items you wish to buy. You can also enter 0 to go back to the main menu. : ";
        cin >> itemNumber;

        if (cin.fail() || itemNumber < 0 || itemNumber > inventory.size() || itemNumber != static_cast<int>(itemNumber) || cin.peek() != '\n') {
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            if (itemNumber < 0) {
                cout <<"\nOops, that item number doesn't look quite right. Can you try a whole number, like counting sheep?"<< endl;
            } else if (itemNumber > inventory.size()) {
                cout << "\nI'm unable to locate an item with that number. Please ensure you've entered the correct item number and try again." << endl;
            } else {
                cout <<"\nPlease ensure the item number is a positive whole number and does not contain any special symbols."<< endl;
            }
        } else {
            break; 
        }
    } while (true);

   if (itemNumber == 0) {
    cout << "\nCart abandoned! (But don't worry, we'll keep it ready for you.) Taking you back to the main menu." << endl;
    return;
}

int index = itemNumber - 1;

int quantity;
do {
    cout << "Please enter the desired quantity to purchase: ";
    cin >> quantity;

    if (cin.fail() || quantity <= 0 || cin.peek() != '\n') {
        cin.clear(); 
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
        if (quantity <= 0) {
            cout << "\nOopsie! That quantity looks a bit off. Let's try a whole number, like counting apples!\n" << endl;
        } else {
            cout << "\nPlease ensure the quantity is a positive number and does not contain decimals or symbols." << endl;
        }
    } else {
        if (quantity > inventory[index].quantity) {
            cout << "\nOops! The requested quantity exceeds the available stock. There are only " << inventory[index].quantity << " items available. Please choose a smaller quantity.\n" << endl;
            continue;
        }
        break;
    }    

} while (true);


    double itemCost = quantity * inventory[index].price;
    totalCost += itemCost;
    itemsPurchased.push_back({inventory[index].name, quantity});

    inventory[index].quantity -= quantity;


    
cout << "\nYour cart is looking awesome!";
cout << "\nHere's what's inside ready for checkout:" << endl;
if (!itemsPurchased.empty()) {
    for (const auto& item : itemsPurchased) {
        cout << "\n -  " << item.second << "x " << item.first << endl;
    }
} else {
    cout << "Your shopping cart is currently empty." << endl;
}

cout << "\nExcellent choice! That item is now in your cart. Time to check out! Your total cost is: Php " << fixed << setprecision(2) << totalCost << endl;



if (!itemsPurchased.empty()) {
    char removeItem;
    cout << "\nWould you like to make any changes to your cart before moving forward?"; 
    cout << "\nSimply select 'Y' / 'y' to remove an item or 'N' / 'n' to keep it as is. : ";
    cin >> removeItem;

    while (cin.fail() || (tolower(removeItem) != 'y' && tolower(removeItem) != 'n') || cin.peek() != '\n') {
        cin.clear(); 
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
        cout << "\nInvalid input received. Please enter 'y' to proceed or 'n' to cancel.\n";
        
        cout << "\nWould you like to make any changes to your cart before moving forward?";
        cout << "\nSimply select 'Y' / 'y' to remove an item or 'N' / 'n' to keep it as is. : ";
        cin >> removeItem;
    }

    if (tolower(removeItem) == 'y') {
        // This Displays the items in the shopping cart before removal
        cout <<"\nHere's a list of items currently in your cart for your review.\n" << endl;
        for (int i = 0; i < itemsPurchased.size(); ++i) {
            cout << i + 1 << ". " << itemsPurchased[i].second << "x " << itemsPurchased[i].first << endl;
        }

        int removeItemNumber;
        cout << "\nFor easy removal, please enter the number of the item you want to remove."; 
        cout << "\nWe're committed to making your shopping experience as efficient as possible : ";

        while (true) {
            if (cin >> removeItemNumber && removeItemNumber > 0 && removeItemNumber <= itemsPurchased.size() && cin.peek() == '\n') {
                break;
            } else {
                cin.clear(); 
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
                cout << "\nInvalid input. Please enter a valid item number. : ";
            }
        }

        int quantityToRemove;
        cout << "\nHow many Quantity of '" << itemsPurchased[removeItemNumber - 1].first << "' would you like to remove? : ";
        while (true) {
            if (cin >> quantityToRemove && quantityToRemove > 0 && quantityToRemove <= itemsPurchased[removeItemNumber - 1].second && cin.peek() == '\n') {
                break;
            } else {
                cin.clear(); 
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
                cout << "\nInvalid quantity. Please enter a valid whole number to remove. : ";
            }
        }

        pair<string, int> removedItem = itemsPurchased[removeItemNumber - 1];
        itemsPurchased[removeItemNumber - 1].second -= quantityToRemove;

        for (auto &inventoryItem : inventory) {
            if (inventoryItem.name == removedItem.first) {
                inventoryItem.quantity += quantityToRemove;
                break;
            }
        }

        totalCost -= quantityToRemove * inventory[removeItemNumber - 1].price;

        cout << "\nItems removed. Your cart has been updated. Here's your current total: Php " << fixed << setprecision(2)
             << totalCost << endl;

        if (itemsPurchased[removeItemNumber - 1].second == 0) {
            itemsPurchased.erase(itemsPurchased.begin() + removeItemNumber - 1);
        }

if (!itemsPurchased.empty()) {
    char deleteCart;
    cout << "\nDo you want to remove more items in your cart? ('Y' / 'y' or 'N' / 'n'). : ";
    cin >> deleteCart;

    while (cin.fail() || (tolower(deleteCart) != 'y' && tolower(deleteCart) != 'n') || cin.peek() != '\n') {
        cin.clear(); 
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
        cout << "\nInvalid input received. Please enter 'Y' / 'y' to delete items or 'N' / 'n' to keep them. :\n";
        
        cout << "\nDo you want to remove more items in your cart? ('Y' / 'y' or 'N' / 'n'). : ";
        cin >> deleteCart;
    }

    if (tolower(deleteCart) == 'y') {
        // This Displays the items in the shopping cart before removal
        cout <<"\nHere's a list of items currently in your cart for your review.\n" << endl;
        for (int i = 0; i < itemsPurchased.size(); ++i) {
            cout << i + 1 << ". " << itemsPurchased[i].second << "x " << itemsPurchased[i].first << endl;
        }

        int removeItemNumber;
        cout << "\nFor easy removal, please enter the number of the item you want to remove."; 
        cout << "\nWe're committed to making your shopping experience as efficient as possible : ";

        while (true) {
            if (cin >> removeItemNumber && removeItemNumber > 0 && removeItemNumber <= itemsPurchased.size() && cin.peek() == '\n') {
                break;
            } else {
                cin.clear(); 
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
                cout << "\nInvalid input. Please enter a valid item number.";
            }
        }

        int quantityToRemove;
        cout << "\nHow many Quantity of '" << itemsPurchased[removeItemNumber - 1].first << "' would you like to remove? : ";
        while (true) {
            if (cin >> quantityToRemove && quantityToRemove > 0 && quantityToRemove <= itemsPurchased[removeItemNumber - 1].second && cin.peek() == '\n') {
                break;
            } else {
                cin.clear(); 
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
                cout << "\nInvalid quantity. Please enter a valid whole number to remove.";
            }
        }

        pair<string, int> removedItem = itemsPurchased[removeItemNumber - 1];
        itemsPurchased[removeItemNumber - 1].second -= quantityToRemove;

        for (auto &inventoryItem : inventory) {
            if (inventoryItem.name == removedItem.first) {
                inventoryItem.quantity += quantityToRemove;
                break;
            }
        }

        totalCost -= quantityToRemove * inventory[removeItemNumber - 1].price;

        cout << "\nItems removed. Your cart has been updated. Here's your current total: Php " << fixed << setprecision(2)
             << totalCost << endl;
            buyItems(); 
        if (itemsPurchased[removeItemNumber - 1].second == 0) {
            itemsPurchased.erase(itemsPurchased.begin() + removeItemNumber - 1);
        }
    } else if (tolower(deleteCart) == 'n') {
        cout << "\nYour cart is looking awesome!\n";
        cout << "Here's what's inside ready for checkout:\n";
        cout << "\n";
        for (int i = 0; i < itemsPurchased.size(); ++i) {
            cout << i + 1 << ". " << itemsPurchased[i].second << "x " << itemsPurchased[i].first << endl;
        }
        cout << "\n";

        char addAnother;
        do {
            cout << "\nWould you like to add another item to your cart? (y/n) : ";
            string addAnotherInput;
            cin >> addAnotherInput;

            if (addAnotherInput.size() == 1 && (tolower(addAnotherInput[0]) == 'y' || tolower(addAnotherInput[0]) == 'n')) {
                addAnother = tolower(addAnotherInput[0]);
                break; 
            } else {
                cout << "\nJust a quick reminder: To make a choice, pick either the green Y button for yes or the red N button for no. It's like a traffic light for your decision-making!" << endl;
                cin.clear(); 
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            }
        } while (true);

        if (addAnother != 'y') {
            break;
        }
    }
} else {
    cout << "\nYour cart is empty. We will return you to the buying process so you can continue your selection.\n";
    continue;
}


    }
}



/////////////////////////////////
        char addAnother;
        do {
            cout << "\nWould you like to add another item to your cart? ('Y' / 'y'or 'N' / 'n') : ";
            string addAnotherInput;
            cin >> addAnotherInput;

            if (addAnotherInput.size() == 1 && (tolower(addAnotherInput[0]) == 'y' || tolower(addAnotherInput[0]) == 'n')) {
                addAnother = tolower(addAnotherInput[0]);
                break; 
            } else {
                cout << "\nJust a quick reminder: To make a choice, pick either the green Y button for yes or the red N button for no. It's like a traffic light for your decision-making!" << endl;
                cin.clear(); 
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            }
        } while (true);

        if (addAnother != 'y') {
            break;
        }
    }
    
     while (true);


double amountPaid;
char decision;

string input;   

do {
    cout << "\nTime to check out! Your total cost is: Php " << fixed << setprecision(2) << totalCost << endl;
    cout << "Ready to wrap things up? Let me know how much you're paying: Php ";

    cin >> input;

    istringstream iss(input);
    iss >> noskipws >> amountPaid;

    if (iss.fail() || !iss.eof() || amountPaid < 0) {
        iss.clear();
        iss.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid input. Please enter a number again." << endl;
    } else {
        break;
    }
} while (true);


while (amountPaid < totalCost) {
    int choice;

    do {
        cout << "\nKindly note that the payment amount is insufficient for the total cost of Php " << fixed << setprecision(2) << totalCost << " Please select from the following options:" << endl;
        cout << "[ 1 ] Re-enter amount\n[ 2 ] Cancel transaction\nEnter your choice: ";
        cin >> choice;

        if (cin.fail() || choice < 1 || choice > 2 || cin.peek() != '\n') {
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            cout <<"\nInvalid choice detected. Please select either 1 or 2 to continue." << endl;
        } else {
            break; 
        }
    } while (true);

    switch (choice) {
        case 1:
    do {
    cout << "Please enter the payment amount to proceed with your transaction: ";
    cin >> amountPaid;

    istringstream iss(to_string(amountPaid));
    double checkAmount;

    if (iss.fail() || amountPaid < 0 || cin.peek() != '\n' ||
        (iss >> checkAmount >> ws && iss.eof() && amountPaid != static_cast<int>(amountPaid))) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid input. Please enter a number again." << endl;
    } else {
        break;
    }
} while (true);

            break;

        case 2:
            cout << "\nWe're sorry for the inconvenience, but the transaction has been canceled. All items have been returned to inventory for your convenience." << endl;
            cout << "\nWe'll now return to the buying process so you can continue your selection.\n";
            for (const auto& item : itemsPurchased) {
                auto it = find_if(inventory.begin(), inventory.end(), [&](const InventoryItem& invItem) {
                    return invItem.name == item.first;
                });

                if (it != inventory.end()) {
                    it->quantity += item.second;
                }
            }
            buyItems();
            return;
    }
}

if (amountPaid >= totalCost) {
} else {
    cout << "Transaction canceled. Payment is less than the total cost. Returning to the main menu." << endl;
    return; 
}
    int cashierNumber;
    int enteredDay;
    int numCustomers; 

do {
        cout << "\nHi there! Ready to check out? Let's connect you with your cashier.";
        cout << "\nPlease enter their number (1-15). : ";
        cin >> cashierNumber;

        if (cin.fail() || cashierNumber < 1 || cashierNumber > 15 || cin.peek() != '\n') {
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            cout <<  "\nFriendly reminder: Please enter a valid cashier number between 1 and 15 to proceed." << endl;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            break; 
        }
    } while (true);

      do {
        cout << "Enter day (numerical value): ";
        cin >> enteredDay;

        if (cin.fail() || enteredDay < 1 || cin.peek() != '\n') {
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            cout << "\nTip: To enter the day, simply type the number of the day, such as 1 for the first day of the month.\n"<< endl;
        } else {
            break; 
        }
    } while (true);(cin.fail() || enteredDay < 1); 
    day = enteredDay;
    do {
        cout <<"Please enter the number of the  customer you are  assisting today. : ";
        cin >> numCustomers;

        if (cin.fail() || numCustomers <= 0 || cin.peek() != '\n') {
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
            cout << "\nTip: Customer Numbers are typically whole numbers greater than zero. Please ensure your input matches this format." << endl;

            if (numCustomers == 0) {
                cout << "\nFriendly reminder: To ensure smooth processing, please avoid using 0 as the Customer No."<< endl;
            }
        } else {
            break; 
        }

    } while (true);

    cout << "\n*************** Official Receipt ***************\n";
    cout << "Cashier No.: " << cashierNumber << "\t\t\t\tDay: " << day << endl;
    cout << "-------------------------------------------------\n";
    cout << "Customer No.: " << numCustomers << endl;
    cout << "-------------------------------------------------\n";
    cout << "Item\t\tQuantity\t         Price\n";
    cout << "-------------------------------------------------\n";

for (const auto& item : itemsPurchased) {
        int index = -1;
        for (int i = 0; i < inventory.size(); ++i) {
            if (inventory[i].name == item.first) {
                index = i;
                break;
            }
        }

        if (index != -1) {
            cout << left << setw(20) << item.first;
            cout << setw(20) << item.second;
            cout << fixed << setprecision(2) << setw(15) << inventory[index].price << endl;

            SalesRecord record(cashierNumber, day, customerNumber, item.first, item.second, inventory[index].price, item.second * inventory[index].price, amountPaid, amountPaid - totalCost);
            salesRecords.push_back(record);
        }
    }
cout << "-------------------------------------------------\n";
cout << "Total Cost: Php " << fixed << setprecision(2) << totalCost << endl;
cout << "Amount Paid: Php " << fixed << setprecision(2) << amountPaid << endl;
double change = amountPaid - totalCost;
cout << "Change: Php " << fixed << setprecision(2) << change << endl;
cout << "-------------------------------------------------\n";
cout << "         Woohoo! You just made our day!" << endl;
cout <<"         Thank you for shopping with us."<<endl;
cout << "-------------------------------------------------\n";
cout << "\n*************************************************\n";
    saveSalesRecords();
    customerNumber++;
}

 void searchByDay() {
    int searchDay;
    string backToSearch;
    do {
        cout << "Enter the day you're interested in viewing: ";

        while (!(cin >> searchDay) || searchDay < 0 || cin.peek() != '\n') {
            cout << "Invalid input. Please enter a non-negative integer for the day." << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Please enter the day you wish to search for: ";
        }

        cout << "\n----------------------------------------------------------------------------------------------------------------" << endl;
        cout << "                                         Sales Records for Day " << searchDay << "     " << endl;
        cout << "----------------------------------------------------------------------------------------------------------------" << endl;
        cout << "Cashier No.\tDay\tCustomer No.\tItem\tQuantity\tPrice\tTotal Cost\tAmount Paid\t   Change" << endl;
        cout << "----------------------------------------------------------------------------------------------------------------" << endl;

        bool foundRecords = false;
        for (const auto& record : salesRecords) {
            if (record.getDay() == searchDay) {
                displaySalesRecord(record);
                foundRecords = true;
            }
        }

        if (!foundRecords) {
            cout << "\nNo records found for day "<< searchDay <<"."<<" Please select a different day or adjust your search criteria.\n" << endl;
        }

        do {
            cout << "\nWould you like to perform another search? Please enter 'Y' / 'y' for yes or 'N' / 'n' for no.: ";
            cin >> backToSearch;

            transform(backToSearch.begin(), backToSearch.end(), backToSearch.begin(), ::tolower);

            if ((backToSearch != "y" && backToSearch != "n") || cin.fail() || cin.peek() != '\n') {
                cout << "\nInvalid input received. Please enter 'Y' / 'y' to proceed or 'N' / 'n' to cancel.\n" << endl;

                cin.clear();

                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        } while (backToSearch != "y" && backToSearch != "n");

    } while (backToSearch == "y");
}
void searchByCustomer() {
    int searchCustomer;
    string backToSearch;
    string input;

    do {
        cout << "Enter the customer number to search for: ";
        cin >> input;

        while (!isValidInput(input)) {
            cin.clear();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input. Please enter a positive whole number." << endl;
            cout << "Enter the customer number to search for: ";
            cin >> input;
        }

        searchCustomer = stoi(input);

        cout << "\n----------------------------------------------------------------------------------------------------------" << endl;
        cout << "                                        Sales Records for Customer No. " << searchCustomer << " " << endl;
        cout << "------------------------------------------------------------------------------------------------------------" << endl;
        cout << "Cashier No.\tDay\tCustomer No.\tItem\tQuantity\tPrice\tTotal Cost\tAmount Paid\tChange" << endl;
        cout << "----------------------------------------------------------------------------------------------------------------" << endl;

        bool foundRecords = false;
        for (const auto &record : salesRecords) {
            if (record.getCustomerNumber() == searchCustomer) {
                displaySalesRecord(record);
                foundRecords = true;
            }
        }

        if (!foundRecords) {
            cout << "\nNo records found for customer " << searchCustomer << "." << endl;
        }

        do {
            cout << "\nDo you want to search again? ( 'Y' / 'y' or 'N' / 'n'): ";
            cin >> ws >> backToSearch; 

            transform(backToSearch.begin(), backToSearch.end(), backToSearch.begin(), ::tolower);

            if (cin.fail() || cin.peek() != '\n' || (backToSearch != "y" && backToSearch != "n")) {
                cout << "\nInvalid input. Please enter 'Y' / 'y' or 'N' / 'n'." << endl;

                cin.clear();

                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        } while (backToSearch != "y" && backToSearch != "n");

    } while (backToSearch == "y");
}

//View all sales records
void viewSalesRecords() {
    sort(salesRecords.begin(), salesRecords.end(), [](const SalesRecord& a, const SalesRecord& b) {
        return a.getDay() < b.getDay();
    });
    cout << "\n---------------------------------------------------------------------------------------------------------------" << endl;
    cout << "                                             Sales Records             " << endl;
    cout << "-----------------------------------------------------------------------------------------------------------------" << endl;
    cout << "Cashier No.\tDay\tCustomer No.\tItem\tQuantity\tPrice\t  Total Cost\tAmount Paid\t  Change" << endl;
    cout << "----------------------------------------------------------------------------------------------------------------" << endl;
    for (const auto& record : salesRecords) {
        cout << right << setw(6) << record.cashierNumber;
        cout << right << setw(12) << record.getDay(); 
        cout << right << setw(13) << record.getCustomerNumber(); 
        cout << right << setw(15) << record.itemName;
        cout << right <<setw(7) << record.quantity;
        cout << fixed << setprecision(2) << right << setw(17) << record.price;
        cout << setw(12) << record.totalCost;
        cout << right << setw(16) << record.amountPaid;
        cout << right << setw(11) << record.change << endl;
    }
    
}
//12121212
void displayInventory() {
    if (!inventory.empty()) {
        cout << "\nInventory:" << endl;
        cout << "No.   Name        Quantity         Price" << endl;
        for (int i = 0; i < inventory.size(); ++i) {
            cout << left << setw(5) << i + 1;
            cout << left << setw(15) << inventory[i].name;
            cout << setw(15) << inventory[i].quantity;
            cout << fixed << setprecision(2) << setw(10) << inventory[i].price << endl;
        }
    } else {
        cout << "\nInventory is empty." << endl;
    }
}

bool displayCurrentInventory(bool filterZeroQuantity) {
    bool itemsToDisplay = false;

    for (int i = 0; i < inventory.size(); ++i) {
        if (filterZeroQuantity && inventory[i].quantity == 0) {
            continue;
        }

        if (!itemsToDisplay) {
            cout << "\n  * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *" << endl;
            cout << "*                                                                     *" << endl;
            cout << "*                         Just browsing?                              *" << endl;
            cout << "*   No worries, take your time and enjoy the technology around you.   *" << endl;
            cout << "*                                                                     *" << endl;
            cout << " * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *" << endl;

            cout << "\nHot sellers! Check out our top-performing items below." << endl;
            cout << "No.   Name        Quantity         Price" << endl;

            itemsToDisplay = true;
        }

        cout << left << setw(5) << i + 1;
        cout << setw(15) << inventory[i].name;
        cout << setw(15) << inventory[i].quantity;
        cout << fixed << setprecision(2) << setw(10) << showpoint << inventory[i].price << endl;
    }

    return itemsToDisplay;
}
    //dre dapita ma adjust nato ang position para sa mga items.
    void displaySalesRecord(const SalesRecord& record) {
        cout << right << setw(6) << record.cashierNumber;
        cout << right << setw(12) << record.getDay();
        cout << right << setw(13) << record.getCustomerNumber();                                                                            
        cout << right << setw(15) << record.itemName;
        cout << right <<setw(7) << record.quantity;
        cout << fixed << setprecision(2) << right << setw(17) << record.price;
        cout << setw(12) << record.totalCost;
        cout << right << setw(16) << record.amountPaid;
        cout << right << setw(11) << record.change << endl;
}
void saveSalesRecords() {
    ofstream file("sales_records.txt", ofstream::trunc);  

    if (file.is_open()) {
        for (const auto& record : salesRecords) {
            file << record.cashierNumber << " " << record.day << " " << record.customerNumber << " "
                 << record.itemName << " " << record.quantity << " " << record.price << " "
                 << record.totalCost << " " << record.amountPaid << " " << record.change << "\n";
        }

        file.close();
    }
}
void loadSalesRecords() {
    ifstream file("sales_records.txt");
    if (file.is_open()) {
        salesRecords.clear();
        int cashierNumber, day, customerNumber, quantity;
        double price, totalCost, amountPaid, change;
        string itemName;

        while (file >> cashierNumber >> day >> customerNumber >> itemName >> quantity >> price >> totalCost >> amountPaid >> change) {
            SalesRecord record(cashierNumber, day, customerNumber, itemName, quantity, price, totalCost, amountPaid, change);
            salesRecords.push_back(record);
        }
        file.close();
    }
}
};

int main() {
    PointOfSale pos;

    do {
        pos.displayMenu();  
        int choice = pos.getChoice();  

        if (choice == 0) {
            pos.saveInventory();  
            pos.saveSalesRecords();  
            break;
        }

        pos.handleChoice(choice); 
    } while (true);

    return 0;
}
