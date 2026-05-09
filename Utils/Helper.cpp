#include "Helper.h"
#include <iostream>
#include <cstdlib>
#include <iomanip>

using namespace std;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void waitForEnter() {
    cout << "\n========================================\n";
    cout << "     Press Enter to continue...\n";
    cout << "========================================";
    cin.ignore();
    cin.get();
}

void printHeader(const string& title) {
    cout << "\n========================================\n";
    cout << "  " << title << endl;
    cout << "========================================\n";
}

void printSubHeader(const string& title) {
    cout << "\n----------------------------------------\n";
    cout << "  " << title << endl;
    cout << "----------------------------------------\n";
}

void printSuccess(const string& message) {
    cout << "[SUCCESS] " << message << endl;
}

void printError(const string& message) {
    cout << "[ERROR] " << message << endl;
}

void printInfo(const string& message) {
    cout << "[INFO] " << message << endl;
}

void printSeparator() {
    cout << "----------------------------------------\n";
}