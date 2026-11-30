#include <concepts>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>
/*
 * Ограничения типов:
 *   Printable<T>   — T печатается  через <<
 *   Comparable<T>  — T имеет a == b
 *   PairElement<T> = Printable<T> && Comparable<T>
 *   Пример, для которого Pair не компилируется:
 *   struct A {
 *    int x;
 *    A(int x_ = 0){
 *      x = x_;
 *    }
 *   };   нет operator<<
 *   Pair<A, int> p(A(5), 1);   A не Printable
 *   Метод swapped - меняет элементы пары местами и возвращает новую пару
 */
class Error : public std::runtime_error {
 public:
  explicit Error(const std::string& msg) : std::runtime_error(msg) {}
};

class FindError : public Error {
 public:
  explicit FindError(const std::string& msg) : Error(msg) {}
};

class RangeError : public Error {
 public:
  explicit RangeError(const std::string& msg) : Error(msg) {}
};
class ParseError : public Error {
 public:
  explicit ParseError(const std::string& msg) : Error(msg) {}
};

template <typename T>
concept Printable = requires(std::ostream& os, const T& v) {
  { os << v } -> std::same_as<std::ostream&>;
};
template <typename T>
concept Comparable = requires(const T& a, const T& b) {
  { a == b } -> std::convertible_to<bool>;
};
template <typename T>
concept PairElement = Printable<T> && Comparable<T>;
template <PairElement T, PairElement U>
class Pair {
 private:
  T first_;
  U second_;

 public:
  Pair(T first, U second)
      : first_(std::move(first)), second_(std::move(second)) {}
  const T& first() const { return first_; }
  const U& second() const { return second_; }
  bool operator==(const Pair& p) const {
    return first() == p.first() && second() == p.second();
  }
  friend std::ostream& operator<<(std::ostream& out, const Pair& p) {
    out << '(' << p.first() << ", " << p.second() << ')';
    return out;
  }
  Pair<U, T> swapped() const {
    return Pair<U, T>(second_, first_);
  }
};
template <PairElement T, PairElement U>
class Journal {
 private:
  std::vector<Pair<T, U>> journal;
  int checkind(const int ind) const {
    if (ind < 0 || ind >= static_cast<int>(journal.size())) {
      throw RangeError("Index out of range");
    }
    return ind;
  }

 public:
  void put(const T& first, const U& second) {
    journal.push_back(Pair<T, U>(first, second));
  }
  void print() const {
    for (const auto& p : journal) {
      std::cout << p << " ";
    }
    std::cout << "\n";
  }
  const Pair<T, U>& find(const T& first) const {
    for (int i = 0; i < static_cast<int>(journal.size()); i++) {
      if (first == journal[i].first()) return journal[i];
    }
    throw FindError("Pair with this first not found");
  }
  bool equal(const int i, const int j) const {
    return journal[checkind(i)] == journal[checkind(j)];
  }
};
void printequal(bool equal) {
  if (equal) {
    std::cout << "equal\n";
  } else {
    std::cout << "not equal\n";
  }
}
int main() {
  Journal<std::string, int> room;
  Journal<int, std::string> course;
  std::string command;
  while (std::cin >> command) {
    try {
      if (command == "put") {
        std::string type;
        std::cin >> type;
        if (type == "course") {
          std::string title;
          int slot;
          std::cin >> slot >> title;
          course.put(slot, title);
        } else if (type == "room") {
          std::string name;
          int aud;
          std::cin >> name >> aud;
          room.put(name, aud);
        } else {
          throw ParseError("unknown journal");
        }
      } else if (command == "print") {
        std::string type;
        std::cin >> type;
        if (type == "course") {
          course.print();
        } else if (type == "room") {
          room.print();
        } else {
          throw ParseError("unknown journal");
        }
      } else if (command == "find") {
        std::string type;
        std::cin >> type;
        if (type == "course") {
          int first;
          std::cin >> first;
          std::cout << course.find(first) << "\n";
        } else if (type == "room") {
          std::string first;
          std::cin >> first;
          std::cout << room.find(first) << "\n";
        } else {
          throw ParseError("unknown journal");
        }
      } else if (command == "eq") {
        std::string type;
        std::cin >> type;
        int i, j;
        std::cin >> i >> j;
        if (type == "course") {
          printequal(course.equal(i, j));
        } else if (type == "room") {
          printequal(room.equal(i, j));
        } else {
          throw ParseError("unknown journal");
        }
      } else if (command == "quit") {
        break;
      } else {
        throw ParseError("unknown command");
      }
    } catch (const Error& e) {
      std::cout << "error: " << e.what() << "\n";
    } catch (const std::exception& e) {
      std::cout << "unknown error: " << e.what() << "\n";
    }
  }
}