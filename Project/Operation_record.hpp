#pragma once
#include "IdClass.hpp"
struct OperationRecord {
  enum class Kind { Deposit, Withdraw, Transfer } kind = Kind::Deposit;
  int amount = 0;
  AccountId from_id{-1};
  AccountId to_id{-1};
};