#pragma once
#include "Bank.hpp"
#include "Outputer.hpp"
#include "IdClass.hpp"
class UI {
private:
  Bank bank;
public:
  UI(): bank(){}
  void add_client(const std::string& name, int initial) {
    bank.create_client(name, initial);
    Outputer::client_added(name);
  }
  void open_account(const std::string& name, int initial) {
    AccountId aid = bank.open_account(name, initial);
    Outputer::account_opened(name, aid);
  }
  void deposit_money(const std::string& from, int amount) {
    std::vector<AccountInformation> accounts = bank.get_accounts_information(from);
    AccountId from_id = Outputer::choose_account(from, accounts);
    bank.deposit(from_id, amount);
    Outputer::operation_made();
  }
  void withdraw_money(const std::string& from, int amount) {
    std::vector<AccountInformation> accounts = bank.get_accounts_information(from);
    AccountId from_id = Outputer::choose_account(from, accounts);
    bank.withdraw(from_id, amount);
    Outputer::operation_made();
  }
  void transfer_money(const std::string& from, const std::string& to, int amount) {
    std::vector<AccountInformation> accounts = bank.get_accounts_information(from);
    AccountId from_id = Outputer::choose_account(from, accounts);
    bank.transfer(from_id, bank.get_account_id(to, 0), amount);
    Outputer::operation_made();
  }
  void transfer_between_yours(const std::string& name, int amount) {
    std::vector<AccountInformation> accounts = bank.get_accounts_information(name);
    std::pair<AccountId, AccountId> ids = Outputer::choose_two_accounts(name, accounts);
    bank.transfer(ids.first, ids.second, amount);
  }
  void get_client_history(const std::string& name) {
    Outputer::output_history(bank.get_client_history(name));
  }
  void accrue_interest(const std::string& name, int rate){
    std::vector<AccountInformation> accounts = bank.get_accounts_information(name);
    AccountId id = Outputer::choose_account(name, accounts);
    bank.accrue_interest(id, rate);
  }
};