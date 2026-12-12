#pragma once
#include "Bank.hpp"
#include "Errors.hpp"
#include "IdClass.hpp"
#include "Outputer.hpp"
class UI {
 private:
  Bank bank;

 public:
  UI() : bank() {}
  void add_client(const std::string& name, int initial) {
    bank.create_client(name, initial);
    Outputer::client_added(name);
  }
  void open_account(const std::string& name, int initial) {
    AccountId aid = bank.open_account(name, initial);
    Outputer::account_opened(name, aid);
  }
  void deposit_money(const std::string& from, int amount) {
    single_operation_money<true>(from, amount);
  }
  void withdraw_money(const std::string& from, int amount) {
    single_operation_money<false>(from, amount);
  }
  // void deposit_money(const std::string& from, int amount) {
  //   std::vector<AccountInformation> accounts =
  //       bank.get_accounts_information(from);
  //   AccountId from_id = Outputer::choose_account(from, accounts);
  //   bank.deposit(from_id, amount);
  //   Outputer::operation_made();
  // }
  // void withdraw_money(const std::string& from, int amount) {
  //   std::vector<AccountInformation> accounts =
  //       bank.get_accounts_information(from);
  //   AccountId from_id = Outputer::choose_account(from, accounts);
  //   bank.withdraw(from_id, amount);
  //   Outputer::operation_made();
  // }
  void accrue_interest(const std::string& name, int rate) {
    std::vector<AccountInformation> accounts =
        bank.get_accounts_information(name);
    AccountId id = Outputer::choose_account(name, accounts);
    bank.accrue_interest(id, rate);
  }
  void transfer_to_other(const std::string& from, const std::string& to,
                         int amount) {
    if (from == to) {
      throw EqualClientsError(
          "transfer between own accounts is another function");
    }
    AccountId to_id = bank.get_main_account_id(to);
    std::vector<AccountInformation> accounts =
        bank.get_accounts_information(from);
    AccountId from_id = Outputer::choose_account(from, accounts);
    bank.transfer(from_id, to_id, amount);
    Outputer::operation_made();
  }
  void transfer_between_own(const std::string& name, int amount) {
    std::vector<AccountInformation> accounts =
        bank.get_accounts_information(name);
    std::pair<AccountId, AccountId> ids =
        Outputer::choose_two_accounts(name, accounts);
    bank.transfer(ids.first, ids.second, amount);
    Outputer::operation_made();
  }
  void get_client_history(const std::string& name) const {
    Outputer::output_history(bank.get_client_history(name));
  }
  void get_client_information(const std::string& name) const {
    std::vector<AccountInformation> accounts =
        bank.get_accounts_information(name);
    int balance = bank.get_client_balance(name);
    Outputer::output_client_information(name, balance, accounts);
  }
  void get_client_balance(const std::string& name) const {
    int balance = bank.get_client_balance(name);
    Outputer::output_client_balance(name, balance);
  }

 private:
  template <bool type>
  void single_operation_money(const std::string& from, int amount) {
    std::vector<AccountInformation> accounts =
        bank.get_accounts_information(from);
    AccountId from_id = Outputer::choose_account(from, accounts);
    if constexpr (type) {
      bank.deposit(from_id, amount);
    } else {
      bank.withdraw(from_id, amount);
    }
    Outputer::operation_made();
  }
};