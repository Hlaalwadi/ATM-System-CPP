# ATM System (C++)

A console-based ATM simulator built in C++ to practice file handling, structs, vectors, enums, and string parsing. A client logs in with an account number and PIN, then can withdraw, deposit, and check their balance. All changes are saved to a local text file.

## Features

* **Login:** account number + PIN, checked against the data file. Logout returns to the login screen.
* **Quick Withdraw:** one-key amounts of 50, 100, 200, 400, 600, 800, or 1000.
* **Normal Withdraw:** enter any amount, refused if it exceeds the balance.
* **Deposit:** the amount must be a multiple of 5.
* **Show Balance:** displays the current balance.
* **Persistence:** every deposit or withdrawal is written back to the file immediately.

## Menu Preview

```
======================================
		ATM menue
======================================
	[1] Quick Withdraw
	[2] Withdraw
	[3] Deposit
	[4] Show Balance
	[5]Logout
======================================
```

## Data File

Clients are stored in `MyClients.text`, one client per line, with fields separated by `#//#`:

```
A101#//#1234#//#Sara Ahmed#//#0501234567#//#1500.500000
```

Format: `AccountNumber#//#PinCode#//#Name#//#Phone#//#Balance`

Blank or malformed lines are skipped when the file is read.

## Getting Started

**Requirements:** Windows (the program uses `system("cls")` and `system("pause>0")`) and a C++ compiler such as Visual Studio 2022 or MinGW.

1. Clone the repository:
   ```
   git clone https://github.com/<your-username>/ATM-System-CPP.git
   cd ATM-System-CPP
   ```
2. Build it:
   * **Visual Studio:** create a new *Console App* project, add `ATM.cpp`, and build.
   * **Command line (MinGW):** `g++ ATM.cpp -o ATM.exe`
   * **Command line (MSVC):** `cl /EHsc ATM.cpp`
3. Make sure `MyClients.text` is in the folder the program runs from (next to `ATM.exe`, or the project folder when running from Visual Studio).
4. Run the program and log in with a sample account:

| Account | PIN  | Starting balance |
|---------|------|------------------|
| A101    | 1234 | 1500.50          |
| A102    | 4321 | 3200.00          |
| A103    | 1111 | 250.00           |

## Project Structure

```
ATM-System-CPP/
├── ATM.cpp          # the whole application
├── MyClients.text   # sample client data
├── README.md
└── .gitignore
```

## Known Limitations

* PINs are stored in plain text, so this project is for learning only.
* Windows only, because of `system("cls")` and `system("pause>0")`.
* Amounts are read into a `short`, so the maximum single transaction is 32767.
* Normal Withdraw has no "multiple of 5" rule, while Deposit does.
* The menus call each other recursively instead of using a loop.
* Non-numeric input at a prompt can cause an infinite loop.
