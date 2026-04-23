# ATM-System

A specialized C++ ATM Management System that handles client data via file streams, featuring secure login, transaction management (Deposit/Withdraw), and real-time balance updates.

                            ATM Management System (C++)

A robust, console-based ATM Management System built with C++. This project demonstrates professional software engineering practices, including File Handling, Data Serialization, and State Management. It provides a secure environment for clients to manage their accounts through a structured CLI (Command Line Interface).

🚀 Features
Secure Authentication: Multi-layered login system verifying Account Number and Pin Code from a flat-file database.

Transaction Management:

Quick Withdraw: Fast access to predefined withdrawal amounts.

Normal Withdraw: Flexible withdrawal options.

Deposit: Real-time balance updates with data persistence.

Persistent Storage: All client data is stored in Clients.txt using a custom-delmited format (/##/), ensuring data is saved even after the program exits.

Dynamic Data Processing: Efficiently handles string manipulation, trimming, and data conversion between files and memory using vector and struct.

Robust Error Handling: Validates user inputs and ensures the file stream integrity during Read/Write operations.

🛠️ Technical Stack
Language: C++

Key Concepts: \* File Streams (fstream): For persistent data storage.

Vector Containers: To manage collections of client records in memory.

Data Parsing: Advanced string splitting and trimming logic.

I/O Manipulation: Formatted console output using iomanip.

💻 How to Run the Project
Clone the Repository:

Bash

> > git clone https://github.com/YourUsername/ATM-System.git

Prepare the Data File:
Ensure you have a file named Clients.txt in the same directory as the executable. Use the following format for each line:

Plaintext

> > AccountNumber/##/PinCode/##/Name/##/Balance
> > Compile the Code:
> > Use any C++ compiler (like GCC or Visual Studio):

Bash

> > g++ -o ATM-System main.cpp
> > Execute:

Bash

> > ./ATM-System
> > 📝 Data Format Example
> > Your Clients.txt should look like this:
> > B14/##/196189/##/Osama Khatab/##/25000.000000
