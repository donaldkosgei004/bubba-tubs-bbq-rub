// What it does:
//  - Customers: name, address, phone - add, update, delete, view
//  - Products: name, price, manufacture date, units (1000 each to start)
//  - Recipes: product name + ingredients, by name
//  - Sales ticket: units x price + $2 per product line for the bottle,
//    then 9.25% sales tax on the subtotal
//  - Saves customers and product stock to files on exit, loads them on start

#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;

// How many things we have
const int NUM_PRODUCTS = 9;
const int NUM_INGREDIENTS = 20;
const int MAX_CUSTOMERS = 100;
const int MAX_INGREDIENTS_PER_PRODUCT = 14;
const int MAX_TICKET_ITEMS = 20;
const double TAX_RATE = 0.0925;
const double BOTTLE_CHARGE = 2.00;

// -------------------------------------------------
// PRODUCTS - parallel arrays. Same position = same product.
// -------------------------------------------------
string productNames[NUM_PRODUCTS] = {
    "Basic Dry Rub",
    "Basic Burn Dry Rub",
    "Wildfire Dry Rub",
    "Volcano Dry Rub",
    "Island Dry Rub",
    "Island Heat Dry Rub",
    "Basic BBQ Sauce",
    "Sweet BBQ Sauce",
    "Volcano BBQ Sauce"
};

double productPrices[NUM_PRODUCTS] = {3, 3, 4, 5, 3, 4, 3, 4, 5};

string productDates[NUM_PRODUCTS] = {
    "12/01/2026", "12/01/2026", "12/01/2026",
    "12/01/2026", "12/01/2026", "12/01/2026",
    "12/01/2026", "12/01/2026", "12/01/2026"
};

int productUnits[NUM_PRODUCTS] = {1000, 1000, 1000, 1000, 1000,
                                   1000, 1000, 1000, 1000};

// -------------------------------------------------
// INGREDIENTS - position 0 is ingredient 1 on the sheet.
// So ingredient number 1 = ingredientNames[0].
// -------------------------------------------------
string ingredientNames[NUM_INGREDIENTS] = {
    "Paprika", "Garlic Powder", "Brown Sugar", "Onion Powder", "Salt",
    "Sea Salt", "Black Pepper", "Hot Paprika", "Chili Powder", "Smoked Paprika",
    "Celery Salt", "Chili Powder", "Cayenne Pepper", "Ketchup", "Cider Vinegar",
    "Worcestershire sauce", "Water", "Lemon Extract", "Soy Sauce", "Diced Pepper Blend"
};

// -------------------------------------------------
// RECIPES - productIngredients[product][slot] = ingredient NUMBER (1-20)
// 0 means empty slot.
// -------------------------------------------------
int productIngredients[NUM_PRODUCTS][MAX_INGREDIENTS_PER_PRODUCT] = {
    {1, 2, 3, 4, 5, 7, 13, 0, 0, 0, 0, 0, 0, 0},          // Basic Dry Rub
    {1, 2, 3, 4, 5, 7, 13, 0, 0, 0, 0, 0, 0, 0},          // Basic Burn Dry Rub
    {2, 3, 4, 5, 7, 8, 12, 13, 0, 0, 0, 0, 0, 0},         // Wildfire Dry Rub
    {2, 3, 4, 5, 7, 8, 12, 13, 20, 0, 0, 0, 0, 0},        // Volcano Dry Rub
    {2, 3, 4, 6, 7, 18, 0, 0, 0, 0, 0, 0, 0, 0},          // Island Dry Rub
    {2, 3, 4, 6, 7, 13, 18, 0, 0, 0, 0, 0, 0, 0},         // Island Heat Dry Rub
    {1, 2, 3, 4, 5, 7, 13, 14, 15, 16, 17, 0, 0, 0},      // Basic BBQ Sauce
    {1, 2, 3, 4, 5, 14, 15, 16, 17, 18, 19, 0, 0, 0},     // Sweet BBQ Sauce
    {2, 3, 4, 5, 7, 8, 9, 12, 13, 14, 15, 16, 17, 20}     // Volcano BBQ Sauce
};

int productIngredientCount[NUM_PRODUCTS] = {7, 7, 8, 9, 6, 7, 11, 11, 14};

// -------------------------------------------------
// CUSTOMERS - parallel arrays. Empty to start.
// -------------------------------------------------
string customerNames[MAX_CUSTOMERS];
string customerAddresses[MAX_CUSTOMERS];
string customerPhones[MAX_CUSTOMERS];
int customerCount = 0;


// FUNCTIONS -

int readNumber() {
    int num;
    cin >> num;
    while (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please type a number: ";
        cin >> num;
    }
    cin.ignore(1000, '\n');
    return num;
}

void showProducts() {
    cout << "\n--- Products ---" << endl;
    cout << fixed << setprecision(2);
    for (int i = 0; i < NUM_PRODUCTS; i++) {
        cout << (i + 1) << ". " << productNames[i]
             << " - $" << productPrices[i]
             << " - " << productUnits[i] << " units"
             << " - made " << productDates[i] << endl;
    }
}

void showCustomers() {
    cout << "\n--- Customers ---" << endl;
    if (customerCount == 0) {
        cout << "No customers yet." << endl;
        return;
    }
    for (int i = 0; i < customerCount; i++) {
        cout << (i + 1) << ". " << customerNames[i] << endl;
        cout << "   " << customerAddresses[i] << endl;
        cout << "   " << customerPhones[i] << endl;
    }
}

void showRecipe(int productIndex) {
    cout << "\n" << productNames[productIndex] << " recipe:" << endl;
    for (int j = 0; j < productIngredientCount[productIndex]; j++) {
        int ingredientNumber = productIngredients[productIndex][j];
        // Sheet numbers start at 1, arrays start at 0, so -1
        cout << " - " << ingredientNames[ingredientNumber - 1] << endl;
    }
}

void showRecipes() {
    cout << "\n--- Recipes ---" << endl;
    for (int i = 0; i < NUM_PRODUCTS; i++) {
        showRecipe(i);
    }
}

void addCustomer() {
    if (customerCount >= MAX_CUSTOMERS) {
        cout << "Customer list is full." << endl;
        return;
    }
    cout << "\n--- Add Customer ---" << endl;
    cout << "Name: ";
    getline(cin, customerNames[customerCount]);
    cout << "Address: ";
    getline(cin, customerAddresses[customerCount]);
    cout << "Phone: ";
    getline(cin, customerPhones[customerCount]);
    customerCount++;
    cout << "Customer added." << endl;
}

void updateCustomer() {
    if (customerCount == 0) {
        cout << "No customers to update." << endl;
        return;
    }
    showCustomers();
    cout << "Enter customer number to update (1-" << customerCount << "): ";
    int num = readNumber();
    if (num < 1 || num > customerCount) {
        cout << "That customer number does not exist." << endl;
        return;
    }
    int index = num - 1;
    cout << "New name (was " << customerNames[index] << "): ";
    getline(cin, customerNames[index]);
    cout << "New address (was " << customerAddresses[index] << "): ";
    getline(cin, customerAddresses[index]);
    cout << "New phone (was " << customerPhones[index] << "): ";
    getline(cin, customerPhones[index]);
    cout << "Customer updated." << endl;
}

void deleteCustomer() {
    if (customerCount == 0) {
        cout << "No customers to delete." << endl;
        return;
    }
    showCustomers();
    cout << "Enter customer number to delete (1-" << customerCount << "): ";
    int num = readNumber();
    if (num < 1 || num > customerCount) {
        cout << "That customer number does not exist." << endl;
        return;
    }
    int index = num - 1;
    // Shift everyone after this one up by one place
    for (int i = index; i < customerCount - 1; i++) {
        customerNames[i] = customerNames[i + 1];
        customerAddresses[i] = customerAddresses[i + 1];
        customerPhones[i] = customerPhones[i + 1];
    }
    customerCount--;
    cout << "Customer deleted." << endl;
}

void makeSalesTicket() {
    if (customerCount == 0) {
        cout << "Add a customer first." << endl;
        return;
    }
    showCustomers();
    cout << "Enter customer number for this sale (1-" << customerCount << "): ";
    int custNum = readNumber();
    if (custNum < 1 || custNum > customerCount) {
        cout << "That customer number does not exist." << endl;
        return;
    }
    int custIndex = custNum - 1;

    // Ticket items, kept in small local arrays for this one sale
    int ticketProduct[MAX_TICKET_ITEMS];
    int ticketUnits[MAX_TICKET_ITEMS];
    double ticketLineTotal[MAX_TICKET_ITEMS];
    int ticketCount = 0;
    double subtotal = 0;

    showProducts();
    while (ticketCount < MAX_TICKET_ITEMS) {
        cout << "\nEnter product number (1-9), or 0 to finish: ";
        int prodNum = readNumber();
        if (prodNum == 0) {
            break;
        }
        if (prodNum < 1 || prodNum > NUM_PRODUCTS) {
            cout << "Pick 1 to 9, or 0 to finish." << endl;
            continue;
        }
        int prodIndex = prodNum - 1;
        cout << "How many units of " << productNames[prodIndex] << "? ";
        int units = readNumber();
        if (units <= 0) {
            cout << "Units must be more than 0." << endl;
            continue;
        }
        if (units > productUnits[prodIndex]) {
            cout << "Only " << productUnits[prodIndex] << " units left." << endl;
            continue;
        }
        // Good sale: take them out of stock
        productUnits[prodIndex] = productUnits[prodIndex] - units;
        // Line total = units x price + $2 bottle charge for this line
        double lineTotal = units * productPrices[prodIndex] + BOTTLE_CHARGE;
        ticketProduct[ticketCount] = prodIndex;
        ticketUnits[ticketCount] = units;
        ticketLineTotal[ticketCount] = lineTotal;
        ticketCount++;
        subtotal = subtotal + lineTotal;
        cout << "Added. Subtotal so far: $" << fixed << setprecision(2) << subtotal << endl;
    }

    if (ticketCount == 0) {
        cout << "No items sold." << endl;
        return;
    }

    // Print the ticket
    double tax = subtotal * TAX_RATE;
    double total = subtotal + tax;
    cout << "\n===== SALES TICKET =====" << endl;
    cout << "Customer: " << customerNames[custIndex] << endl;
    cout << "Address: " << customerAddresses[custIndex] << endl;
    cout << "Phone: " << customerPhones[custIndex] << endl;
    cout << fixed << setprecision(2);
    cout << "------------------------" << endl;
    for (int i = 0; i < ticketCount; i++) {
        int p = ticketProduct[i];
        cout << productNames[p] << " - " << ticketUnits[i]
             << " x $" << productPrices[p]
             << " + $2.00 bottle = $" << ticketLineTotal[i] << endl;
    }
    cout << "------------------------" << endl;
    cout << "Subtotal: $" << subtotal << endl;
    cout << "Tax (9.25%): $" << tax << endl;
    cout << "Total: $" << total << endl;
    cout << "========================" << endl;
}

void saveData() {
    // Customers file: count, then name / address / phone for each
    ofstream custFile("customers.txt");
    if (custFile.is_open()) {
        custFile << customerCount << endl;
        for (int i = 0; i < customerCount; i++) {
            custFile << customerNames[i] << endl;
            custFile << customerAddresses[i] << endl;
            custFile << customerPhones[i] << endl;
        }
        custFile.close();
    }
    // Product stock file: units left for each of the 9 products
    ofstream prodFile("products.txt");
    if (prodFile.is_open()) {
        for (int i = 0; i < NUM_PRODUCTS; i++) {
            prodFile << productUnits[i] << endl;
        }
        prodFile.close();
    }
    cout << "Saved to customers.txt and products.txt" << endl;
}

void loadData() {
    // If the files are not there yet (first run), keep the starting values.
    ifstream custFile("customers.txt");
    if (custFile.is_open()) {
        custFile >> customerCount;
        custFile.ignore(1000, '\n');
        if (customerCount > MAX_CUSTOMERS) {
            customerCount = MAX_CUSTOMERS;
        }
        for (int i = 0; i < customerCount; i++) {
            getline(custFile, customerNames[i]);
            getline(custFile, customerAddresses[i]);
            getline(custFile, customerPhones[i]);
        }
        custFile.close();
    }
    ifstream prodFile("products.txt");
    if (prodFile.is_open()) {
        for (int i = 0; i < NUM_PRODUCTS; i++) {
            prodFile >> productUnits[i];
        }
        prodFile.close();
    }
}

void showMenu() {
    cout << "\n===== Bubba Tub's BBQ Rub =====" << endl;
    cout << "1. View Customers" << endl;
    cout << "2. View Products" << endl;
    cout << "3. View Recipes" << endl;
    cout << "4. Add Customer" << endl;
    cout << "5. Update Customer" << endl;
    cout << "6. Delete Customer" << endl;
    cout << "7. Make Sales Ticket" << endl;
    cout << "8. Save and Exit" << endl;
    cout << "Enter your choice: ";
}

int main() {
    loadData();
    cout << "Welcome to Bubba Tub's BBQ Rub!" << endl;

    int choice = 0;
    while (choice != 8) {
        showMenu();
        choice = readNumber();

        if (choice == 1) {
            showCustomers();
        } else if (choice == 2) {
            showProducts();
        } else if (choice == 3) {
            showRecipes();
        } else if (choice == 4) {
            addCustomer();
        } else if (choice == 5) {
            updateCustomer();
        } else if (choice == 6) {
            deleteCustomer();
        } else if (choice == 7) {
            makeSalesTicket();
        } else if (choice == 8) {
            saveData();
            cout << "Goodbye!" << endl;
        } else {
            cout << "Pick 1 to 8." << endl;
        }
    }
    return 0;
}
