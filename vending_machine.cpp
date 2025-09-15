// main.cpp
// Vending Machine

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <iomanip>
#include <limits>
#include <cmath>


using namespace std;

// Helper to format cents as currency
string centsToStr(int cents) {
    int pounds = cents / 100;
    int p = abs(cents % 100);
    std::ostringstream oss;
    oss << "£" << pounds << "." << setw(2) << setfill('0') << p;
    return oss.str();
}

struct Item {
    string code;
    string name;
    string category;
    int price_cents;    // price in cents
    int stock;          // number of items available

    Item() {}
    Item(string c, string n, string cat, int pc, int st)
        : code(c), name(n), category(cat), price_cents(pc), stock(st) {}
};

class VendingMachine {
private:
    map<string, Item> items; // keyed by code
public:
    VendingMachine() {
        // Initialize with a menu of items (codes, name, category, price cents, stock)
        addItem(Item("A1","Espresso","Hot Drinks",120,5));
        addItem(Item("A2","Latte","Hot Drinks",180,4));
        addItem(Item("A3","Tea","Hot Drinks",100,6));
        addItem(Item("B1","Coke","Cold Drinks",150,8));
        addItem(Item("B2","Water","Cold Drinks",90,10));
        addItem(Item("C1","Snickers","Chocolate",110,6));
        addItem(Item("C2","Digestive Biscuits","Biscuits",95,5));
        addItem(Item("D1","Chips","Snacks",130,3));
    }

    void addItem(const Item& it) {
        items[it.code] = it;
    }

    void displayMenu() {
        cout << "====== VENDING MACHINE MENU ======\n";
        cout << left << setw(6) << "Code" << setw(25) << "Item" << setw(12) << "Category" << setw(8) << "Price" << "Stock\n";
        cout << "-----------------------------------------------------------\n";
        for (auto &p : items) {
            const Item &it = p.second;
            cout << left << setw(6) << it.code << setw(25) << it.name << setw(12) << it.category
                 << setw(8) << centsToStr(it.price_cents) << it.stock << "\n";
        }
        cout << "----------------------------------\n";
    }

    bool validCode(const string& code) {
        return items.find(code) != items.end();
    }

    Item& getItem(const string& code) {
        return items[code];
    }

    // Process a purchase attempt: returns change (in cents). If fail, returns negative and prints message.
    int purchase(const string& code, int paid_cents) {
        if (!validCode(code)) {
            cout << "Invalid selection code.\n";
            return -1;
        }
        Item &it = items[code];
        if (it.stock <= 0) {
            cout << "Sorry, " << it.name << " is out of stock.\n";
            return -2;
        }
        if (paid_cents < it.price_cents) {
            cout << "Insufficient funds. Please provide at least " << centsToStr(it.price_cents) << ".\n";
            return -3;
        }
        // Dispense
        it.stock -= 1;
        cout << "Dispensing: " << it.name << " (" << it.category << "). Enjoy!\n";
        int change = paid_cents - it.price_cents;
        if (change > 0) {
            cout << "Returning change: " << centsToStr(change) << "\n";
        } else {
            cout << "Exact amount provided. No change due.\n";
        }
        // Suggestion system: simple rule-based
        suggestAfterPurchase(it.category);
        return change;
    }

    void suggestAfterPurchase(const string& category) {
        // Simple suggestion: if user bought a hot drink, suggest biscuits or chocolate
        cout << "Suggestion: ";
        if (category == "Hot Drinks") {
            cout << "Would you like a biscuit with that? Try code C2 (Digestive Biscuits).\n";
        } else if (category == "Cold Drinks") {
            cout << "Suggestion: Add a snack? Try D1 (Chips).\n";
        } else {
            cout << "Check our drinks for a combo — e.g. A2 (Latte).\n";
        }
    }
};

int readIntCentsFromUser() {
    // Read a monetary value (like 1.50 or 0.90) and convert to cents.
    double val;
    while (true) {
        if (!(cin >> val)) {
            cout << "Invalid number. Try again: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            // round to nearest cent
            int cents = static_cast<int>(round(val * 100.0));
            return cents;
        }
    }
}

int main() {
    VendingMachine vm;
    cout << "Welcome to the C++ Vending Machine!\n";

    while (true) {
        vm.displayMenu();
        cout << "Enter item code to buy (or Q to quit): ";
        string code;
        cin >> code;
        if (code == "Q" || code == "q") {
            cout << "Thank you! Goodbye.\n";
            break;
        }
        if (!vm.validCode(code)) {
            cout << "Invalid code. Please try again.\n";
            continue;
        }
        Item &selected = vm.getItem(code);
        if (selected.stock <= 0) {
            cout << "Selected item is out of stock. Please select another.\n";
            continue;
        }
        cout << "You selected: " << selected.name << " - Price: " << centsToStr(selected.price_cents) << "\n";
        cout << "Enter amount to insert (e.g. 1.50): ";
        int inserted_cents = readIntCentsFromUser();

        // Allow user to add more money or cancel
        while (inserted_cents < selected.price_cents) {
            double needed = (selected.price_cents - inserted_cents) / 100.0;
            cout << "You have inserted " << centsToStr(inserted_cents) << ". You need " << fixed << setprecision(2) << needed << " more.\n";
            cout << "Insert additional amount (or type 0 to cancel): ";
            int add = readIntCentsFromUser();
            if (add == 0) {
                cout << "Transaction cancelled. Returning inserted money: " << centsToStr(inserted_cents) << "\n";
                inserted_cents = 0;
                break;
            }
            inserted_cents += add;
        }
        if (inserted_cents == 0) continue; // cancelled

        int change = vm.purchase(code, inserted_cents);
        if (change >= 0) {
            // After purchase ask if they want another
            cout << "Would you like to buy another item? (Y/N): ";
            char yn; cin >> yn;
            if (yn == 'Y' || yn == 'y') continue;
            else { cout << "Thank you for your purchase!\n"; break; }
        } else {
            // Negative result handled inside purchase() with message. Return inserted money if necessary.
            if (change == -3) {
                cout << "Returning your inserted money: " << centsToStr(inserted_cents) << "\n";
            }
        }
    }
    return 0;
}
