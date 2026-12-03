//filter_priority: оставляет записи с priority>=k
#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>
#include <string>
class Request {
 public:
  int id, course, priority;
  Request(int id_, int course_, int priority_)
      : id(id_), course(course_), priority(priority_) {}
};
std::ostream& operator<<(std::ostream& out, const Request& r) {
  out << r.id << ":" << r.course << ":" << r.priority;
  return out;
}
class IsCourse {
 public:
  int c;
  bool operator()(const Request& r) const { return r.course == c; }
};
class Journal {
 private:
  std::vector<Request> journal;

 public:
  void add(const int id, const int course, const int priority) {
    journal.push_back(Request(id, course, priority));
  }
  void print() const {
    for (const auto& r : journal) {
      std::cout << r << " ";
    }
    if (journal.empty()) {
      std::cout << "(empty)";
    }
    std::cout << "\n";
  }
  // pred возвращает true если элемент остается
  void filter_by(const std::function<bool(const Request&)>& pred) {
    journal.erase(
        std::remove_if(journal.begin(), journal.end(),
                       [&pred](const Request& r) -> bool { return !pred(r); }),
        journal.end());
  }
  void filter_course(const int c) {
    filter_by(IsCourse{c});
  }
  void sort_priority() {
    std::sort(journal.begin(), journal.end(),
              [](const Request& a, const Request& b) -> bool {
                return a.priority > b.priority;
              });
  }
  void filter_priority(const int k) {
    filter_by([k](const Request& x) -> bool { return x.priority >= k; });
  }
};
int main() {
  Journal journal;
  std::string cmd;
  while (std::cin >> cmd) {
    try {
      if (cmd == "add") {
        int id, course, priority;
        std::cin >> id >> course >> priority;
        journal.add(id, course, priority);
      } else if (cmd == "print") {
        journal.print();
      } else if (cmd == "filter_course") {
        int c; std::cin >> c;
        journal.filter_course(c);
      } else if (cmd == "sort_priority") {
        journal.sort_priority();
      } else if (cmd == "filter_priority") {
        int k; std::cin >> k;
        journal.filter_priority(k);
      } else if (cmd == "quit") {
        break;
      } else {
        throw std::runtime_error("error: unknown command");
      }
    }
    catch (const std::exception& e) {
      std::cout<<e.what()<<"\n";
    }
  }
}