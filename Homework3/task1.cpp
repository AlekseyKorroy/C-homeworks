#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
/*
 * Функция average возвращает среднее значение score в журнале. Если журнал
 * пуст, кидает ошибку AverageError
 */
class LabError : public std::runtime_error {
 public:
  explicit LabError(const std::string& msg) : std::runtime_error(msg) {}
};

class ParseError : public LabError {
 public:
  explicit ParseError(const std::string& msg) : LabError(msg) {}
};

class RangeError : public LabError {
 public:
  explicit RangeError(const std::string& msg) : LabError(msg) {}
};

class StateError : public LabError {
 public:
  explicit StateError(const std::string& msg) : LabError(msg) {}
};
class AverageError : public LabError {
 public:
  explicit AverageError(const std::string& msg) : LabError(msg) {}
};
class Submission {
 private:
  int id_, score_;
  static int checkid(const int id) { return id; }
  static int checkscore(const int score) {
    if (score < 0 || score > 10) {
      throw RangeError("score " + std::to_string(score) + " is out of range");
    }
    return score;
  }

 public:
  explicit Submission(const int id, const int score)
      : id_(checkid(id)), score_(checkscore(score)) {}
  int id() const { return id_; }
  int score() const { return score_; }
};
std::ostream& operator<<(std::ostream& out, const Submission& sub) {
  out << sub.id() << ":" << sub.score();
  return out;
}
class Journal {
 private:
  std::vector<Submission> journal;
  int summaryscore = 0;
  void addsummaryscore(const Submission &sub) { summaryscore += sub.score(); }
  void delsummaryscore(const Submission &sub) { summaryscore -= sub.score(); }

 public:
  void add(const int id, const int score) {
    journal.push_back(Submission(id, score));
    addsummaryscore(journal.back());
  }
  void undo() {
    if (journal.empty()) {
      throw StateError("nothing to undo");
    }
    delsummaryscore(journal.back());
    journal.pop_back();
  }
  void list() const {
    for (auto sub : journal) {
      std::cout << sub << " ";
    }
    if (journal.empty()) {
      std::cout << "(empty)\n";
    } else {
      std::cout << "\n";
    }
  }
  double average() const {
    if (journal.empty()) {
      throw AverageError("Can't find average of empty journal");
    }
    return static_cast<double>(summaryscore) / static_cast<int>(journal.size());
  }
};

int main() {
  Journal journal;
  std::string command;
  while (std::cin >> command) {
    try {
      if (command == "add") {
        int id, score;
        std::cin >> id >> score;
        journal.add(id, score);
      } else if (command == "undo") {
        journal.undo();
      } else if (command == "list") {
        journal.list();
      } else if (command == "average") {
        std::cout << journal.average() << "\n";
      } else if (command == "stop") {
        break;
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << "\n";
    } catch (const std::exception& e) {
      std::cout << "unknown error: " << e.what() << "\n";
    }
  }
}
