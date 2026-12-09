#pragma once
#include <string>

#include "Bank_account.hpp"
#include "IdClass.hpp"
#include "Operation_record.hpp"
class Outputer {
 public:
  static void client_added(const std::string& name);
  static void account_opened(const std::string& name, AccountId aid);
  static AccountId choose_account(
      const std::string& name, const std::vector<AccountInformation>& vector);
  static void operation_made();
  static void output_history(const std::vector<OperationRecord>& vector);
  static std::pair<AccountId, AccountId> choose_two_accounts(
      const std::string& name, const std::vector<AccountInformation>& vector);
};