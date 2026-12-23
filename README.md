# Bank Management System in C++

A console-based Bank Management System developed in C++. The project allows users to manage client records and perform basic banking transactions.

## Features

### Client Management

| Feature | Description |
|---|---|
| Add New Clients | Add new clients to the bank system. |
| Display Clients | Display all registered clients. |
| Delete Clients | Delete existing client accounts. |
| Update Client Info | Update client information. |
| Find Clients | Search for clients using account numbers. |
| Duplicate Prevention | Prevent duplicate account numbers. |

### Banking Transactions

| Feature | Description |
|---|---|
| Deposit | Deposit money into client accounts. |
| Withdraw | Withdraw money from client accounts. |
| Total Balances | Display all clients' balances. |
| Calculate Total | Calculate the total balance of all accounts. |
| Balance Validation | Prevent withdrawals that exceed the available balance. |

## Technologies Used

| Technology | Description |
|---|---|
| C++ | Main programming language. |
| STL | Standard Template Library. |
| Vectors | Store and manage client records. |
| File Handling (`fstream`) | Read and write client data. |
| Structures (`struct`) | Organize client information. |
| Enumerations (`enum`) | Define menu options. |
| String Manipulation | Process and manage text data. |
| Functions | Organize program operations. |

## Data Storage

Client information is stored in a text file named `client.text`.

| Field | Description |
|---|---|
| Account Number | Client's account number. |
| PIN Code | Client's PIN code. |
| Client Name | Full name of the client. |
| Phone Number | Client contact number. |
| Account Balance | Current account balance. |

Records are separated using the custom delimiter:

```text
<#//# 
```

## Data Format

Each client is stored on its own line, with fields separated by `<#//#`:

```text
AccountNumber<#//#PinCode<#//#Name<#//#Phone<#//#Balance
A101<#//#1234<#//#Client One<#//#0600000001<#//#5000.000000
```

## Project Structure

```text
Bank-Management-System/
├──Bank-Management-System.cpp
├── client.text
└── README.md
```

## How to Run

### 1. Clone the repository

```bash
git clone https://github.com/Chaaliayman/Bank-Management-System.git
```

### 2. Navigate to the project directory

```bash
cd Bank-Management-System
```

### 3. Compile the project

```bash
g++ Bank.cpp -o Bank
```

### 4. Run the program

**Windows:**

```bash
Bank.exe
```

**Linux:**

```bash
./Bank
```

> **Note:** The program uses `system("cls")` and `system("pause>0")`, which are Windows-specific commands. Some console features may need adjustment to work properly on Linux.

## Main Menu

```text
================================================
                Main Menu Screen
================================================
[1] Add New Client.
[2] Show Client List.
[3] Delete Client.
[4] Update Client Info.
[5] Find Client.
[6] Transactions.
[7] Exit.
================================================
```

## Learning Objectives

This project helped me practice:

- Working with vectors and structures.
- Reading and writing data using file handling.
- Managing and searching client records.
- Implementing deposit and withdrawal operations.
- Using functions and enumerations to organize a program.
- Applying C++ fundamentals in a practical project.

## Credits & Acknowledgment

This project was developed as part of my C++ learning journey through **Programming Advices** by **Dr. Mohammed Abu-Hadhoud**.

The project is inspired by the Bank Management System project presented in the course. I practiced and applied the concepts learned throughout the course while building this project.

- **Course:** [Programming Advices](https://programmingadvices.com/)
- **Instructor:** Dr. Mohammed Abu-Hadhoud

Special thanks to Dr. Mohammed Abu-Hadhoud for his educational content and guidance.

## Author

**Aymen Chaali**

- GitHub: [@Chaaliayman](https://github.com/Chaaliayman)

---

If you find this project useful, feel free to give it a star!
