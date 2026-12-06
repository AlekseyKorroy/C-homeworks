#pragma once
#include <string>

#include "Bank_account.hpp"
#include "Errors.hpp"
#include "IdClass.hpp"
struct OperationRecord {
  enum class Kind { Deposit, Withdraw, Transfer } kind = Kind::Deposit;
  int amount = 0;
  AccountId from_id{-1};
  AccountId to_id{-1};
};
class Operation {
 public:
  virtual ~Operation() = default;
  virtual void execute() = 0;
  virtual OperationRecord to_record() const = 0;
};

class DepositOperation final : public Operation {
 public:
  DepositOperation(Bank_account& account, int amount)
      : account_(account), amount_(amount) {
    if (amount <= 0) throw InvalidAmountError("error: amount must be positive");
  }
  void execute() override { account_.deposit(amount_); }

  OperationRecord to_record() const override {
    return {OperationRecord::Kind::Deposit, amount_, account_.id(),
            AccountId(-1)};
  }

 private:
  Bank_account& account_;
  int amount_;
};

class WithdrawOperation final : public Operation {
 public:
  WithdrawOperation(Bank_account& account, const int amount)
      : account_(account), amount_(amount) {
    if (amount <= 0) throw InvalidAmountError("error: amount must be positive");
  }

  void execute() override { account_.withdraw(amount_); }

  OperationRecord to_record() const override {
    return {OperationRecord::Kind::Withdraw, amount_, account_.id(),
            AccountId(-1)};
  }

 private:
  Bank_account& account_;
  int amount_;
};

class TransferOperation final : public Operation {
 public:
  TransferOperation(Bank_account& from, Bank_account& to, const int amount)
      : from_(from), to_(to), amount_(amount) {
    if (amount <= 0) throw InvalidAmountError("error: amount must be positive");
    if (from.id() == to.id())
      throw InvalidAmountError("error: cannot transfer to same account");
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