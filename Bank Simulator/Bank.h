#ifndef BANK_H
#define BANK_H

#include "Account.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

class Bank {
public:
  Bank() : nextId(1001) {}

  int createAccount(const std::string &name, int age, const std::string &pin,
                    double initialDeposit = 0.0) {
    int id = nextId++;
    Account newAcc(id, name, age, pin, initialDeposit);
    if (initialDeposit > 0) {
      newAcc.addTransaction(TransactionType::DEPOSIT, initialDeposit,
                            "Initial Deposit");
    }
    accounts[id] = newAcc;
    return id;
  }

  Account *getAccount(int id) {
    if (accounts.find(id) != accounts.end()) {
      return &accounts[id];
    }
    return nullptr;
  }

  Account *authenticate(int id, const std::string &pin) {
    Account *acc = getAccount(id);
    if (acc && acc->authenticate(pin)) {
      return acc;
    }
    return nullptr;
  }

  bool transfer(int fromId, int toId, double amount) {
    Account *from = getAccount(fromId);
    Account *to = getAccount(toId);

    if (from && to && from->getBalance() >= amount) {
      from->setBalance(from->getBalance() - amount);
      to->setBalance(to->getBalance() + amount);

      from->addTransaction(TransactionType::TRANSFER_OUT, amount,
                           "To User #" + std::to_string(toId));
      to->addTransaction(TransactionType::TRANSFER_IN, amount,
                         "From User #" + std::to_string(fromId));
      return true;
    }
    return false;
  }

  std::map<int, Account> &getAllAccounts() { return accounts; }

  void saveData(const std::string &filename) {
    std::ofstream outFile(filename);
    if (!outFile)
      return;

    for (auto const &[id, acc] : accounts) {
      outFile << acc.getId() << "," << acc.getName() << "," << acc.getAge()
              << "," << acc.getPin() << "," << acc.getBalance() << "\n";

      // Save Transactions
      std::string transFile = "trans_" + std::to_string(id) + ".csv";
      std::ofstream tFile(transFile);
      for (auto const &t : acc.getTransactions()) {
        tFile << (int)t.type << "," << t.amount << "," << t.description << ","
              << t.getTimestampString() << "\n";
      }
    }
  }

  void loadData(const std::string &filename) {
    std::ifstream inFile(filename);
    if (!inFile)
      return;

    std::string line;
    while (std::getline(inFile, line)) {
      std::stringstream ss(line);
      std::string idStr, name, ageStr, pin, balStr;
      std::getline(ss, idStr, ',');
      std::getline(ss, name, ',');
      std::getline(ss, ageStr, ',');
      std::getline(ss, pin, ',');
      std::getline(ss, balStr, ',');

      int id = std::stoi(idStr);
      int age = std::stoi(ageStr);
      double bal = std::stod(balStr);

      Account acc(id, name, age, pin, bal);

      // Load Transactions
      std::string transFile = "trans_" + idStr + ".csv";
      std::ifstream tFile(transFile);
      if (tFile) {
        std::string tLine;
        while (std::getline(tFile, tLine)) {
          std::stringstream tss(tLine);
          std::string typeStr, amtStr, desc, ts;
          std::getline(tss, typeStr, ',');
          std::getline(tss, amtStr, ',');
          std::getline(tss, desc, ',');
          std::getline(tss, ts, ',');

          Transaction t((TransactionType)std::stoi(typeStr), std::stod(amtStr),
                        desc);
          // Mocking timestamp parse for simplicity in demo
          acc.addTransaction(t.type, t.amount, t.description);
        }
      }

      accounts[id] = acc;
      if (id >= nextId)
        nextId = id + 1;
    }
  }

private:
  std::map<int, Account> accounts;
  int nextId;
};

#endif // BANK_H
