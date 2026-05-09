#ifndef HELPER_H
#define HELPER_H

#include <string>

using namespace std;

void clearScreen();
void waitForEnter();
void printHeader(const string& title);
void printSubHeader(const string& title);
void printSuccess(const string& message);
void printError(const string& message);
void printInfo(const string& message);
void printSeparator();

#endif