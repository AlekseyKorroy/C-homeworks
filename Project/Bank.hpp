#pragma once
#include <map>
#include <memory>

#include "Bank_account.hpp"
#include "Client.hpp"
#include "ConsoleUI.hpp"
#include "Operation.hpp"
class Bank final {
 public:
  Bank(): generator_(1, 1e18, 52) {

  }
  AccountId open_account(const ClientId& cid, int initial = 0) {
    Client& c = get_client(cid);
    AccountId aid = generator_.generate_account_id();
    accounts_.emplace(aid, std::make_unique<Bank_account>(aid, initial));
    c.add_account(aid);
    return aid;
  }
  ClientId create_client(const std::string& name, int initial) {
    if (ids_.find(name)!=ids_.end()) {
      throw CreatingClientError("Client with name " + name + " already exists");
    }
    ClientId id = generator_.generate_client_id();
    Client c = Client(id, name);
    open_account(id, initial);
    ids_.emplace(name, id);
    clients_[id]=std::make_unique<Client>(c);
    return id;
  }
  Bank_account& get_account(const AccountId& aid) {
    auto it = accounts_.find(aid);
    if (it == accounts_.end())
      throw AccountNotFoundError("no account with id " + std::to_string(aid.id()));
    return *it->second;
  }
  static void make_operation(std::unique_ptr<Operation> operation,
      const std::vector<Bank_account>& where) {
    operation->execute();
    auto record =  operation->to_record();
    for (auto account: where) {
      account.record_operation(record);
    }
  }
  void transfer(const AccountId& from, const AccountId& to, int amount) {
    if (from == to) throw InvalidAmountError("cannot transfer to same account");
    Bank_account& from_account = get_account(from);
    Bank_account& to_account = get_account(to);
    make_operation(std::make_unique<TransferOperation>(from_account, to_account, amount), {to_account, from_account});
  }
  void deposit(const AccountId& from, int amount) {
    Bank_account& from_account = get_account(from);
    make_operation(std::make_unique<DepositOperation>(from_account, amount), {from_account});
  }
  void withdraw(const AccountId& from, int amount) {
    Bank_account& from_account = get_account(from);
    make_operation(std::make_unique<WithdrawOperation>(from_account, amount), {from_account});
  }
  Client& get_client(const ClientId& id) {
    if (clients_.find(id)==clients_.end()) {
      throw ClientNotFoundError("Client with this id not found");
    }
    return *clients_[id].get();
  }
  void accrue_interest(const AccountId& from, int rate) {
    get_account(from).accrue_interest(rate);
  }
 private:
  std::map<AccountId, std::unique_ptr<Bank_account>> accounts_;
  std::map<ClientId, std::unique_ptr<Client>> clients_;
  std::map<std::string, ClientId> ids_;
  Id_Generator generator_;
};




































































































class HuevaJopa {
public:
  int hui, jopa;
};