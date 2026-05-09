#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include "Models/Seller.h"
#include "Models/Buyer.h"
#include "Models/Admin.h"
#include "Utils/Helper.h"

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

using namespace std;

int main() {
    srand(time(0));
    
    // Create Data directory
    #ifdef _WIN32
        _mkdir("Data");
    #else
        mkdir("Data", 0777);
    #endif
    
    // Initialize password file if not exists
    ifstream passCheck("Data/passwords.txt");
    if (!passCheck.is_open()) {
        ofstream passFile("Data/passwords.txt");
        if (passFile.is_open()) {
            passFile << "ADMIN:admin123" << endl;
            passFile << "SELLER:1234" << endl;
            passFile.close();
        }
    }
    passCheck.close();

    Seller s("Ali", 1, "1234");
    Buyer b("Ahmed", 2);
    Admin a("Boss", 3, "admin123");

    int role;

    do {
        clearScreen();
        printHeader("E-COMMERCE SYSTEM");
        cout << "\n";
        cout << "  +--------------------------------------------------+\n";
        cout << "  |                   MAIN MENU                      |\n";
        cout << "  +--------------------------------------------------+\n";
        cout << "  |                                                  |\n";
        cout << "  |   1. Seller Panel                                |\n";
        cout << "  |   2. Buyer Panel                                 |\n";
        cout << "  |   3. Admin Panel                                 |\n";
        cout << "  |   0. Exit                                        |\n";
        cout << "  |                                                  |\n";
        cout << "  +--------------------------------------------------+\n";
        cout << "\n  Choice: ";
        cin >> role;

        if (role == 1) {
            if (s.login()) {
                s.menu();
            }
        }
        else if (role == 2) {
            int c;
            do {
                clearScreen();
                printHeader("BUYER DASHBOARD");
                cout << "\n";
                cout << "  +--------------------------------------------------+\n";
                cout << "  |                   BUYER MENU                     |\n";
                cout << "  +--------------------------------------------------+\n";
                cout << "  |                                                  |\n";
                cout << "  |   1. View Products                               |\n";
                cout << "  |   2. Add to Cart                                 |\n";
                cout << "  |   3. View Cart                                   |\n";
                cout << "  |   4. Remove from Cart                            |\n";
                cout << "  |   5. Checkout                                    |\n";
                cout << "  |   0. Exit                                        |\n";
                cout << "  |                                                  |\n";
                cout << "  +--------------------------------------------------+\n";
                cout << "\n  Choice: ";
                cin >> c;

                if (c == 1) {
                    s.viewProducts();
                }
                else if (c == 2) {
                    s.viewProducts();
                    int id;
                    cout << "\n  Enter Product ID: "; 
                    cin >> id;
                    vector<Product>& products = s.getProducts();
                    bool found = false;
                    for (size_t i = 0; i < products.size(); i++) {
                        if (products[i].productid == id) {
                            b.addToCart(products[i]);
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        printError("Product not found!");
                        waitForEnter();
                    }
                }
                else if (c == 3) b.viewCart();
                else if (c == 4) b.removeFromCart(s.getProducts());
                else if (c == 5) b.checkout();
                else if (c != 0) printError("Invalid choice!");
                
            } while (c != 0);
        }
        else if (role == 3) {
            if (a.login()) {
                a.menu(b, s);
            }
        }

    } while (role != 0);

    clearScreen();
    printHeader("THANK YOU");
    cout << "\n  Thank you for using E-Commerce System!\n";
    cout << "  Have a great day!\n\n";
    
    return 0;
}