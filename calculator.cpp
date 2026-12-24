// Core computation, parsing, validation and table formatting for Variant 5
// Executed by: Demchenko M. O., group KN-226e (Lab 5 refactoring)
#include "calculator.h"

#include <cmath>
#include <iomanip>
#include <sstream>

using namespace std;

string num(double value) {
    ostringstream out;
    out << value;
    return out.str();
}

string dataText(const Data& d) {
    return "x from " + num(d.xStart) + " to " + num(d.xEnd) + ", step " + num(d.dx)
           + ", n = " + to_string(d.n);
}

// Throw exception when input stream extraction fails
void checkValidInput(const istream& in) {
    if (in.fail()) {
        throw "Incorrect input";
    }
}

// Throw exception when parameter n violates Variant 5 constraints
void checkValidN(double n) {
    if (!isfinite(n) || n != floor(n)) {
        throw "Parameter n must be a whole number";
    }
    if (n < 1 || n > MAX_N) {
        throw "Parameter n must be in range [1, 1000]";
    }
}

// Throw exception when any parameter in Data violates Variant 5 constraints
void checkValidParams(const Data& d) {
    if (!isfinite(d.xStart) || !isfinite(d.xEnd) || !isfinite(d.dx)) {
        throw "Input values must be finite numbers";
    }
    if (d.xEnd < d.xStart) {
        throw "End value cannot be smaller than start value";
    }
    if (d.dx <= 0) {
        throw "Step dx must be greater than 0";
    }
    // >= matches SRS FR-06 / TC-05: 0..999 step 1 = 1000 rows (valid), 0..1000 = 1001 rows (rejected)
    if ((d.xEnd - d.xStart) / d.dx >= MAX_POINTS) {
        throw "Table would exceed maximum number of rows (1000)";
    }
    checkValidN(static_cast<double>(d.n));
}

// Parse a single finite double from a full line
double parseDouble(const string& line) {
    istringstream in(line);
    double value = 0;
    in >> value;
    checkValidInput(in);
    if (!(in >> ws).eof() || !isfinite(value)) {
        throw "Incorrect input";
    }
    return value;
}

// Parse a single integer from a full line
int parseInt(const string& line) {
    istringstream in(line);
    int value = 0;
    in >> value;
    checkValidInput(in);
    if (!(in >> ws).eof()) {
        throw "Incorrect input";
    }
    return value;
}

// Data validation functions (shared between keyboard and file):
// return "" if valid, otherwise an error description
string checkXEnd(const Data& d) {
    if (d.xEnd < d.xStart) {
        return "the end value (" + num(d.xEnd) + ") cannot be smaller than the start value ("
               + num(d.xStart) + ")";
    }
    return "";
}

string checkDx(const Data& d) {
    if (d.dx <= 0) {
        return "the step must be greater than 0, for example 0.5 or 1";
    }
    if ((d.xEnd - d.xStart) / d.dx >= MAX_POINTS) {
        return "the step is too small: the table would have more than " + to_string(MAX_POINTS)
               + " rows, so choose a bigger step";
    }
    return "";
}

string checkN(double n) {
    if (!isfinite(n) || n != floor(n)) {
        return "parameter n must be a whole number, for example 1, 2 or 5";
    }
    if (n < 1) {
        return "parameter n must be at least 1";
    }
    if (n > MAX_N) {
        return "parameter n cannot be greater than " + to_string(MAX_N);
    }
    return "";
}

// Calculate y for a single value of x (Variant 5)
double calcY(double x, int n) {
    // x < 0: sum(i = 0..n) of prod(j = 0..n+1) (i - j/2)
    if (x < 0) {
        double sum = 0;
        for (int i = 0; i <= n; i++) {
            double prod_i = 1;
            for (int j = 0; j <= n + 1; j++) {
                prod_i *= (i - j / 2.0);
            }
            sum += prod_i;
        }
        return sum;
    }
    // x >= 0: x + prod(j = 1..n) (j / (x + 3j))
    double prod = 1;
    for (int j = 1; j <= n; j++) {
        double denom = x + 3.0 * j;
        if (fabs(denom) < 1e-12) return NAN;
        prod *= static_cast<double>(j) / denom;
    }
    return x + prod;
}

// Print table to screen (cout) or to file (ofstream)
void printTable(ostream& out, const Data& d) {
    out << "            x |                y\n"
        << " -------------+-----------------\n";
    for (int k = 0; d.xStart + k * d.dx <= d.xEnd + 1e-9; k++) {
        double x = d.xStart + k * d.dx;
        if (fabs(x) < 1e-9) x = 0;
        out << " " << setw(12) << x << " | ";

        double y = calcY(x, d.n);
        if (isnan(y)) {
            out << setw(16) << "not defined" << "\n";
            continue;
        }
        if (isfinite(y)) out << setw(16) << y << "\n";
        else out << setw(16) << "too large" << "\n";
    }
}