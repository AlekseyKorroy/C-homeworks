// #pragma once
// #include <map>
// #include <memory>
//
// #include "Bank_account.hpp"
// #include "Client.hpp"
// #include "ConsoleUI.hpp"
// class Bank final {
// public:
//   AccountId open_account(ClientId cid, int initial = 0) {
//     Client& c = get_client(cid);
//     AccountId aid = next_account_id_++;
//     accounts_.emplace(aid, std::make_unique<Bank_account>(aid, initial));
//     c.add_account(aid);
//     return aid;
//   }
//
//   Bank_account& account(AccountId aid) {
//     auto it = accounts_.find(aid);
//     if (it == accounts_.end())
//       throw AccountNotFoundError("no account with id " + std::to_string(aid));
//     return *it->second;
//   }
//
//   void transfer(AccountId from, AccountId to, int amount) {
//     if (from == to) throw InvalidAmountError("cannot transfer to same account");
//     auto& a = account(from);
//     auto& b = account(to);
//     // ... выполнить перевод, записать историю
//   }
//
// private:
//   AccountId next_account_id_ = 1;
//   std::map<AccountId, std::unique_ptr<Bank_account>> accounts_;   // владелец
//   std::map<ClientId,  std::unique_ptr<Client>>       clients_;
//   std::map<std::string, ClientId>                    ids_;
// };