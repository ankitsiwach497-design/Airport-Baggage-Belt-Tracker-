✈️ Airport Baggage Belt Tracker

📌 Project Overview

Airport Baggage Belt Tracker is a console-based C++ application developed using Object-Oriented Programming (OOP) concepts.

The main purpose of this project is to manage airport baggage efficiently. It allows users to check in baggage, assign bags to conveyor belts, search for baggage, collect bags, and calculate extra baggage fees.

🎯 Features

- Baggage Check-in: Register passenger baggage and generate unique tag numbers.
- Belt Assignment: Assign baggage to a selected or flight-specific conveyor belt.
- Baggage Tracking: Search baggage using tag number, passenger name, or flight and belt number.
- Baggage Collection: Mark baggage as collected and update belt capacity.
- Fee Calculation: Calculate extra baggage charges based on weight, fragile status, and international flight status.
- Belt Management: Display the current usage and capacity of each belt.
- Baggage Records: Display all registered baggage details.

🛠️ Technologies Used

- Programming Language: C++
- Header Files: iostream, iomanip, string, vector
- Concepts: Object-Oriented Programming (OOP)
- Standard: C++17

🧠 OOP Concepts Used

1. Classes and Objects

Four classes are used:

- "Baggage" – Stores baggage details.
- "Flight" – Stores flight information and assigned belt.
- "Belt" – Manages conveyor belt capacity.
- "BaggageTracker" – Manages the complete baggage tracking system.

2. Encapsulation

Data and functions are grouped inside classes. The BaggageTracker class keeps its internal data private and provides public functions to manage it.

3. Constructors

Constructors initialize baggage details when a new baggage object is created.

4. Function Overloading

The project uses function overloading in three functions:

- "loadOnBelt()" – Loads baggage using a tag, tag with belt number, or flight number.
- "find()" – Searches baggage using a tag, passenger name, or flight and belt.
- "fee()" – Calculates fees with different combinations of weight and additional conditions.

5. Abstraction

Users can perform baggage operations through simple functions without handling the internal implementation.

6. Pointers

Pointers are used to access and update specific baggage records.

7. STL Vector

Vectors are used to store baggage, flight, and belt information dynamically.

⚙️ System Configuration

Parameter| Value
Number of Belts| 3
Capacity per Belt| 3 Bags
Starting Tag Number| 1001
Free Baggage Limit| 20 kg
Extra Weight Charge| ₹8 per kg
Fragile Charge| ₹10
International Fee Multiplier| 1.5x

💰 Baggage Fee Calculation

- Up to 20 kg: No extra charge.
- Above 20 kg: ₹8 per extra kg.
- Fragile baggage: Additional ₹10.
- International flight: Total fee is multiplied by 1.5.

Example:

If baggage weight is 25 kg and it is fragile:

Extra weight = 25 - 20 = 5 kg

Extra charge = 5 × ₹8 = ₹40

Fragile charge = ₹10

Total = ₹50

For an international flight, the total becomes ₹75.

▶️ How to Run the Project

Step 1: Download or Clone the Repository

git clone <repository-url>

Step 2: Open the Project Folder

cd airport-baggage-tracker

Step 3: Compile the Program

g++ -std=c++17 -o bt baggage_tracker_short.cpp

Step 4: Run the Program

Windows:

bt.exe

Linux / macOS:

./bt

📋 Menu Options

The application provides the following menu:

1. Check-in
2. Load Bag
3. Find Bag
4. Collect
5. Fee
6. Show All Bags
7. Show Belts
8. Exit

🚀 Future Improvements

- Add a graphical user interface (GUI).
- Connect the project to a database.
- Add passenger login and authentication.
- Generate digital baggage receipts.
- Add real-time baggage tracking.

👨‍💻 Conclusion

The Airport Baggage Belt Tracker demonstrates how C++ and Object-Oriented Programming concepts can be used to develop a simple baggage management system.

This project helped in understanding classes, objects, encapsulation, constructors, function overloading, pointers, and STL vectors through a practical application.

---

Project Type: C++ OOP Lab Project
Language: C++
Standard: C++17
