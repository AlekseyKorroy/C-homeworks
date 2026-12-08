#pragma once
#include <random>

#include "Errors.hpp"
#include "IdClass.hpp"
#include "Operation_record.hpp"
class Bank_account {
 public:
  explicit Bank_account(const AccountId& id, const int balance = 0) : id_(id), balance_(balance) {
    if (balance < 0) throw InvalidAmountError("error: negative initial balance");
  }

  AccountId id() const noexcept { return id_; }
  int balance() const noexcept { return balance_; }
  void deposit(const int sum) {
    if (sum <= 0) throw InvalidAmountError("error: deposit sum must be positive");
    balance_ += sum;
  }

  void withdraw(const int sum) {
    if (sum <= 0) throw InvalidAmountError("error: withdraw sum must be positive");
    if (sum > balance_) throw InsufficientFundsError("error: insufficient funds");
    balance_ -= sum;
  }
  void record_operation(const OperationRecord& record) {
    history.push_back(record);
  }
  void accrue_interest(int rate) {
    if (rate<0) {
      throw InvalidIdRangeError("Rate can't be negative");
    }
    balance_+=balance_*rate/100;
  }
 private:
  AccountId id_;
  int balance_;
  std::vector<OperationRecord> history;
};