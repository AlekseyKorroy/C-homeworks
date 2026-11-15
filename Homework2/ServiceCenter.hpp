#pragma once
#include <cctype>
#include <memory>

#include "Errors.hpp"
#include "Item.hpp"
#pragma once
class ServiceCenter {
 public:
  static std::unique_ptr<InventoryItem> Inspect(
      std::unique_ptr<Transport> member) {
    if (!checkname(member->name())) {
      throw InspectionRejectedError("Transport unit " + member->name() +
                                    " was rejected because it is broken");
    }
    return member;
  }

 private:
  static bool checkname(const std::string& name) {
    std::string lower;
    lower.reserve(name.size());
    for (unsigned char c : name)
      lower.push_back(static_cast<char>(std::tolower(c)));
    return lower.find("broken") == std::string::npos;
  }
};