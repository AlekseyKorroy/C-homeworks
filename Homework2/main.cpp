#include <iomanip>
#include <iostream>
#include <string>

#include "Fleet.hpp"

int main() {
  Fleet fleet;
  std::string cmd;

  while (std::cin >> cmd) {
    try {
      if (cmd == "add") {
        std::string kind;
        std::cin >> kind;

        if (kind == "bike") {
          std::string id, name;
          int novice;
          std::cin >> id >> name >> novice;
          Adder::AddBike(fleet, id, novice, name);

        } else if (kind == "scooter") {
          std::string id, name;
          double energy;
          int novice;
          std::cin >> id >> name >> energy >> novice;
          Adder::AddScooter(fleet, id, novice, energy, name);

        } else if (kind == "ebike") {
          std::string id, name;
          double energy;
          int novice;
          std::cin >> id >> name >> energy >> novice;
          Adder::AddEbike(fleet, id, novice, energy, name);

        } else if (kind == "ecar") {
          std::string id, name;
          double energy;
          int novice;
          std::cin >> id >> name >> energy >> novice;
          Adder::AddEcar(fleet, id, novice, energy, name);

        } else if (kind == "helmet") {
          std::string id, name;
          std::cin >> id >> name;
          Adder::AddHelmet(fleet, id, name);

        } else if (kind == "dock") {
          std::string id, name;
          double energy;
          std::cin >> id >> name >> energy;
          Adder::AddDock(fleet, id, energy, name);

        } else {
          throw InvalidArgumentError("unknown kind: " + kind);
        }

      } else if (cmd == "energy") {
        std::cout << std::fixed << std::setprecision(1) << fleet.dailyEnergy()
                  << std::defaultfloat << "\n";

      } else if (cmd == "novice") {
        fleet.shownovice();

      } else if (cmd == "list") {
        fleet.show();

      } else if (cmd == "remove") {
        std::string id;
        std::cin >> id;
        fleet.remove(id);

      } else if (cmd == "focus") {
        // TODO
        std::string id;
        std::cin >> id;
        // fleet.focus(id);
        std::cout << "Not implemented\n";
      } else if (cmd == "show_focus") {
        // TODO
        std::cout << "Not implemented\n";
      } else if (cmd == "quit") {
        break;

      } else {
        throw InvalidArgumentError("unknown command: " + cmd);
      }
    } catch (const FleetError& e) {
      std::cout << "error: " << e.what() << "\n";
    }
  }
}
