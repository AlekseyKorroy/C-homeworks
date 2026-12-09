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
  AccountId get_account_id(int index) const {
    if (index>=accounts_.size()||index<0) {
      throw AccountNotFoundError("No account with index " + std::to_string(index));
    }
    return accounts_[index];
  }
  const std::vector<AccountId>& accounts() const noexcept { return accounts_; }
private:
  ClientId id_;
  std::string name_;
  std::vector<AccountId> accounts_;
};