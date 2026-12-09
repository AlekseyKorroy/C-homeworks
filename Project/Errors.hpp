#pragma once

#include <stdexcept>
#include <string>

class BankError : public std::runtime_error {
 public:
  explicit BankError(const std::string& msg) : std::runtime_error(msg) {}
};
class InsufficientFundsError final : public BankError {
 public:
  explicit InsufficientFundsError(const std::string& msg) : BankError(msg) {}
};
class InvalidAmountError final : public BankError {
 public:
  explicit InvalidAmountError(const std::string& msg) : BankError(msg) {}
};
class CreatingClientError final : public BankError {
 public:
  explicit CreatingClientError(const std::string& msg) : BankError(msg) {}
};
class InvalidIdRangeError final : public BankError {
 public:
  explicit InvalidIdRangeError(const std::string& msg) : BankError(msg) {}
};
class AccountNotFoundError final : public BankError {
 public:
  explicit AccountNotFoundError(const std::string& msg) : BankError(msg) {}
};
class ClientNotFoundError final : public BankError {
 public:
  explicit ClientNotFoundError(const std::string& msg) : BankError(msg) {}
};
class InvalidRateError final : public BankError {
 public:
  explicit InvalidRateError(const std::string& msg) : BankError(msg) {}
};
class EqualClientsError final : public BankError {
 public:
  explicit EqualClientsError(const std::string& msg) : BankError(msg) {}
};
