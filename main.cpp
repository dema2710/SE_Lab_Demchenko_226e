// Laboratory work 5 "Testing of code" (refactored Lab 2, Variant 5)
// Table of values of function y(x) for x from x_start to x_end with step dx:
//   y = sum(i = 0..n) prod(j = 0..n+1) (i - j/2),   if x < 0
//   y = x + prod(j = 1..n) (j / (x + 3j)),          if x >= 0
// Executed by: Demchenko M. O., group KN-226e
#include "calculator.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

// Framed section title
void printTitle(const string& title) {
    cout << "\n==========================================================\n"
         << "  " << title << "\n"
         << "==========================================================\n";
}

// Read a line; if input ends (Ctrl+D/Ctrl+Z), exit program
string readLine(const string& text) {
    cout << text;
    string line;
    if (!getline(cin, line)) {
        cout << "\n Input ended. Goodbye!\n";
        exit(0);
    }
    return line;
}

void pause() {
    readLine("\n Press Enter to continue...");
}

// Read a real number using parseDouble() + try/catch exception handling
double readDouble(const string& text) {
    while (true) {
        string line = readLine(text);
        try {
            return parseDouble(line);
        } catch (const char* ex) {
            if (line.empty()) cout << " Nothing was entered (" << ex << "). ";
            else cout << " \"" << line << "\" is not a number (" << ex << "). ";
            cout << "Please type a number, for example -1 or 0.5 (use a dot, not a comma).\n";
        }
    }
}

// Read menu option number using parseInt() + try/catch exception handling
int readInt(const string& text) {
    while (true) {
        string line = readLine(text);
        try {
            return parseInt(line);
        } catch (const char* ex) {
            if (line.empty()) cout << " Nothing was entered (" << ex << "). ";
            else cout << " \"" << line << "\" is not a menu option (" << ex << "). ";
            cout << "Please type a number from 0 to 4.\n";
        }
    }
}

bool askYesNo(const string& text) {
    while (true) {
        string answer = readLine(text);
        if (answer == "y" || answer == "Y") return true;
        if (answer == "n" || answer == "N") return false;
        cout << " Please type y for yes or n for no.\n";
    }
}

// Input from keyboard: each value is re-asked until it is valid
Data enterFromKeyboard() {
    printTitle("ENTER DATA FROM KEYBOARD");
    cout << " The table shows y for every x from the start value to the end value,\n"
         << " moving by the step. Example: start -1, end 2, step 1 gives\n"
         << " x = -1, 0, 1, 2.\n\n";
    Data d;
    string error;

    d.xStart = readDouble(" Start value of x (where the table begins, e.g. -1): ");

    do {
        d.xEnd = readDouble(" End value of x (where the table ends, not smaller than the start, e.g. 2): ");
        error = checkXEnd(d);
        if (!error.empty()) cout << " Wrong value: " << error << ". Please try again.\n";
    } while (!error.empty());

    do {
        d.dx = readDouble(" Step (how much x grows in each row, greater than 0, e.g. 1): ");
        error = checkDx(d);
        if (!error.empty()) cout << " Wrong value: " << error << ". Please try again.\n";
    } while (!error.empty());

    double n = 0;
    do {
        n = readDouble(" Parameter n (upper limit of the loops; whole number from 1 to " + to_string(MAX_N) + ", e.g. 2): ");
        error = checkN(n);
        if (!error.empty()) cout << " Wrong value: " << error << ". Please try again.\n";
    } while (!error.empty());
    d.n = static_cast<int>(n);

    // Final exception-based invariant check
    checkValidParams(d);

    cout << "\n Data accepted: " << dataText(d) << "\n";
    pause();
    return d;
}

// Load from file: previous data is replaced only if the entire file is valid
bool loadFromFile(Data& data) {
    printTitle("LOAD DATA FROM FILE");
    cout << " The file must contain 4 numbers separated by spaces, in this order:\n"
         << "   start  end  step  n     (example: -1 2 1 2)\n\n";
    string fileName = readLine(" File name (just press Enter to use input.txt): ");
    if (fileName.empty()) fileName = "input.txt";

    ifstream file(fileName);
    Data d;
    double n = 0;
    string extra, error;
    if (!file) {
        error = "the file was not found. Check the name and that the file is in the program folder";
    } else if (!(file >> d.xStart >> d.xEnd >> d.dx >> n)) {
        error = "the file must contain 4 numbers: start, end, step and n";
    } else if (file >> extra) {
        error = "the file contains more than 4 values";
    }
    if (error.empty()) error = checkXEnd(d);
    if (error.empty()) error = checkDx(d);
    if (error.empty()) error = checkN(n);

    if (error.empty()) {
        d.n = static_cast<int>(n);
        checkValidParams(d);
        data = d;
        cout << "\n Data loaded: " << dataText(data) << "\n";
    } else {
        cout << "\n Could not load \"" << fileName << "\": " << error << ".\n"
             << " Your previous data was not changed.\n";
    }
    pause();
    return error.empty();
}

// Show table and optionally save it to results.txt
void calculate(const Data& d, bool hasData) {
    printTitle("RESULT TABLE");
    if (!hasData) {
        cout << " There is no data yet. Please enter it first: option 1 (keyboard) or option 2 (file).\n";
        pause();
        return;
    }
    checkValidParams(d);
    cout << " Data: " << dataText(d) << "\n\n";
    printTable(cout, d);

    if (askYesNo("\n Do you want to save this table to the file results.txt? (y/n): ")) {
        ofstream file("results.txt");
        if (file) {
            file << "Data: " << dataText(d) << "\n\n";
            printTable(file, d);
            cout << " Table saved to results.txt\n";
        } else {
            cout << " Sorry, the file results.txt could not be created.\n";
        }
    }
    pause();
}

// Help screen
void showHelp() {
    printTitle("HELP");
    cout << " WHAT THE PROGRAM DOES\n"
         << "   Builds a table of y(x) for x = start, start + step, start + 2*step, ... up to the end.\n\n"
         << " INPUT DATA\n"
         << "   Start value   where the table begins      any number, e.g. -1\n"
         << "   End value     where the table ends        not smaller than the start, e.g. 2\n"
         << "   Step          how much x grows in each row greater than 0, at most " << MAX_POINTS << " rows\n"
         << "   Parameter n   upper limit of the loops in the formula,\n"
         << "                 whole number from 1 to " << MAX_N << ".\n"
         << "   Use a dot for decimals: 0.5, not 0,5\n\n"
         << " HOW TO USE\n"
         << "   1. Enter data from the keyboard (option 1) or load it from a file (option 2).\n"
         << "   2. Choose option 3 to see the table. You can save it to results.txt.\n"
         << "   If a value is wrong, the program explains why and asks again.\n\n"
         << " FILE FORMAT\n"
         << "   4 numbers separated by spaces, in this order: start end step n\n"
         << "   Example: -1 2 1 2     (default file name: input.txt)\n\n"
         << " SPECIAL RESULTS IN THE TABLE\n"
         << "   not defined   denominator (x + 3j) equals zero\n"
         << "   too large     the value is bigger than the computer can store\n";
    pause();
}

// Main menu: program description, current data and options
void showMenu(const Data& d, bool hasData) {
    printTitle("FUNCTION TABLE CALCULATOR (Variant 5) - MAIN MENU");
    cout << " This program calculates the function y(x) for every x\n"
         << " from a start value to an end value with a chosen step and shows a table:\n"
         << "   y = sum(i = 0..n) prod(j = 0..n+1) (i - j/2)   if x < 0\n"
         << "   y = x + prod(j = 1..n) (j / (x + 3j))          if x >= 0\n"
         << "----------------------------------------------------------\n";
    if (hasData) cout << " Current data: " << dataText(d) << "\n";
    else cout << " Current data: not entered yet (choose 1 or 2)\n";
    cout << "----------------------------------------------------------\n"
         << " 1. Enter data from keyboard  - type the start, end, step and n\n"
         << " 2. Load data from file       - read the same 4 values from a file\n"
         << " 3. Calculate and show table  - build the table of y(x), save it if needed\n"
         << " 4. Help                      - meaning of every value, rules, examples\n"
         << " 0. Exit                      - close the program\n";
}

int main() {
    Data data;
    bool hasData = false;

    try {
        while (true) {
            showMenu(data, hasData);
            int choice = readInt(" Choose an option (0-4): ");

            if (choice == 1) {
                data = enterFromKeyboard();
                hasData = true;
            } else if (choice == 2) {
                if (loadFromFile(data)) hasData = true;
            } else if (choice == 3) {
                calculate(data, hasData);
            } else if (choice == 4) {
                showHelp();
            } else if (choice == 0) {
                cout << " Goodbye!\n";
                return 0;
            } else {
                cout << " There is no option " << choice << ". Please choose a number from 0 to 4.\n";
            }
        }
    } catch (const char* ex) {
        cout << "Error: " << ex << endl;
        return -1;
    } catch (...) {
        cout << "Unknown error" << endl;
        return -2;
    }
}