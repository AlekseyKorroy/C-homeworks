#pragma once
#include <iostream>

#include "IdClass.hpp"
struct OperationRecord {
  enum class Kind { Deposit, Withdraw, Transfer } kind = Kind::Deposit;
  int amount = 0;
  AccountId from_id{-1};
  AccountId to_id{-1};
};
inline std::ostream& operator<<(std::ostream& os, OperationRecord::Kind k) {
  switch (k) {
    case OperationRecord::Kind::Deposit:
      return os << "Deposit";
    case OperationRecord::Kind::Withdraw:
      return os << "Withdraw";
    case OperationRecord::Kind::Transfer:
      return os << "Transfer";
  }
  return os << "Unknown";
}

inline std::ostream& operator<<(std::ostream& os, const OperationRecord& r) {
  os << r.kind << ' ' << r.amount << ' ' << r.from_id;
  if (r.kind == OperationRecord::Kind::Transfer) os << ' ' << r.to_id;
  return os;
}