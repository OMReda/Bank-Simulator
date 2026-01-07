#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "Bank.h"
#include "UIManager.h"

#include <windows.h>

void userMenu(Bank &bank, Account *user);
void adminMenu(Bank &bank);
void mainMenu();

Bank bank;
const std::string ADMIN_PIN = "admin123";

void mainMenu() {
  while (true) {
    UIManager::printHeader("C++ Bank Management Simulator");
    std::cout << "  1. Login (User)\n";
    std::cout << "  2. Register (New User)\n";
    std::cout << "  3. Admin Access\n";
    std::cout << "  4. Exit\n\n";
    std::cout << "  Select an option: ";

    int choice;
    if (!(std::cin >> choice)) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      continue;
    }

    if (choice == 1) {
      int id;
      std::string pin;
      std::cout << "  Enter Account ID (Numeric): ";
      if (!(std::cin >> id)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << UIManager::RED << "  [ERROR] ID must be numeric!"
                  << UIManager::RESET << std::endl;
        UIManager::pause();
        continue;
      }
      std::cout << "  Enter PIN: ";
      std::cin >> pin;

      UIManager::loadingAnimation("Authenticating");
      Account *user = bank.authenticate(id, pin);
      if (user) {
        UIManager::playSound(true);
        userMenu(bank, user);
      } else {
        UIManager::playSound(false);
        std::cout << UIManager::RED << "  Invalid ID or PIN!"
                  << UIManager::RESET << std::endl;
        UIManager::pause();
      }
    } else if (choice == 2) {
      std::string name, pin;
      int age;
      double deposit;
      std::cout << "  Full Name: ";
      std::cin.ignore();
      std::getline(std::cin, name);
      std::cout << "  Age: ";
      if (!(std::cin >> age)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << UIManager::RED << "  [ERROR] Age must be numeric!"
                  << UIManager::RESET << std::endl;
        UIManager::pause();
        continue;
      }
      std::cout << "  Set PIN: ";
      std::cin >> pin;
      std::cout << "  Initial Deposit: ";
      if (!(std::cin >> deposit)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << UIManager::RED << "  [ERROR] Amount must be numeric!"
                  << UIManager::RESET << std::endl;
        UIManager::pause();
        continue;
      }

      UIManager::loadingAnimation("Creating Account");
      int newId = bank.createAccount(name, age, pin, deposit);

      UIManager::playSound(true);
      std::cout << UIManager::GREEN << "\n  [SUCCESS] Account Created!"
                << UIManager::RESET << std::endl;
      std::cout << UIManager::BOLD << UIManager::WHITE
                << "  YOUR LOGIN ID IS: " << UIManager::YELLOW << newId
                << UIManager::RESET << std::endl;
      std::cout << UIManager::CYAN
                << "  (Please save this ID, you need it to login!)"
                << UIManager::RESET << std::endl;
      UIManager::pause();
    } else if (choice == 3) {
      std::string pin;
      std::cout << "  Enter Admin PIN: ";
      std::cin >> pin;
      if (pin == ADMIN_PIN) {
        adminMenu(bank);
      } else {
        UIManager::playSound(false);
        std::cout << UIManager::RED << "  Unauthorized!" << UIManager::RESET
                  << std::endl;
        UIManager::pause();
      }
    } else if (choice == 4) {
      bank.saveData("bank_data.csv");
      UIManager::loadingAnimation("Saving & Exiting");
      break;
    }
  }
}

void userMenu(Bank &bank, Account *user) {
  while (true) {
    UIManager::printHeader("USER DASHBOARD - " + user->getName());

    // Prepare stats
    double totalDep = 0, totalWith = 0;
    for (const auto &t : user->getTransactions()) {
      if (t.type == TransactionType::DEPOSIT ||
          t.type == TransactionType::TRANSFER_IN)
        totalDep += t.amount;
      if (t.type == TransactionType::WITHDRAWAL ||
          t.type == TransactionType::TRANSFER_OUT)
        totalWith += t.amount;
    }

    // Calculate real history for graph
    std::vector<double> history;
    double currentBal = user->getBalance();
    history.push_back(currentBal);

    // Reverse play to get previous states
    auto trans = user->getTransactions();
    for (auto it = trans.rbegin(); it != trans.rend() && history.size() < 15;
         ++it) {
      if (it->type == TransactionType::DEPOSIT ||
          it->type == TransactionType::TRANSFER_IN) {
        currentBal -= it->amount;
      } else {
        currentBal += it->amount;
      }
      history.insert(history.begin(), currentBal);
    }

    UIManager::printDashboard(user->getBalance(), totalDep, totalWith,
                              user->getTransactions().size());
    UIManager::drawGraph(history);

    std::cout << "  1. Deposit Funds\n";
    std::cout << "  2. Withdraw Funds\n";
    std::cout << "  3. Transfer Funds\n";
    std::cout << "  4. Transaction History\n";
    std::cout << "  5. Logout\n\n";
    std::cout << "  Action: ";

    int choice;
    std::cin >> choice;

    if (choice == 1) {
      double amt;
      std::cout << "  Amount: ";
      std::cin >> amt;
      user->deposit(amt);
      UIManager::playSound(true);
    } else if (choice == 2) {
      double amt;
      std::cout << "  Amount: ";
      std::cin >> amt;
      if (user->withdraw(amt)) {
        UIManager::playSound(true);
      } else {
        UIManager::playSound(false);
        std::cout << UIManager::RED << "  Insufficient Funds!"
                  << UIManager::RESET << std::endl;
        UIManager::pause();
      }
    } else if (choice == 3) {
      int toId;
      double amt;
      std::cout << "  Target ID: ";
      std::cin >> toId;
      std::cout << "  Amount: ";
      std::cin >> amt;
      if (bank.transfer(user->getId(), toId, amt)) {
        UIManager::playSound(true);
      } else {
        UIManager::playSound(false);
        std::cout << UIManager::RED << "  Transfer Failed!" << UIManager::RESET
                  << std::endl;
        UIManager::pause();
      }
    } else if (choice == 4) {
      UIManager::printHeader("TRANSACTION HISTORY");
      std::cout << std::left << std::setw(20) << "Timestamp" << std::setw(15)
                << "Type" << std::setw(10) << "Amount" << "Description"
                << std::endl;
      std::cout << "----------------------------------------------------------"
                << std::endl;
      for (const auto &t : user->getTransactions()) {
        std::cout << std::left << std::setw(20) << t.getTimestampString()
                  << (t.amount > 0 && (t.type == TransactionType::DEPOSIT ||
                                       t.type == TransactionType::TRANSFER_IN)
                          ? UIManager::GREEN
                          : UIManager::RED)
                  << std::setw(15) << t.getTypeString() << UIManager::RESET
                  << std::setw(10) << t.amount << t.description << std::endl;
      }
      UIManager::pause();
    } else if (choice == 5) {
      break;
    }
  }
}

void adminMenu(Bank &bank) {
  while (true) {
    UIManager::printHeader("ADMIN CONTROL PANEL");
    std::cout << std::left << std::setw(10) << "ID" << std::setw(20) << "Name"
              << std::setw(15) << "Balance" << std::endl;
    std::cout << "-----------------------------------------------" << std::endl;
    for (auto &[id, acc] : bank.getAllAccounts()) {
      std::cout << std::left << std::setw(10) << id << std::setw(20)
                << acc.getName() << "$" << std::setw(14) << acc.getBalance()
                << std::endl;
    }
    std::cout << "\n  1. Search User\n";
    std::cout << "  2. Global Stats\n";
    std::cout << "  3. Logout\n\n";
    std::cout << "  Action: ";

    int choice;
    std::cin >> choice;
    if (choice == 3)
      break;
    else if (choice == 2) {
      double total = 0;
      for (auto &[id, acc] : bank.getAllAccounts())
        total += acc.getBalance();
      std::cout << "\n  Total Bank Assets: " << UIManager::GREEN << "$" << total
                << UIManager::RESET << std::endl;
      std::cout << "  Total Users: " << bank.getAllAccounts().size()
                << std::endl;
      UIManager::pause();
    }
  }
}

int main() {
  // Enable ANSI colors and UTF-8 in Windows CMD
  HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
  DWORD dwMode = 0;
  GetConsoleMode(hOut, &dwMode);
  dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
  SetConsoleMode(hOut, dwMode);
  SetConsoleOutputCP(CP_UTF8);

  // Set console title
  SetConsoleTitleA("C++ Bank Management Simulator");

  bank.loadData("bank_data.csv");
  mainMenu();
  return 0;
}
