#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <vector>
#include <string>

using namespace std;

class Calculator {
private:
    string truckNumber;
    string tripDate;
    vector<double> revenues;

    double miles;
    double mpg;
    double dieselPrice;
    double driverPercentage;
    double tolls;
    double otherExpenses;

public:
    Calculator();

    void setTruckNumber(string number);
    void addVehicle(double revenue);
    void setMiles(double miles);
    void setMPG(double mpg);
    void setDieselPrice(double price);
    void setDriverPercentage(double percentage);
    void setTolls(double tolls);
    void setOtherExpenses(double expenses);

    int getVehicleCount() const;
    double getTotalRevenue() const;
    double getRevenuePerMile() const;
    double getFuelExpense() const;
    double getDriverPayment() const;
    double getTotalExpenses() const;
    double getProfit() const;
    double getProfitMargin() const;

    void printSummary() const;
    void exportCSV() const;
};

#endif