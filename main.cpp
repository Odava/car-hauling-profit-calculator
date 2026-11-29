#include <iostream>
#include <limits>
#include <cmath>
#include <string>
#include <cstdlib>
#include "Calculator.h"

using namespace std;

// Validate numerical input
double getInput(string prompt, double min, double max) {
    double value;

    while (true) {
        cout << prompt;

        if (cin >> value && isfinite(value)
            && value >= min && value <= max) {

            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );

            return value;
        }

        if (cin.eof()) {
            exit(0);
        }

        cout << "Invalid input. Please try again." << endl;

        cin.clear();
        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );
    }
}

// Validate truck number
string getTruckNumber() {
    string number;

    while (true) {
        cout << "Truck number: ";

        if (!(cin >> number)) {
            exit(0);
        }

        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );

        bool valid = true;

        // Truck number must contain only digits
        for (size_t i = 0; i < number.size(); i++) {
            if (number[i] < '0' || number[i] > '9') {
                valid = false;
                break;
            }
        }

        if (valid && !number.empty()) {
            return number;
        }

        cout << "Invalid truck number. Try again." << endl;
    }
}

int main() {
    char again;

    do {
        Calculator calculator;

        cout << "\n========================================\n";
        cout << "     CAR HAULING PROFIT CALCULATOR\n";
        cout << "========================================\n";

        // Get truck number
        calculator.setTruckNumber(getTruckNumber());

        // Get number of vehicles
        double vehicleInput;

        do {
            vehicleInput = getInput(
                "Number of vehicles (1-9): ", 1, 9
            );

            if (vehicleInput != floor(vehicleInput)) {
                cout << "Enter a whole number." << endl;
            }

        } while (vehicleInput != floor(vehicleInput));

        int vehicles = static_cast<int>(vehicleInput);

        // Get revenue for each vehicle
        for (int i = 0; i < vehicles; i++) {
            double revenue = getInput(
                "Revenue for vehicle " + to_string(i + 1)
                + ": $", 0, 100000
            );

            calculator.addVehicle(revenue);
        }

        // Get trip information
        calculator.setMiles(
            getInput("Total trip miles: ", 1, 100000)
        );

        calculator.setMPG(
            getInput("Truck MPG: ", 0.1, 30)
        );

        calculator.setDieselPrice(
            getInput("Diesel price per gallon: $", 0, 100)
        );

        calculator.setDriverPercentage(
            getInput("Driver payment percentage: ", 0, 100)
        );

        calculator.setTolls(
            getInput("Total tolls: $", 0, 100000)
        );

        calculator.setOtherExpenses(
            getInput("Other expenses: $", 0, 100000)
        );

        // Display trip summary
        calculator.printSummary();

        // Save trip to CSV
        calculator.exportCSV();

        // Ask whether to calculate another trip
        cout << "\nCalculate another trip? (y/n): ";

        if (!(cin >> again)) {
            break;
        }

        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );

    } while (again == 'y' || again == 'Y');

    cout << "\nThank you for using the calculator!" << endl;

    return 0;
}