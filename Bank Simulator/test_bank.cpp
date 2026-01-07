#include "Bank.h"
#include <cassert>
#include <iostream>


void testAccountCreation() {
  Bank bank;
  bank.createAccount("Test User", 25, "1234", 1000.0);
  Account *acc = bank.getAccount(1001);
  assert(acc != nullptr);
  assert(acc->getName() == "Test User");
  assert(acc->getBalance() == 1000.0);
  std::cout << "testAccountCreation passed!" << std::endl;
}

void testTransaction() {
  Account acc(1, "User", 20, "1234", 500.0);
  acc.deposit(200.0);
  assert(acc.getBalance() == 700.0);
  bool success = acc.withdraw(300.0);
  assert(success == true);
  assert(acc.getBalance() == 400.0);
  success = acc.withdraw(500.0);
  assert(success == false);
  assert(acc.getBalance() == 400.0);
  std::cout << "testTransaction passed!" << std::endl;
}

void testTransfer() {
  Bank bank;
  bank.createAccount("User A", 30, "1111", 500.0);
  bank.createAccount("User B", 30, "2222", 200.0);

  bool success = bank.transfer(1001, 1002, 300.0);
  assert(success == true);
  assert(bank.getAccount(1001)->getBalance() == 200.0);
  assert(bank.getAccount(1002)->getBalance() == 500.0);

  success = bank.transfer(1001, 1002, 300.0);
  assert(success == false);
  std::cout << "testTransfer passed!" << std::endl;
}

int main() {
  testAccountCreation();
  testTransaction();
  testTransfer();
  std::cout << "All banking logic tests passed!" << std::endl;
  return 0;
}
