# Car Hauling Profit Calculator

## Overview

This is a C++ program that calculates the estimated profit of a car hauling trip. The user enters the truck number, revenue for each vehicle, total mileage, truck MPG, fuel price, driver payment, and other expenses.

I decided to make this project because I work in the car hauling industry. Calculating expenses and profit manually can take time, especially when managing multiple trucks. This program makes those calculations easier and faster.

## Features

- Supports multiple trucks.
- Supports up to 9 vehicles per trip.
- Calculates total revenue and revenue per mile.
- Calculates fuel expenses and driver payment.
- Calculates total expenses, profit, and profit margin.
- Checks for invalid user input.
- Automatically records the date.
- Automatically saves trip summaries to a CSV file.
- Groups trip records by truck number.
- Keeps previous trip records.

## How It Works

The program asks the user to enter information about a truck and its trip. It stores the revenue of each vehicle in a vector and uses different functions to calculate expenses and profit.

Once all the information is entered, the program displays a trip summary and saves the results to a CSV file.

The program is separated into three main files:

- `main.cpp` — Handles user input.
- `Calculator.h` — Defines the Calculator class.
- `Calculator.cpp` — Handles calculations, displays results, and manages CSV records.

## How to Run

Compile and run the program using:

```bash
make run
```

## CSV Export

After each completed trip, the program automatically saves the results to `truck_summary.csv`.

Instead of adding every new trip to the bottom of the file, the program groups trips by truck number. This makes it easier to track the revenue, expenses, and profit of each truck.

Previous records are preserved even after closing the program. The CSV file can be opened using Microsoft Excel or Google Sheets.

## Screenshot
<img width="372" height="594" alt="Screenshot 2026-11-29 at 2 02 51 PM" src="https://github.com/user-attachments/assets/59192ddc-af7e-4367-a219-5befdf0c6d46" />
<img width="1071" height="93" alt="Screenshot 2026-11-29 at 2 03 59 PM" src="https://github.com/user-attachments/assets/103df051-b111-44de-837e-141ef429ba80" />

## Video Demonstration

[Watch the Car Hauling Profit Calculator Demo](https://drive.google.com/file/d/137s8F8LZuff06dzLVrRNZJNHzIngZXuN/view?usp=sharing)



## What I Learned

Through this project, I practiced using classes, vectors, loops, functions, input validation, string manipulation, and file handling in C++.

I also learned how to read existing data from a file, search for matching truck numbers, and insert new records into the correct position.

This project helped me apply programming concepts from my computer science courses to a real-world problem related to my work.

## Future Improvements

- Add a graphical user interface.
- Add pickup and delivery locations.
- Calculate weekly and monthly profit for each truck.
- Compare profitability between different trucks.
- Add maintenance, insurance, and truck payments.
- Add an option to edit or delete previous trip records.

## Tools Used

- C++
- Object-Oriented Programming
- STL Vector
- File Streams
- String Streams
- Makefile
- VS Code


