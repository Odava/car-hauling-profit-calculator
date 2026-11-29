#include "Calculator.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <ctime>
#include <cstdio>

using namespace std;

// Constructor
Calculator::Calculator() {
    truckNumber = "";
    miles = 0;
    mpg = 0;
    dieselPrice = 0;
    driverPercentage = 0;
    tolls = 0;
    otherExpenses = 0;

    // Get today's date
    time_t now = time(nullptr);
    tm* date = localtime(&now);

    ostringstream dateStream;
    dateStream << put_time(date, "%Y-%m-%d");

    tripDate = dateStream.str();
}

// Set truck number
void Calculator::setTruckNumber(string number) {
    truckNumber = number;
}

// Add revenue for each vehicle
void Calculator::addVehicle(double revenue) {
    revenues.push_back(revenue);
}

// Set trip information
void Calculator::setMiles(double miles) {
    this->miles = miles;
}

void Calculator::setMPG(double mpg) {
    this->mpg = mpg;
}

void Calculator::setDieselPrice(double price) {
    dieselPrice = price;
}

void Calculator::setDriverPercentage(double percentage) {
    driverPercentage = percentage;
}

void Calculator::setTolls(double tolls) {
    this->tolls = tolls;
}

void Calculator::setOtherExpenses(double expenses) {
    otherExpenses = expenses;
}

// Return number of vehicles
int Calculator::getVehicleCount() const {
    return revenues.size();
}

// Calculate total revenue
double Calculator::getTotalRevenue() const {
    double total = 0;

    for (size_t i = 0; i < revenues.size(); i++) {
        total += revenues[i];
    }

    return total;
}

// Calculate revenue per mile
double Calculator::getRevenuePerMile() const {
    if (miles == 0) {
        return 0;
    }

    return getTotalRevenue() / miles;
}

// Calculate fuel expenses
double Calculator::getFuelExpense() const {
    if (mpg == 0) {
        return 0;
    }

    return (miles / mpg) * dieselPrice;
}

// Calculate driver payment
double Calculator::getDriverPayment() const {
    return getTotalRevenue() * driverPercentage / 100;
}

// Calculate total expenses
double Calculator::getTotalExpenses() const {
    return getFuelExpense() + getDriverPayment()
           + tolls + otherExpenses;
}

// Calculate estimated profit
double Calculator::getProfit() const {
    return getTotalRevenue() - getTotalExpenses();
}

// Calculate profit margin
double Calculator::getProfitMargin() const {
    if (getTotalRevenue() == 0) {
        return 0;
    }

    return getProfit() / getTotalRevenue() * 100;
}

// Display trip summary
void Calculator::printSummary() const {
    cout << fixed << setprecision(2);

    cout << "\n========================================\n";
    cout << "            TRIP SUMMARY\n";
    cout << "========================================\n";

    cout << left;

    cout << setw(25) << "Truck Number:"
         << truckNumber << endl;

    cout << setw(25) << "Trip Date:"
         << tripDate << endl;

    cout << setw(25) << "Vehicles:"
         << getVehicleCount() << endl;

    cout << setw(25) << "Total Miles:"
         << miles << endl;

    cout << setw(25) << "Truck MPG:"
         << mpg << endl;

    cout << setw(25) << "Diesel Price:"
         << "$" << dieselPrice << endl;

    cout << setw(25) << "Total Revenue:"
         << "$" << getTotalRevenue() << endl;

    cout << setw(25) << "Revenue Per Mile:"
         << "$" << getRevenuePerMile() << endl;

    cout << "\n--------------- EXPENSES ---------------\n";

    cout << setw(25) << "Fuel Expense:"
         << "$" << getFuelExpense() << endl;

    cout << setw(25) << "Driver Payment:"
         << "$" << getDriverPayment() << endl;

    cout << setw(25) << "Tolls:"
         << "$" << tolls << endl;

    cout << setw(25) << "Other Expenses:"
         << "$" << otherExpenses << endl;

    cout << setw(25) << "Total Expenses:"
         << "$" << getTotalExpenses() << endl;

    cout << "\n---------------- PROFIT ----------------\n";

    cout << setw(25) << "Estimated Profit:"
         << "$" << getProfit() << endl;

    cout << setw(25) << "Profit Margin:"
         << getProfitMargin() << "%" << endl;

    cout << "========================================\n";
}

// Export trip summary and group records by truck
void Calculator::exportCSV() const {
    string filename = "truck_summary.csv";
    string tempFilename = "truck_summary.tmp";

    vector<string> records;
    string line;

    string header =
        "Truck Number,Date,Vehicles,Miles,MPG,"
        "Diesel Price,Revenue,Revenue Per Mile,"
        "Fuel Expense,Driver Percentage,Driver Payment,"
        "Tolls,Other Expenses,Total Expenses,"
        "Profit,Profit Margin";

    // Read existing CSV records
    ifstream inputFile(filename);

    if (inputFile.is_open()) {

        // Skip the header
        getline(inputFile, line);

        // Store each existing trip
        while (getline(inputFile, line)) {
            if (!line.empty()) {
                records.push_back(line);
            }
        }

        if (inputFile.bad()) {
            cout << "Error reading CSV file." << endl;
            return;
        }

        inputFile.close();
    }

    // Create a new CSV record
    ostringstream newRecord;

    newRecord << fixed << setprecision(2)
              << truckNumber << ","
              << tripDate << ","
              << getVehicleCount() << ","
              << miles << ","
              << mpg << ","
              << dieselPrice << ","
              << getTotalRevenue() << ","
              << getRevenuePerMile() << ","
              << getFuelExpense() << ","
              << driverPercentage << ","
              << getDriverPayment() << ","
              << tolls << ","
              << otherExpenses << ","
              << getTotalExpenses() << ","
              << getProfit() << ","
              << getProfitMargin();

    // Default position is the end of the vector
    size_t insertPosition = records.size();

    // Find the last record with the same truck number
    for (size_t i = 0; i < records.size(); i++) {
        stringstream row(records[i]);
        string existingTruck;

        getline(row, existingTruck, ',');

        if (existingTruck == truckNumber) {
            insertPosition = i + 1;
        }
    }

    // Insert the new trip after the matching truck
    records.insert(
        records.begin() + insertPosition,
        newRecord.str()
    );

    // Write to a temporary file first
    ofstream outputFile(tempFilename);

    if (!outputFile.is_open()) {
        cout << "Error opening CSV file." << endl;
        return;
    }

    // Write column headers
    outputFile << header << "\n";

    // Write all trip records
    for (size_t i = 0; i < records.size(); i++) {
        outputFile << records[i] << "\n";
    }

    outputFile.close();

    if (outputFile.fail()) {
        cout << "Error saving CSV file." << endl;
        return;
    }

    // Replace the original CSV after successful writing
    if (rename(tempFilename.c_str(), filename.c_str()) != 0) {
        cout << "Error updating CSV file." << endl;
        return;
    }

    cout << "\nTrip for truck " << truckNumber
         << " saved to " << filename << endl;
}