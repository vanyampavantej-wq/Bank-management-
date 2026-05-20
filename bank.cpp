#include <iostream>
#include <fstream>
using namespace std;

class BankAccount {
private:
    int accNo;
    char name[50];
    float balance;

public:
    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accNo;
        cout << "Enter Name: ";
        cin.ignore();
        cin.getline(name, 50);
        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void showAccount() {
        cout << "\nAccount No: " << accNo;
        cout << "\nName: " << name;
        cout << "\nBalance: " << balance << endl;
    }

    void deposit(float amount) {
        balance += amount;
        cout << "Amount Deposited Successfully\n";
    }

    void withdraw(float amount) {
        if (amount > balance)
            cout << "Insufficient Balance!\n";
        else {
            balance -= amount;
            cout << "Withdrawal Successful\n";
        }
    }

    int getAccNo() {
        return accNo;
    }
};

// Write account to file
void writeAccount() {
    BankAccount acc;
    ofstream outFile("bank.dat", ios::binary | ios::app);

    acc.createAccount();
    outFile.write((char*)&acc, sizeof(acc));
    outFile.close();

    cout << "Account Created Successfully!\n";
}

// Display account
void displayAccount(int num) {
    BankAccount acc;
    ifstream inFile("bank.dat", ios::binary);

    bool found = false;

    while (inFile.read((char*)&acc, sizeof(acc))) {
        if (acc.getAccNo() == num) {
            acc.showAccount();
            found = true;
        }
    }

    if (!found)
        cout << "Account Not Found!\n";

    inFile.close();
}

// Deposit / Withdraw
void modifyAccount(int num, int type) {
    BankAccount acc;
    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    bool found = false;

    while (file.read((char*)&acc, sizeof(acc))) {
        if (acc.getAccNo() == num) {
            acc.showAccount();

            float amt;
            cout << "\nEnter Amount: ";
            cin >> amt;

            if (type == 1)
                acc.deposit(amt);
            else
                acc.withdraw(amt);

            // Move pointer back to overwrite record
            file.seekp(-static_cast<int>(sizeof(acc)), ios::cur);
            file.write((char*)&acc, sizeof(acc));

            cout << "Record Updated!\n";
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Account Not Found!\n";

    file.close();
}

// Main
int main() {
    int choice, accNo;

    do {
        cout << "\n===== BANK MENU =====";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit";
        cout << "\n3. Withdraw";
        cout << "\n4. Balance Enquiry";
        cout << "\n5. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            writeAccount();
            break;

        case 2:
            cout << "Enter Account Number: ";
            cin >> accNo;
            modifyAccount(accNo, 1);
            break;

        case 3:
            cout << "Enter Account Number: ";
            cin >> accNo;
            modifyAccount(accNo, 2);
            break;

        case 4:
            cout << "Enter Account Number: ";
            cin >> accNo;
            displayAccount(accNo);
            break;

        case 5:
            cout << "Thank You!\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}