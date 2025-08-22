/* 
GROUP 14
Eugene Godfirst Akpalu - 7262223
George Sarfo Terry - 7283623
Nsiah-Peprah Mary-Ann Akosua Agyapomaa - 7277423
Addae George Yeboah - 7258723
Elsie Tortoe - 7283923
Yaw Osei-Sempremooo - 7280423
Ishaq Khadijah Abdullah - 7273223
Owusu Emmanuel Junior - 7281023
John Barrison - 7267823
*/


#include <iostream>
#include <vector>
#include <iomanip>
#include <map>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

using namespace std;

// User class for authentication
class User {
private:
    string username;
    string password;
    string email;

public:
    User(string u, string p, string e) : username(u), password(p), email(e) {}

    string getUsername() const { return username; }
    string getPassword() const { return password; }
    string getEmail() const { return email; }

    void setPassword(string newPass) { password = newPass; }
    void setEmail(string newEmail) { email = newEmail; }
};

// Authentication Manager
class AuthManager {
private:
    vector<User> users;
    User* currentUser;
    string filename;

    string hashPassword(const string& password) {
        // Simple hash - in real app use proper encryption
        string hash = "";
        for (char c : password) {
            hash += to_string((int)c * 3 + 7);
        }
        return hash;
    }

    bool isValidEmail(const string& email) {
        return email.find('@') != string::npos && email.find('.') != string::npos;
    }

    bool isValidUsername(const string& username) {
        if (username.length() < 3) return false;
        for (char c : username) {
            if (!isalnum(c) && c != '_') return false;
        }
        return true;
    }

public:
    AuthManager() : currentUser(nullptr), filename("users.txt") {
        loadUsers();
    }

    ~AuthManager() {
        saveUsers();
    }

    bool registerUser(const string& username, const string& password, const string& email) {
        if (!isValidUsername(username)) {
            cout << "Invalid username! Use 3+ characters, letters, numbers, or underscore." << endl;
            return false;
        }
        
        if (!isValidEmail(email)) {
            cout << "Invalid email format!" << endl;
            return false;
        }

        if (password.length() < 6) {
            cout << "Password must be at least 6 characters!" << endl;
            return false;
        }

        for (size_t i = 0; i < users.size(); ++i) {
            if (users[i].getUsername() == username) {
                cout << "Username already exists!" << endl;
                return false;
            }
            if (users[i].getEmail() == email) {
                cout << "Email already registered!" << endl;
                return false;
            }
        }

        users.push_back(User(username, hashPassword(password), email));
        cout << "Registration successful!" << endl;
        return true;
    }

    bool login(const string& username, const string& password) {
        string hashedPass = hashPassword(password);
        for (size_t i = 0; i < users.size(); ++i) {
            if (users[i].getUsername() == username && users[i].getPassword() == hashedPass) {
                currentUser = &users[i];
                cout << "Login successful! Welcome, " << username << "!" << endl;
                return true;
            }
        }
        cout << "Invalid username or password!" << endl;
        return false;
    }

    void logout() {
        if (currentUser) {
            cout << "Goodbye, " << currentUser->getUsername() << "!" << endl;
            currentUser = nullptr;
        }
    }

    bool isLoggedIn() const {
        return currentUser != nullptr;
    }

    string getCurrentUser() const {
        return currentUser ? currentUser->getUsername() : "";
    }

    void loadUsers() {
        ifstream file(filename.c_str());
        if (!file.is_open()) return;

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string username, password, email;
            getline(ss, username, ',');
            getline(ss, password, ',');
            getline(ss, email);
            users.push_back(User(username, password, email));
        }
        file.close();
    }

    void saveUsers() {
        ofstream file(filename.c_str());
        if (!file.is_open()) return;

        for (size_t i = 0; i < users.size(); ++i) {
            file << users[i].getUsername() << "," 
                 << users[i].getPassword() << "," 
                 << users[i].getEmail() << endl;
        }
        file.close();
    }
};

// Helper function to convert string to lowercase
string toLowerCase(const string& str) {
    string result = str;
    transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

// Original Item class (unchanged)
class Item {
private:
    string name;
    double price;
    int stock;

public:
    Item(string n, double p, int s) : name(n), price(p), stock(s) {}

    string getName() const { return name; }
    double getPrice() const { return price; }
    int getStock() const { return stock; }

    void reduceStock(int quantity) { stock -= quantity; }
    void increaseStock(int quantity) { stock += quantity; }
};

// ShoppingCart class (modified to work with auth)
class ShoppingCart {
private:
    map<string, int> items;
    string username;

public:
    ShoppingCart(string user) : username(user) {}

    void addItem(Item& item, int quantity) {
        if (item.getStock() >= quantity) {
            items[item.getName()] += quantity;
            item.reduceStock(quantity);
            cout << "Added " << quantity << " " << item.getName() << "(s) to cart." << endl;
        } else {
            cout << "Error: Not enough stock for " << item.getName() << endl;
        }
    }

    void removeItem(Item& item, int quantity) {
        if (items.find(item.getName()) != items.end()) {
            if (items[item.getName()] >= quantity) {
                items[item.getName()] -= quantity;
                item.increaseStock(quantity);
                cout << "Removed " << quantity << " " << item.getName() << "(s) from cart." << endl;
                if (items[item.getName()] == 0) {
                    items.erase(item.getName());
                }
            } else {
                cout << "Error: Cannot remove more than available in cart." << endl;
            }
        } else {
            cout << "Error: Item not found in cart." << endl;
        }
    }

    void displayCart() const {
        if (items.empty()) {
            cout << "Your cart is empty." << endl;
            return;
        }
        cout << "\n=== " << username << "'s Shopping Cart ===" << endl;
        for (map<string, int>::const_iterator it = items.begin(); it != items.end(); ++it) {
            cout << it->first << " - Quantity: " << it->second << endl;
        }
    }

    double calculateTotal(const vector<Item>& inventory) const {
        double total = 0.0;
        for (map<string, int>::const_iterator cartIt = items.begin(); cartIt != items.end(); ++cartIt) {
            for (vector<Item>::const_iterator invIt = inventory.begin(); invIt != inventory.end(); ++invIt) {
                if (invIt->getName() == cartIt->first) {
                    total += invIt->getPrice() * cartIt->second;
                    break;
                }
            }
        }
        return total;
    }
};

// Main application
class ShoppingApp {
private:
    AuthManager auth;
    vector<Item> inventory;

    void initializeInventory() {
        inventory.push_back(Item("Laptop", 999.99, 10));
        inventory.push_back(Item("Mouse", 25.50, 50));
        inventory.push_back(Item("Keyboard", 45.75, 30));
        inventory.push_back(Item("Monitor", 199.99, 15));
        inventory.push_back(Item("Headphones", 79.99, 25));
    }

    void displayMainMenu() {
        cout << "\n=== Online Shopping System ===" << endl;
        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
    }

    void displayShoppingMenu() {
        cout << "\n=== Shopping Menu ===" << endl;
        cout << "1. Browse Items" << endl;
        cout << "2. Add Item to Cart" << endl;
        cout << "3. Remove Item from Cart" << endl;
        cout << "4. View Cart" << endl;
        cout << "5. Checkout" << endl;
        cout << "6. Logout" << endl;
        cout << "Enter your choice: ";
    }

    void browseItems() {
        cout << "\n=== Available Items ===" << endl;
        cout << left << setw(15) << "Item" << setw(10) << "Price" << setw(10) << "Stock" << endl;
        cout << "--------------------------------" << endl;
        for (size_t i = 0; i < inventory.size(); ++i) {
            cout << left << setw(15) << inventory[i].getName() 
                 << "$" << setw(9) << fixed << setprecision(2) << inventory[i].getPrice()
                 << inventory[i].getStock() << endl;
        }
    }

public:
    ShoppingApp() {
        initializeInventory();
    }

    void run() {
        int choice;
        string username, password, email;

        cout << "Welcome to the Online Shopping System!" << endl;

        while (true) {
            if (!auth.isLoggedIn()) {
                displayMainMenu();
                cin >> choice;

                switch (choice) {
                    case 1:
                        cout << "Enter username: ";
                        cin >> username;
                        cout << "Enter password: ";
                        cin >> password;
                        cout << "Enter email: ";
                        cin >> email;
                        auth.registerUser(username, password, email);
                        break;
                    case 2:
                        cout << "Enter username: ";
                        cin >> username;
                        cout << "Enter password: ";
                        cin >> password;
                        if (auth.login(username, password)) {
                            ShoppingCart cart(username);
                            // Shopping loop
                            int shopChoice;
                            string itemName;
                            int quantity;
                            
                            while (auth.isLoggedIn()) {
                                displayShoppingMenu();
                                cin >> shopChoice;

                                switch (shopChoice) {
                                    case 1:
                                        browseItems();
                                        break;
                                    case 2:
                                        browseItems();
                                        cout << "Enter item name: ";
                                        cin >> itemName;
                                        cout << "Enter quantity: ";
                                        cin >> quantity;
                                        for (size_t i = 0; i < inventory.size(); ++i) {
                                            if (toLowerCase(inventory[i].getName()) == toLowerCase(itemName)) {
                                                cart.addItem(inventory[i], quantity);
                                                break;
                                            }
                                        }
                                        break;
                                    case 3:
                                        cart.displayCart();
                                        cout << "Enter item name: ";
                                        cin >> itemName;
                                        cout << "Enter quantity to remove: ";
                                        cin >> quantity;
                                        for (size_t i = 0; i < inventory.size(); ++i) {
                                            if (toLowerCase(inventory[i].getName()) == toLowerCase(itemName)) {
                                                cart.removeItem(inventory[i], quantity);
                                                break;
                                            }
                                        }
                                        break;
                                    case 4:
                                        cart.displayCart();
                                        cout << "Total: $" << fixed << setprecision(2) << cart.calculateTotal(inventory) << endl;
                                        break;
                                    case 5:
                                        cart.displayCart();
                                        cout << "Total: $" << fixed << setprecision(2) << cart.calculateTotal(inventory) << endl;
                                        
                                        // Payment processing
                                        {
                                            string cardNumber, expiryDate, cvv, cardholderName;
                                            cout << "\n=== Payment Details ===" << endl;
                                            cout << "Enter card number: ";
                                            cin >> cardNumber;
                                            cout << "Enter expiry date (MM/YY): ";
                                            cin >> expiryDate;
                                            cout << "Enter CVV: ";
                                            cin >> cvv;
                                            cout << "Enter cardholder name: ";
                                            cin.ignore(); // Clear newline from previous input
                                            getline(cin, cardholderName);
                                            
                                            // Simple validation
                                            if (cardNumber.length() >= 13 && cardNumber.length() <= 19 && 
                                                expiryDate.length() == 5 && cvv.length() == 3) {
                                                cout << "Payment processed successfully!" << endl;
                                                cout << "Thank you for shopping, " << auth.getCurrentUser() << "!" << endl;
                                                auth.logout();
                                            } else {
                                                cout << "Invalid payment details. Please try again." << endl;
                                            }
                                        }
                                        break;
                                    case 6:
                                        auth.logout();
                                        break;
                                    default:
                                        cout << "Invalid choice. Try again." << endl;
                                }
                            }
                        }
                        break;
                    case 3:
                        cout << "Goodbye, Thank you for shopping with us!" << endl;
                        return;
                    default:
                        cout << "Invalid choice. Try again." << endl;
                }
            }
        }
    }
};

int main() {
    ShoppingApp app;
    app.run();
    return 0;
}

