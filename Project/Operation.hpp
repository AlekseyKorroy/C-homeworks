#pragma once
#include <string>

#include "Bank_account.hpp"
#include "Errors.hpp"
#include "IdClass.hpp"
#include "Operation_record.hpp"

class Operation {
 public:
  virtual ~Operation() = default;
  virtual void execute() = 0;
  virtual OperationRecord to_record() const = 0;
};

// class DepositOperation final : public Operation {
//  public:
//   DepositOperation(Bank_account& account, int amount)
//       : account_(account), amount_(amount) {
//     if (amount <= 0) throw InvalidAmountError("amount must be positive");
//   }
//   void execute() override { account_.deposit(amount_); }
//
//   OperationRecord to_record() const override {
//     return {OperationRecord::Kind::Deposit, amount_, account_.id(),
//             AccountId(-1)};
//   }
//
//  private:
//   Bank_account& account_;
//   int amount_;
// };
// class WithdrawOperation final : public Operation {
//  public:
//   WithdrawOperation(Bank_account& account, const int amount)
//       : account_(account), amount_(amount) {
//     if (amount <= 0) throw InvalidAmountError("amount must be positive");
//   }
//
//   void execute() override { account_.withdraw(amount_); }
//
//   OperationRecord to_record() const override {
//     return {OperationRecord::Kind::Withdraw, amount_, account_.id(),
//             AccountId(-1)};
//   }
//
//  private:
//   Bank_account& account_;
//   int amount_;
// };
template <bool type>
class SingleOperation final : public Operation {
 public:
  SingleOperation(Bank_account& account, const int amount)
      : account_(account), amount_(amount) {
    if (amount <= 0) throw InvalidAmountError("amount must be positive");
  }

  void execute() override {
    if constexpr (type) {
      account_.deposit(amount_);
    } else {
      account_.withdraw(amount_);
    }
  }
  OperationRecord to_record() const override {
    if constexpr (type) {
      return {OperationRecord::Kind::Deposit, amount_, account_.id(),
              AccountId(-1)};
    } else {
      return {OperationRecord::Kind::Withdraw, amount_, account_.id(),
              AccountId(-1)};
    }
  }

 private:
  Bank_account& account_;
  int amount_;
};
using DepositOperation = SingleOperation<true>;
using WithdrawOperation = SingleOperation<false>;
class TransferOperation final : public Operation {
 public:
  TransferOperation(Bank_account& from, Bank_account& to, int amount)
      : from_(from), to_(to), amount_(amount) {
    if (amount <= 0) throw InvalidAmountError("amount must be positive");
    if (from.id() == to.id())
      throw InvalidAmountError("cannot transfer to same account");
  }

  void execute() override {
    from_.withdraw(amount_);
    to_.deposit(amount_);
  }

  OperationRecord to_record() const override {
    return {OperationRecord::Kind::Transfer, amount_, from_.id(), to_.id()};
  }

 private:
  Bank_account& from_;
  Bank_account& to_;
  int amount_;
};