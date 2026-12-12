#pragma once
#include <iostream>
#include <string>
#include <vector>

#include "Bank_account.hpp"
#include "Errors.hpp"
#include "IdClass.hpp"
#include "Operation_record.hpp"
class Outputer {
 public:
  static void client_added(const std::string& name) {
    std::cout << "Client '" << name << "' successfully created.\n";
  }
  static void account_opened(const std::string& name, AccountId aid) {
    std::cout << "New account (id: " << aid << ") opened for '" << name
              << "'.\n";
  }
  static AccountId choose_account(
      const std::string& name, const std::vector<AccountInformation>& vector) {
    if (vector.size() == 0) {
      throw AccountNotFoundError(
          "Client " + name + " needs at least 1 account for this operation");
    }
    output_accounts_information(name, vector);
    if (vector.size() == 1) {
      std::cout << "Automatically selected the only account.\n";
      return vector[0].id;
    }
    std::cout << "Choose account number (1-" << vector.size() << "): \n";
    std::string in;
    std::cin >> in;
    int idx = 0;
    try {
      idx = std::stoi(in);
    } catch (...) {
      throw AccountNotFoundError("Invalid account number");
    }
    if (idx < 1 || idx > vector.size()) {
      throw AccountNotFoundError("Account number out of range");
    }
    return vector[idx - 1].id;
  }
  static void operation_made() {
    std::cout << "Operation completed successfully.\n";
  }
  static void output_history(const std::vector<OperationRecord>& vector) {
    if (vector.empty()) {
      std::cout << "History is empty.\n";
      return;
    }
    std::cout << "Operation history:\n";
    for (const auto& rec : vector) {
      std::cout << rec << '\n';
    }
  }
  static std::pair<AccountId, AccountId> choose_two_accounts(
      const std::string& name, const std::vector<AccountInformation>& vector) {
    if (vector.size() < 2) {
      throw AccountNotFoundError(
          "Client " + name + " needs at least 2 accounts for this transfer");
    }
    output_accounts_information(name, vector);
    std::cout << "Choose source account number (1-" << vector.size() << "): \n";
    std::string in;
    std::cin >> in;
    int first = 0;
    try {
      first = std::stoi(in);
    } catch (...) {
      throw AccountNotFoundError("Invalid account number");
    }
    if (first < 1 || first > vector.size()) {
      throw AccountNotFoundError("Account number out of range");
    }
    std::cout << "Choose destination account number (1-" << vector.size()
              << "): \n";
    int second = 0;
    std::cin >> in;
    try {
      second = std::stoi(in);
    } catch (...) {
      throw AccountNotFoundError("Invalid account number");
    }
    if (second < 1 || second > vector.size() || first == second) {
      throw AccountNotFoundError(
          "Account number out of range or same as source");
    }
    return {vector[first - 1].id, vector[second - 1].id};
  }
  static void output_client_information(
      const std::string& name, int balance,
      const std::vector<AccountInformation>& vector) {
    std::cout << "Client '" << name << "': \n";
    std::cout << "Balance: " << balance << "\n";
    output_accounts_information(name, vector);
  }
  static void output_accounts_information(
      const std::string& name, const std::vector<AccountInformation>& vector) {
    std::cout << "All accounts of " << name << ": \n";
    for (int i = 0; i < vector.size(); i++) {
      std::cout << i + 1 << ") " << vector[i] << '\n';
    }
  }
  static void output_client_balance(const std::string& name, int balance) {
    std::cout << "Client's " << name << " balance is " << balance << "\n";
  }
};
