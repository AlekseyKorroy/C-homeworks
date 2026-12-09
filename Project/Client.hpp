#pragma once

#include <algorithm>
#include <memory>
#include <string>
#include <vector>

#include "IdClass.hpp"
class Client final {
 public:
  Client(const ClientId& id, std::string name)
      : id_(id), name_(std::move(name)) {}

  ClientId id() const noexcept { return id_; }
  const std::string& name() const noexcept { return name_; }
  void add_account(const AccountId& aid) { accounts_.push_back(aid); }
  void remove_account(const AccountId& aid) {
    accounts_.erase(std::remove(accounts_.begin(), accounts_.end(), aid),
                    accounts_.end());
  }
  AccountId get_account_id(int index) const {
    if (index >= static_cast<int>(accounts_.size()) || index < 0) {
      throw AccountNotFoundError("No account with index " +
                                 std::to_string(index));
    }
    return accounts_[index];
  }
  AccountId get_main_account_id() const {
    if (accounts_.empty()) throw AccountNotFoundError("client has no accounts");
    return accounts_.front();
  }
  const std::vector<AccountId>& accounts() const noexcept { return accounts_; }

 private:
  ClientId id_;
  std::string name_;
  std::vector<AccountId> accounts_;
};