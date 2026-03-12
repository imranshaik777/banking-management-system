#include <iostream>
#include <fstream>
using namespace std;

class Account {
public:
    int accNo;
    char name[50];
    double balance;

    void createAccount() {
        cout<<"Enter Account Number: ";
        cin>>accNo;

        cout<<"Enter Name: ";
        cin>>name;

        cout<<"Enter Initial Balance: ";
        cin>>balance;
    }

    void display() {
        cout<<"\nAccount Number: "<<accNo;
        cout<<"\nName: "<<name;
        cout<<"\nBalance: "<<balance<<endl;
    }

    void deposit(double amt) {
        balance += amt;
    }

    void withdraw(double amt) {
        if(amt <= balance)
            balance -= amt;
        else
            cout<<"Insufficient Balance\n";
    }
};

void createAccount() {
    Account acc;
    ofstream file("bank.dat", ios::binary | ios::app);

    acc.createAccount();
    file.write((char*)&acc, sizeof(acc));

    file.close();
    cout<<"Account Created Successfully\n";
}

void displayAll() {
    Account acc;
    ifstream file("bank.dat", ios::binary);

    while(file.read((char*)&acc, sizeof(acc))) {
        acc.display();
    }

    file.close();
}

void depositMoney() {
    int accNo;
    double amt;
    Account acc;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    cout<<"Enter Account Number: ";
    cin>>accNo;

    cout<<"Enter Amount to Deposit: ";
    cin>>amt;

    while(file.read((char*)&acc, sizeof(acc))) {

        if(acc.accNo == accNo) {

            acc.deposit(amt);

            file.seekp(-sizeof(acc), ios::cur);
            file.write((char*)&acc, sizeof(acc));

            cout<<"Deposit Successful\n";
            break;
        }
    }

    file.close();
}

void withdrawMoney() {
    int accNo;
    double amt;
    Account acc;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    cout<<"Enter Account Number: ";
    cin>>accNo;

    cout<<"Enter Amount to Withdraw: ";
    cin>>amt;

    while(file.read((char*)&acc, sizeof(acc))) {

        if(acc.accNo == accNo) {

            acc.withdraw(amt);

            file.seekp(-sizeof(acc), ios::cur);
            file.write((char*)&acc, sizeof(acc));

            cout<<"Withdrawal Process Completed\n";
            break;
        }
    }

    file.close();
}

int main() {

    int choice;

    while(true) {

        cout<<"\n---- Banking System ----\n";
        cout<<"1 Create Account\n";
        cout<<"2 Display Accounts\n";
        cout<<"3 Deposit\n";
        cout<<"4 Withdraw\n";
        cout<<"5 Exit\n";

        cout<<"Enter Choice: ";
        cin>>choice;

        switch(choice) {

            case 1:
                createAccount();
                break;

            case 2:
                displayAll();
                break;

            case 3:
                depositMoney();
                break;

            case 4:
                withdrawMoney();
                break;

            case 5:
                return 0;

            default:
                cout<<"Invalid Choice\n";
        }
    }
}