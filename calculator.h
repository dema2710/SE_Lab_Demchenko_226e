// Core computation, parsing, validation and table formatting for Variant 5
// Executed by: Demchenko M. O., group KN-226e (Lab 5 refactoring)
#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <istream>
#include <ostream>
#include <string>

// Limits: maximum number of rows in the table and maximum n
const int MAX_POINTS = 1000;
const int MAX_N = 1000;

// Input data: start, end, step and parameter n
struct Data {
    double xStart = 0;
    double xEnd = 0;
    double dx = 0;
    int n = 0;  // upper limit of loop counters i and j in the formula
};

// Format number as compact string: -1, 0.5, 2
std::string num(double value);
std::string dataText(const Data& d);

// Lab 5 exception-based checks (throw const char* on error)
void checkValidInput(const std::istream& in);
void checkValidN(double n);
void checkValidParams(const Data& d);

// String parsing using checkValidInput() (throws const char* on error)
double parseDouble(const std::string& line);
int parseInt(const std::string& line);

// String-returning validation helpers (used by interactive prompts & file loader)
std::string checkXEnd(const Data& d);
std::string checkDx(const Data& d);
std::string checkN(double n);

// Core Variant 5 calculation (role of calculate() in Lab 5 manual)
double calcY(double x, int n);

// Print formatted table to screen (cout) or file (ofstream)
void printTable(std::ostream& out, const Data& d);

#endif // CALCULATOR_H