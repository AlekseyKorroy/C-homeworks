#include <iostream>
#include <string>

#include "Errors.hpp"
#include "UI.hpp"

int read_int() {
  std::string in;
  if (!(std::cin >> in)) {
    throw BankError("Unexpected end of input");
  }
  try {
    return std::stoi(in);
  } catch (...) {
    throw InvalidAmountError("Invalid number input");
  }
}

void print_menu() {
  std::cout << "\n=== BANK MENU ===\n"
            << "1. Add client\n"
            << "2. Open additional account\n"
            << "3. Deposit money\n"
            << "4. Withdraw money\n"
            << "5. Transfer to another client\n"
            << "6. Transfer between own accounts\n"
            << "7. Get client history\n"
            << "8. Accrue interest\n"
            << "9. Get client information\n"
            << "10. Get client balance\n"
            << "0. Exit\n"
            << "Choose option: ";
}

int main() {
  UI ui;
  while (true) {
    print_menu();
    std::string cmd;
    if (!(std::cin >> cmd)) {
      break;
    }
    if (cmd == "0") {
      std::cout << "Goodbye!\n";
      break;
    }

    try {
      if (cmd == "1") {
        std::string name;
        std::cout << "Enter client name: ";
        std::cin >> name;
        std::cout << "Enter initial deposit: ";
        int initial = read_int();
        ui.add_client(name, initial);
      } else if (cmd == "2") {
        std::string name;
        std::cout << "Enter client name: ";
        std::cin >> name;
        std::cout << "Enter initial deposit: ";
        int initial = read_int();
        ui.open_account(name, initial);
      } else if (cmd == "3") {
        std::string name;
        std::cout << "Enter client name: ";
        std::cin >> name;
        std::cout << "Enter deposit amount: ";
        int amount = read_int();
        ui.deposit_money(name, amount);
      } else if (cmd == "4") {
        std::string name;
        std::cout << "Enter client name: ";
        std::cin >> name;
        std::cout << "Enter withdraw amount: ";
        int amount = read_int();
        ui.withdraw_money(name, amount);
      } else if (cmd == "5") {
        std::string from, to;
        std::cout << "Enter sender name: ";
        std::cin >> from;
        std::cout << "Enter receiver name: ";
        std::cin >> to;
        std::cout << "Enter transfer amount: ";
        int amount = read_int();
        ui.transfer_to_other(from, to, amount);
      } else if (cmd == "6") {
        std::string name;
        std::cout << "Enter client name: ";
        std::cin >> name;
        std::cout << "Enter transfer amount: ";
        int amount = read_int();
        ui.transfer_between_own(name, amount);
      } else if (cmd == "7") {
        std::string name;
        std::cout << "Enter client name: ";
        std::cin >> name;
        ui.get_client_history(name);
      } else if (cmd == "8") {
        std::string name;
        std::cout << "Enter client name: ";
        std::cin >> name;
        std::cout << "Enter interest rate (%): ";
        int rate = read_int();
        ui.accrue_interest(name, rate);
        std::cout << "Interest accrued.\n";
      } else if (cmd == "9") {
        std::string name;
        std::cout << "Enter client name: ";
        std::cin >> name;
        ui.get_client_information(name);
      } else if (cmd == "10") {
        std::string name;
        std::cout << "Enter client name: ";
        std::cin >> name;
        ui.get_client_balance(name);
      } else {
        std::cout << "Unknown command. Try again.\n";
      }
    } catch (const BankError& e) {
      std::cout << "Error: " << e.what() << '\n';
    } catch (const std::exception& e) {
      std::cout << "unknown error: " << e.what() << "\n";
    }
  }
  return 0;
}