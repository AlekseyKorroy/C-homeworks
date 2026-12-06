#pragma once

#include <memory>
#include <string>
#include <vector>
#include <algorithm>
#include "Bank_account.hpp"
#include "Operation.hpp"

class Client final {
public:
  Client(const ClientId& id, const std::string& name)
      : id_(id), name_(name) {}

  ClientId id() const noexcept { return id_; }
  const std::string& name() const noexcept { return name_; }
  void add_account(const AccountId& aid) { accounts_.push_back(aid); }
  void remove_account(const AccountId& aid) {
    accounts_.erase(std::remove(accounts_.begin(), accounts_.end(), aid),
                    accounts_.end());
  }
  const std::vector<AccountId>& accounts() const noexcept { return accounts_; }

private:
  ClientId id_;
  std::string name_;
  std::vector<AccountId> accounts_;
};