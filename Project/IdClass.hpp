#pragma once
#include <iostream>
#include <random>

#include "Errors.hpp"
class ClientId {
 private:
  long long id_;

 public:
  explicit ClientId(const long long id) : id_(id) {}
  bool operator<(const ClientId& other) const { return id_ < other.id_; }
  bool operator==(const ClientId& other) const { return id_ == other.id_; }
  long long id() const { return id_; }
};
class AccountId {
 private:
  long long id_;

 public:
  explicit AccountId(const long long id) : id_(id) {}
  bool operator<(const AccountId& other) const { return id_ < other.id_; }
  bool operator==(const AccountId& other) const { return id_ == other.id_; }
  long long id() const { return id_; }
};
class Id_Generator {
  std::mt19937 gen_;
  std::uniform_int_distribution<long long> dist_;

 public:
  Id_Generator(long long min_id, long long max_id, int seed)
      : gen_(seed), dist_(min_id, max_id) {
    if (min_id > max_id)
      throw InvalidIdRangeError("error: id range must be not empty");
  }
  AccountId generate_account_id() noexcept { return AccountId(dist_(gen_)); }
  ClientId generate_client_id() noexcept { return ClientId(dist_(gen_)); }
};
inline std::ostream& operator<<(std::ostream& os, const AccountId& id) {
  return os << id.id();
}
inline std::ostream& operator<<(std::ostream& os, const ClientId& id) {
  return os << id.id();
}