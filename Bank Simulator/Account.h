#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <vector>
#include "Transaction.h"

class Account {
public:
    Account() = default;
    Account(int id, const std::string& name, int age, const std::string& pin, double balance = 0.0)
        : id(id), name(name), age(age), pin(pin), balance(balance) {}

    void addTransaction(TransactionType type, double amount, const std::string& description = "") {
        transactions.emplace_back(type, amount, description);
    }

    int getId() const { return id; }
    std::string getName() const { return name; }
    int getAge() const { return age; }
    std::string getPin() const { return pin; }
    double getBalance() const { return balance; }
    const std::vector<Transaction>& getTransactions() const { return transactions; }

    void setBalance(double b) { balance = b; }
    void deposit(double amount) {
        balance += amount;
        addTransaction(TransactionType::DEPOSIT, amount, "Direct Deposit");
    }

    bool withdraw(double amount) {
        if (amount <= balance) {
            balance -= amount;
            addTransaction(TransactionType::WITHDRAWAL, amount, "Cash Withdrawal");
            return true;
        }
        return false;
    }

    bool authenticate(const std::string& inputPin) const {
        return pin == inputPin;
    }

private:
    int id;
    std::string name;
    int age;
    std::string pin;
    double balance;
    std::vector<Transaction> transactions;
};

#endif // ACCOUNT_H
