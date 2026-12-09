#pragma once
#include <map>
#include <memory>

#include "Bank_account.hpp"
#include "Client.hpp"
#include "Operation.hpp"
#include "Outputer.hpp"
class Bank final {
 public:
  Bank() : generator_(1, 1e18, 52) {}
  void create_client(const std::string& name, int initial) {
    if (ids_.find(name) != ids_.end()) {
      throw CreatingClientError("Client with name " + name + " already exists");
    }
    ClientId id = generator_.generate_client_id();
    Client c = Client(id, name);
    ids_.emplace(name, id);
    clients_[id] = std::make_unique<Client>(c);
    open_account(id, initial);
  }
  void transfer(const AccountId& from, const AccountId& to, int amount) {
    if (from == to) throw InvalidAmountError("cannot transfer to same account");
    Bank_account& from_account = get_account(from);
    Bank_account& to_account = get_account(to);
    make_operation(
        std::make_unique<TransferOperation>(from_account, to_account, amount),
        {&to_account, &from_account});
  }
  void deposit(const AccountId& from, int amount) {
    Bank_account& from_account = get_account(from);
    make_operation(std::make_unique<DepositOperation>(from_account, amount),
                   {&from_account});
  }
  void withdraw(const AccountId& from, int amount) {
    Bank_account& from_account = get_account(from);
    make_operation(std::make_unique<WithdrawOperation>(from_account, amount),
                   {&from_account});
  }
  void accrue_interest(const AccountId& from, int rate) {
    get_account(from).accrue_interest(rate);
  }
  std::vector<AccountId> get_accounts(const std::string& name) {
    return get_client(get_ClientId(name)).accounts();
  }
  std::vector<AccountInformation> get_accounts_information(
      const std::string& name) {
    auto accounts = get_accounts(name);
    std::vector<AccountInformation> information;
    information.reserve(accounts.size());
    std::transform(accounts.begin(), accounts.end(),
                   std::back_inserter(information),
                   [this](const AccountId& id) -> AccountInformation {
                     return get_account(id).information();
                   });
    return information;
  }
  std::vector<OperationRecord> get_client_history(const std::string& name) {
    auto client = get_client(name);
    std::vector<OperationRecord> history;
    for (auto id : client.accounts()) {
      auto account_history = get_account_history(id);
      history.insert(history.end(), account_history.begin(),
                     account_history.end());
    }
    return history;
  }
  std::vector<OperationRecord> get_account_history(const AccountId& id) {
    return get_account(id).history();
  }
  AccountId open_account(const std::string& name, int initial) {
    return open_account(get_ClientId(name), initial);
  }
  AccountId get_account_id(const std::string& name, int index) {
    return get_client(name).get_account_id(index);
  }
 private:
  std::map<AccountId, std::unique_ptr<Bank_account>> accounts_;
  std::map<ClientId, std::unique_ptr<Client>> clients_;
  std::map<std::string, ClientId> ids_;
  Id_Generator generator_;
  AccountId open_account(const ClientId& cid, int initial) {
    Client& c = get_client(cid);
    AccountId aid = generator_.generate_account_id();
    accounts_.emplace(aid, std::make_unique<Bank_account>(aid, initial));
    c.add_account(aid);
    return aid;
  }
  static void make_operation(std::unique_ptr<Operation> operation,
                           const std::vector<Bank_account*>& where) {
    operation->execute();
    OperationRecord record = operation->to_record();
    for (Bank_account* account : where)
      account->record_operation(record);
  }
  Client& get_client(const ClientId& id) {
    if (clients_.find(id) == clients_.end()) {
      throw ClientNotFoundError("Client with this id not found");
    }
    return *clients_[id].get();
  }
  Bank_account& get_account(const AccountId& aid) {
    auto it = accounts_.find(aid);
    if (it == accounts_.end())
      throw AccountNotFoundError("no account with id " +
                                 std::to_string(aid.id()));
    return *it->second;
  }
  Client& get_client(const std::string& name) {
    return get_client(get_ClientId(name));
  }
  ClientId get_ClientId(const std::string& name) {
    auto it = ids_.find(name);
    if (it == ids_.end()) {
      throw CreatingClientError("Client with name " + name +
                                " does not exists");
    }
    return it->second;
  }
};