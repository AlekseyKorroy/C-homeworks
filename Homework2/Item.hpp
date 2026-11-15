#pragma once
#include <string>
#include <iostream>
#include "Errors.hpp"
class InventoryItem {
 public:
  virtual ~InventoryItem() = default;
  virtual const std::string& name() const = 0;
  virtual const std::string& id() const = 0;
  virtual std::string describe() const = 0;
  virtual bool ForNovice() const = 0;
};
class EnergyConsumer {
 public:
  virtual ~EnergyConsumer() = default;
  virtual double dailyEnergy() const = 0;
};
inline std::ostream& operator<<(std::ostream& out, const InventoryItem& item) {
  out << item.describe() << "\n";
  return out;
}
inline bool operator<(const InventoryItem& a, const InventoryItem& b) {
  return a.id()<b.id();
}
inline double checkdailyEnergy(double dailyEnergy) {
  if (dailyEnergy < 0.0)
    throw InvalidArgumentError("dailyEnergy must be >= 0, got " +
                               std::to_string(dailyEnergy));
  return dailyEnergy;
}
class Transport : public InventoryItem {
 private:
  std::string id_;
  int novice_;
  std::string name_;
  static int checknovice(int novice) {
    if (novice <= 0 || novice > 10) {
      throw InvalidArgumentError("novice must be in range [1, 10], got " +
                                 std::to_string(novice));
    }
    return novice;
  }

 protected:
  Transport(int novice, const std::string& id, const std::string& name)
      : id_(id), novice_(checknovice(novice)), name_(name) {}

 public:
  int novice() const { return novice_; }
  const std::string& id() const override { return id_; }
  const std::string& name() const override { return name_; }
  bool ForNovice() const override { return novice() >= 6; }
};
class Thing : public InventoryItem {
 private:
  std::string id_;
  std::string name_;

 protected:
  Thing(const std::string& id, const std::string& name)
      : id_(id), name_(name) {}

 public:
  const std::string& id() const override { return id_; }
  const std::string& name() const override { return name_; }
  bool ForNovice() const override { return false; }
};
