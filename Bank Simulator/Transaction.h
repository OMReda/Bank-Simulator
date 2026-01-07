#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <algorithm>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>


enum class TransactionType { DEPOSIT, WITHDRAWAL, TRANSFER_IN, TRANSFER_OUT };

class Transaction {
public:
  Transaction(TransactionType type, double amount,
              const std::string &description = "")
      : type(type), amount(amount), description(description) {
    std::time_t now = std::time(nullptr);
    timestamp = *std::localtime(&now);
  }

  std::string getTypeString() const {
    switch (type) {
    case TransactionType::DEPOSIT:
      return "DEPOSIT";
    case TransactionType::WITHDRAWAL:
      return "WITHDRAWAL";
    case TransactionType::TRANSFER_IN:
      return "TRANSFER IN";
    case TransactionType::TRANSFER_OUT:
      return "TRANSFER OUT";
    default:
      return "UNKNOWN";
    }
  }

  std::string getTimestampString() const {
    std::ostringstream oss;
    oss << std::put_time(&timestamp, "%Y-%m-%d %H:%M:%S");
    return oss.str();
  }

  TransactionType type;
  double amount;
  std::string description;
  std::tm timestamp;
};

#endif // TRANSACTION_H
