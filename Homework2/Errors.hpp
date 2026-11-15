#pragma once

#include <stdexcept>
#include <string>

class FleetError : public std::runtime_error {
public:
  explicit FleetError(const std::string& msg)
      : std::runtime_error(msg) {}
};

class InvalidArgumentError : public FleetError {
public:
  explicit InvalidArgumentError(const std::string& msg)
      : FleetError(msg) {}
};

class InspectionRejectedError : public FleetError {
public:
  explicit InspectionRejectedError(const std::string& msg)
      : FleetError(msg) {}
};


