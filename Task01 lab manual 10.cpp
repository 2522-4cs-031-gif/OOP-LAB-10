#include <iostream>
#include <string>
using namespace std;

// Model
class BankAccount {
private:
    string owner;
    double balance;

public:
    BankAccount(string str, double bal) {
        owner = str;
        balance = bal;
    }

    bool deposit(double amount) {
        if (amount <= 0) {
            return false;
        }
        balance += amount;
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) {
            return false;
        }
        balance -= amount;
        return true;
    }

    string getOwner() const {
        return owner;
    }

    double getBalance() const {
        return balance;
    }
};

// View
class AccountView {
public:
    int showMenu() const {
        int choice;
        cout << "1.Deposit 2.Withdraw 3.Balance 0.Exit\nChoice: ";
        cin >> choice;
        return choice;
    }

    double askAmount() const {
        double amount;
        cout << "Enter Amount: ";
        cin >> amount;
        return amount;
    }

    void showBalance(const string& owner, double balance) const {
        cout << owner << " has Rs. " << balance << endl;
    }

    void showMessage(const string& message) const {
        cout << message << endl;
    }
};

// Controller
class AccountController {
private:
    BankAccount& model;
    AccountView& view;

    void handleDeposit() {
        double amount = view.askAmount();
        if (model.deposit(amount)) {
            view.showMessage("Deposited Rs. " + to_string(amount));
        } else {
            view.showMessage("Invalid amount");
        }
    }

    void handleWithdraw() {
        double amount = view.askAmount();
        if (model.withdraw(amount)) {
            view.showMessage("Withdrew Rs. " + to_string(amount));
        } else {
            view.showMessage("Invalid amount or not enough balance");
        }
    }

public:
    AccountController(BankAccount& b, AccountView& v) : model(b), view(v) {}

    void run() {
        int choice;
        while ((choice = view.showMenu()) != 0) {
            switch (choice) {
                case 1:
                    handleDeposit();
                    break;
                case 2:
                    handleWithdraw();
                    break;
                case 3:
                    view.showBalance(model.getOwner(), model.getBalance());
                    break;
                default:
                    view.showMessage("Invalid choice");
                    break;
            }
        }
        view.showMessage("Goodbye");
    }
};

int main() {
    BankAccount account("Rehan Ahmed", 0.0);
    AccountView view;
    AccountController controller(account, view);
    controller.run();
    return 0;
}