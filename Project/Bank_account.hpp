#pragma once
#include <random>
#include <vector>

#include "Errors.hpp"
#include "IdClass.hpp"
#include "Operation_record.hpp"
struct AccountInformation {
  AccountId id;
  int balance;
};
inline std::ostream& operator<<(std::ostream& os,
                                const AccountInformation& inf) {
  return os << "id: " << inf.id << "balance: " << inf.balance;
}
class Bank_account {
 public:
  explicit Bank_account(const AccountId& id, const int balance = 0)
      : id_(id), balance_(balance) {
    if (balance < 0)
      throw InvalidAmountError("error: negative initial balance");
  }

  AccountId id() const noexcept { return id_; }
  int balance() const noexcept { return balance_; }
  void deposit(const int sum) {
    if (sum <= 0)
      throw InvalidAmountError("error: deposit sum must be positive");
    balance_ += sum;
  }

  void withdraw(const int sum) {
    if (sum <= 0)
      throw InvalidAmountError("error: withdraw sum must be positive");
    if (sum > balance_)
      throw InsufficientFundsError("error: insufficient funds");
    balance_ -= sum;
  }
  void record_operation(const OperationRecord& record) {
    history_.push_back(record);
  }
  void accrue_interest(int rate) {
    if (rate < 0) {
      throw InvalidRateError("Rate can't be negative");
    }
    balance_ += static_cast<long long>(balance_) * rate / 100;
  }
  const std::vector<OperationRecord>& history() const { return history_; }
  AccountInformation information() const { return {id_, balance_}; }

 private:
  AccountId id_;
  int balance_;
  std::vector<OperationRecord> history_;
};
