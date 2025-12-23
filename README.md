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
- **Deposit**: Add funds to a client's account.
- **Withdraw**: Deduct funds from a client's account with balance validation.
- **Total Balance**: Display the balance of all clients and calculate the total across the system.

### User Management and Authentication
- **Login System**: Secure authentication with username and password verification.
- **User Management**: Add, delete, update, and list system users.
- **Permission System**: Granular access control for different banking operations.
- **Access Control**: Restrict features based on user permissions.

### Program Flow
- **Login Screen**: User authentication before accessing the system.
- **Main Menu**: Provides access to all client management and transaction features based on permissions.
- **Manage Users Menu**: Special menu for user administration (requires permission).
- **Logout**: Ends the current session and returns to login screen.

## Data Storage

- Clients are stored in a text file (`Clients.txt`).
- Users are stored in a text file (`Users.txt`).
- Client record format: `AccountNumber#//#PinCode#//#Name#//#Phone#//#Balance`
- User record format: `UserName#//#Password#//#Permissions`
- Deleted clients and users are marked and excluded when saving back to the file.

## Permission System

Permissions are managed using bitwise operations where each bit represents a specific access right:

- Bit 0: Show Client List
- Bit 1: Add New Client
- Bit 2: Delete Client
- Bit 3: Update Client
- Bit 4: Find Client
- Bit 5: Transactions
- Bit 6: Manage Users

A permission value of -1 grants full access to all features.

## How to Run

### Requirements
- C++ compiler (Visual Studio)

### Steps
1. Compile the program using a C++ compiler.
2. Ensure `Clients.txt` and `Users.txt` exist in the same directory as the executable.
3. Run the program and login with valid credentials.

### Default Admin User
If no users exist, you can manually create an admin user in `Users.txt` using this format:
```txt
# Users.txt
Admin#//#1234#//#-1
```
```
📁 Bank-System/
├── 📄 main.cpp
├── 📄 UserLib.h
├── 📄 Clients.txt
├── 📄 Users.txt
└── 📄 README.md
```
