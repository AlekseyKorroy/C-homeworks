#pragma once
#include "Item.hpp"
#include <string>
class Scooter : public Transport, public EnergyConsumer {
 public:
  Scooter(const std::string& id, int novice, double dailyEnergy,
          const std::string& name)
      : Transport(novice, id, name), dailyEnergy_(checkdailyEnergy(dailyEnergy)) {}
  double dailyEnergy() const override { return dailyEnergy_; }
  std::string describe() const override {
    return "Scooter id: " + id() + " name: " + name();
  }

 private:
  double dailyEnergy_;
};
class Bike : public Transport {
 public:
  Bike(const std::string& id, int novice, const std::string& name)
      : Transport(novice, id, name) {}
  std::string describe() const override {
    return "Bike id: " + id() + " name: " + name();
  }
};
class Ebike : public Transport, public EnergyConsumer {
 public:
  Ebike(const std::string& id, int novice, double dailyEnergy,
        const std::string& name)
      : Transport(novice, id, name), dailyEnergy_(checkdailyEnergy(dailyEnergy)) {}
  double dailyEnergy() const override { return dailyEnergy_; }
  std::string describe() const override {
    return "Ebike id: " + id() + " name: " + name();
  }

 private:
  double dailyEnergy_;
};
class Ecar : public Transport, public EnergyConsumer {
public:
  Ecar(const std::string& id, int novice, double dailyEnergy,
        const std::string& name)
      : Transport(novice, id, name), dailyEnergy_(checkdailyEnergy(dailyEnergy)) {}
  double dailyEnergy() const override { return dailyEnergy_; }
  std::string describe() const override {
    return "ElectroCar id: " + id() + " name: " + name();
  }

private:
  double dailyEnergy_;
};
class Helmet : public Thing {
 public:
  Helmet(const std::string& id, const std::string& name) : Thing(id, name) {}
  std::string describe() const override {
    return "Helmet id: " + id() + " name: " + name();
  }
};
class Dock : public Thing, public EnergyConsumer {
 public:
  Dock(const std::string& id, double dailyEnergy, const std::string& name)
      : Thing(id, name), dailyEnergy_(checkdailyEnergy(dailyEnergy)) {}
  double dailyEnergy() const override { return dailyEnergy_; }
  std::string describe() const override {
    return "Dock id: " + id() + " name: " + name();
  }

 private:
  double dailyEnergy_;
};
