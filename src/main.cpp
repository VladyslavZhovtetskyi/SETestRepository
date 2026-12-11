#include <iostream>
#include <string>
#include <iomanip>
#include <stdexcept>
#include "calculator.h"

struct Params {
    double x_start = 0;
    double x_end = 0;
    double step = 0;
    int n = 0;
    bool ready = false;          // are all four values entered?
};

struct EndOfInput {};            // thrown when the input is closed (Ctrl+Z / Ctrl+D)

const int MAX_ATTEMPTS = 5;

std::string readLine() {
    std::string line;
    if (!std::getline(std::cin, line)) throw EndOfInput();
    return line;
}

// Display menu
void fillMenu() {
    std::cout << "|=========================================|" << '\n'
              << "| Expression No. 7 Calculation Program    |" << '\n'
              << "| Welcome to the expression calculator    |" << '\n'
              << "|_________________________________________|" << '\n' << '\n';

    std::cout << "|=========================================|" << '\n'
              << "| MAIN MENU                               |" << '\n'
              << "|=========================================|" << '\n'
              << "| 1 - Enter data                          |" << '\n'
              << "| 2 - Calculate                           |" << '\n'
              << "| 3 - Clear Data                          |" << '\n'
              << "| 4 - Exit                                |" << '\n'
              << "|_________________________________________|" << '\n' << '\n';
}

// gets x_start
double getXStart() {
    double value = 0;
    bool is_entered = false;
    std::cout << "| Start of the interval (e.g. 3 or -1.5): ";
    for (int attempt = 1; attempt <= MAX_ATTEMPTS && !is_entered; ++attempt) {
        try {
            value = parseNumber(readLine());
            is_entered = true;
        }
        catch (const std::invalid_argument& e) {
            if (attempt < MAX_ATTEMPTS) std::cout << "|   " << e.what() << ", try again: ";
        }
    }
    if (!is_entered) {
        value = 8;
        std::cout << "|   Auto-chosen: " << value << ". You can change it with option 1. |" << '\n';
    }
    std::cout << "| OK: start = " << value << " |" << '\n' << '\n';
    return value;
}

// get x_end
double getXEnd(double x_start) {
    double value = 0;
    bool is_entered = false;
    std::cout << "| End of the interval (greater than start, e.g. 15): ";
    for (int attempt = 1; attempt <= MAX_ATTEMPTS && !is_entered; ++attempt) {
        try {
            value = parseNumber(readLine());
            validateXEnd(x_start, value);
            is_entered = true;
        }
        catch (const std::invalid_argument& e) {
            if (attempt < MAX_ATTEMPTS) std::cout << "|   " << e.what() << ", try again: ";
        }
    }
    if (!is_entered) {
        value = x_start + 10;
        std::cout << "|   Auto-chosen: " << value << ". You can change it with option 1. |" << '\n';
    }
    std::cout << "| OK: end = " << value << " |" << '\n' << '\n';
    return value;
}

// Step
double getStep() {
    double value = 0;
    bool is_entered = false;
    std::cout << "| Step (greater than 0, e.g. 2): ";
    for (int attempt = 1; attempt <= MAX_ATTEMPTS && !is_entered; ++attempt) {
        try {
            value = parseNumber(readLine());
            validateStep(value);
            is_entered = true;
        }
        catch (const std::invalid_argument& e) {
            if (attempt < MAX_ATTEMPTS) std::cout << "|   " << e.what() << ", try again: ";
        }
    }
    if (!is_entered) {
        value = 2;
        std::cout << "|   Auto-chosen: " << value << ". You can change it with option 1. |" << '\n';
    }
    std::cout << "| OK: step = " << value << " |" << '\n' << '\n';
    return value;
}

// n
int getN() {
    int value = 0;
    bool is_entered = false;
    std::cout << "| Repetitions n (whole number greater than 1, e.g. 4): ";
    for (int attempt = 1; attempt <= MAX_ATTEMPTS && !is_entered; ++attempt) {
        try {
            value = parseInteger(readLine());
            validateN(value);
            is_entered = true;
        }
        catch (const std::invalid_argument& e) {
            if (attempt < MAX_ATTEMPTS) std::cout << "|   " << e.what() << ", try again: ";
        }
    }
    if (!is_entered) {
        value = 4;
        std::cout << "|   Auto-chosen: " << value << ". You can change it with option 1. |" << '\n';
    }
    std::cout << "| OK: n = " << value << " |" << '\n' << '\n';
    return value;
}

// Enter data
void enterData(Params& p) {
    p.ready = false;
    p.x_start = getXStart();
    p.x_end = getXEnd(p.x_start);
    p.step = getStep();
    p.n = getN();

    std::cout << "|=========================================|" << '\n'
              << "| Here is the data you entered:           |" << '\n'
              << "| Start of the interval: " << p.x_start << " |" << '\n'
              << "| End of the interval: " << p.x_end << " |" << '\n'
              << "| Step: " << p.step << " |" << '\n'
              << "| Number of repetitions: " << p.n << " |" << '\n'
              << "| Next step: choose 2 to calculate.       |" << '\n'
              << "|_________________________________________|" << '\n' << '\n';
    p.ready = true;
}

// Calculate function
void Calculate(const Params& p) {
    std::cout << "| Calculations in progress... |" << '\n' << '\n';
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "|=========================================|" << '\n'
              << "| Calculation results                     |" << '\n'
              << "|=========================================|" << '\n'
              << "|        x        |           y           |" << '\n'
              << "|_________________|_______________________|" << '\n';

    double x = p.x_start;
    while (x <= p.x_end) {
        std::cout << "| " << std::setw(15) << x << " | " << std::setw(21) << calculateY(x, p.n) << " |" << '\n';
        x = x + p.step;
    }
    std::cout << "|_________________|_______________________|" << '\n' << '\n';

    std::cout.unsetf(std::ios::floatfield);   // back to the normal number format
    std::cout << std::setprecision(6);
}

// clear data
void clearData(Params& p) {
    p.ready = false;
    std::cout << "| The entered data was cleared. |" << '\n' << '\n';
}

// choose action(1-4)
void chooseAction() {
    Params p;
    std::string choice;
    do {
        std::cout << "| 1 - Enter | 2 - Calculate | 3 - Clear | 4 - Exit |" << '\n'
                  << "| Your choice: ";
        choice = readLine();
        std::cout << '\n';

        if (choice == "1") {
            enterData(p);
        }
        else if (choice == "2") {
            if (p.ready) Calculate(p);
            else std::cout << "| No data yet. Please choose 1 and enter the data first. |" << '\n' << '\n';
        }
        else if (choice == "3") {
            clearData(p);
        }
        else if (choice != "4") {
            std::cout << "| Please type 1, 2, 3 or 4. |" << '\n' << '\n';
        }
    } while (choice != "4");
}

// main
int main() {
    fillMenu();
    try {
        chooseAction();
    }
    catch (const EndOfInput&) {
        std::cout << '\n' << "| Input ended. |" << '\n';
    }
    std::cout << "| Goodbye! |" << '\n';
    return 0;
}