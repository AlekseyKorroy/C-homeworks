#pragma once
#include <algorithm>
#include <iostream>
#include <memory>
#include <vector>

#include "Errors.hpp"
#include "Item.hpp"
#include "ServiceCenter.hpp"
#include "TransportTypes.hpp"
class Fleet {
 private:
  std::vector<std::unique_ptr<InventoryItem>> Inventory;
  double dailyEnergy_ = 0;
  void adddailyEnergy(const InventoryItem& item) {
    if (auto* ec = dynamic_cast<const EnergyConsumer*>(&item)) {
      dailyEnergy_ += ec->dailyEnergy();
    }
  }
  void erasedailyEnergy(const InventoryItem& item) {
    if (auto* ec = dynamic_cast<const EnergyConsumer*>(&item)) {
      dailyEnergy_ -= ec->dailyEnergy();
    }
  }
 public:
  void addTransport(std::unique_ptr<Transport> item) {
    auto accepted = ServiceCenter::Inspect(std::move(item));
    adddailyEnergy(*accepted);
    Inventory.push_back(std::move(accepted));
  }
  void addThing(std::unique_ptr<Thing> item) {
    adddailyEnergy(*item);
    Inventory.push_back(std::move(item));
  }
  int count() const { return static_cast<int>(Inventory.size()); }
  double dailyEnergy() const { return dailyEnergy_; }
  void shownovice() const {
    for (const auto &item: Inventory) {
      if (item->ForNovice()) {
        std::cout<<*item;
      }
    }
  }
  void show() const {
    std::vector<const InventoryItem*> sorted;
    for (const auto &p: Inventory) {
      sorted.push_back(p.get());
    }
    std::sort(sorted.begin(), sorted.end(),
          [](const InventoryItem* a, const InventoryItem* b) { return *a < *b; });
    for (const auto *item: sorted) {
        std::cout<<*item;
    }
  }
  void remove(const std::string &id) {
    int erase_ind = -1;
    for (int i = 0; i<Inventory.size(); i++) {
      if (Inventory[i]->id()==id) {
        erase_ind = i;
        break;
      }
    }
    if (erase_ind == -1) {
      throw InvalidArgumentError("Item with id " + id + " not founded ");
    }
    erasedailyEnergy(*Inventory[erase_ind]);
    Inventory[erase_ind].reset();
    Inventory.erase(Inventory.begin()+erase_ind);
  }
};
class Adder {
public:
  static void AddBike(Fleet& f, const std::string& id, int novice,
                      const std::string& name) {
    f.addTransport(std::make_unique<Bike>(id, novice, name));
  }

  static void AddScooter(Fleet& f, const std::string& id, int novice,
                         double dailyEnergy, const std::string& name) {
    f.addTransport(std::make_unique<Scooter>(id, novice, dailyEnergy, name));
  }

  static void AddEbike(Fleet& f, const std::string& id, int novice,
                       double dailyEnergy, const std::string& name) {
    f.addTransport(std::make_unique<Ebike>(id, novice, dailyEnergy, name));
  }
  static void AddEcar(Fleet& f, const std::string& id, int novice,
                       double dailyEnergy, const std::string& name) {
    f.addTransport(std::make_unique<Ecar>(id, novice, dailyEnergy, name));
  }
  static void AddHelmet(Fleet& f, const std::string& id, const std::string& name) {
    f.addThing(std::make_unique<Helmet>(id, name));
  }

  static void AddDock(Fleet& f, const std::string& id, double dailyEnergy,
                      const std::string& name) {
    f.addThing(std::make_unique<Dock>(id, dailyEnergy, name));
  }
};
