#include "calculator.h"
#include <cmath>
#include <sstream>
#include <stdexcept>

// calculate first or second branch due to x_start value
namespace {
double firstBranch(double x, int n) {
    double result = 0;
    for (int i = 0; i <= n + 3; ++i)
        for (int j = 0; j <= n; ++j)
            result += std::pow(i + x - j, 2);
    return result;
}
double secondBranch(double x, int n) {
    double prod = 1, sum = 0;
    for (int j = 1; j <= n; ++j) {
        prod *= (7 * x - j);
        sum += (j + 2.0) / (double(j) * j);
    }
    return prod - 6 * x * sum;
}
}

// Function for main Calculate function
double calculateY(double x, int n) {
    if (x < -2) {
        return firstBranch(x, n);
    }
    else {
        return secondBranch(x, n);
    }
     
}

// Parse decimal numbers
double parseNumber(const std::string& line) {
    try {
        std::size_t pos = 0;
        double v = std::stod(line, &pos);
        if (pos != line.size() || !std::isfinite(v)) throw std::invalid_argument("x");
        return v;
    } catch (const std::exception&) {
        throw std::invalid_argument("Not a number");
    }
}

// Parse integer numbers
int parseInteger(const std::string& line) {
    try {
        std::size_t pos = 0;
        int v = std::stoi(line, &pos);
        if (pos != line.size()) throw std::invalid_argument("x");
        return v;
    } catch (const std::exception&) {
        throw std::invalid_argument("Not a number");
    }
}

// Parse x_end, x_start, step and N
void validateXEnd(double xStart, double xEnd) {
    if (!(xEnd >= xStart)) {
        std::ostringstream m; m << "Must be greater than or equal" << xStart;
        throw std::invalid_argument(m.str());
    }
}
void validateStep(double step) { if (!(step > 0)) throw std::invalid_argument("Must be greater than 0"); }
void validateN(int n) { if (!(n > 1)) throw std::invalid_argument("Must be greater than 1"); }