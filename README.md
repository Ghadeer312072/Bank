# Bank Client Management System

A C++ console application for managing bank clients with file-based storage.  
This project demonstrates structured programming, file handling, and menu-driven user interaction.

## Features

### Client Management
- **Show Client List**: Display all clients stored in the system with formatted output.
- **Add New Client**: Add new clients with validation to prevent duplicate account numbers.
- **Delete Client**: Mark clients for deletion and update the file storage.
- **Update Client Info**: Modify client details such as PIN, name, phone, and balance.
- **Find Client**: Search for a client by account number and display their details.

### Transactions
- **Deposit**: Add funds to a client’s account.
- **Withdraw**: Deduct funds from a client’s account with balance validation.
- **Total Balance**: Display the balance of all clients and calculate the total across the system.

### Program Flow
- **Main Menu**: Provides access to all client management and transaction features.
- **Exit**: Ends the program gracefully.

## Data Storage

- Clients are stored in a text file (`Clients.txt`).
- Each record is saved in the format: AccountNumber#//#PinCode#//#Name#//#Phone#//#Balance
-  Deleted clients are marked and excluded when saving back to the file.

## How to Run

- Compile the program using a C++ compiler (Visual Studio).
 
