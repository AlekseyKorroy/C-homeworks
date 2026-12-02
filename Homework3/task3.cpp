/*
 * copy-and-swap:Draft copy{other}; swap(copy);
 * move-and-swap:Draft copy(std::move(moved)); swap(copy);
 * move a a: не меняет содержимое объекта
 */
#include <cstring>
#include <iostream>
#include <map>
#include <vector>
class Draft {
 public:
  char* data;
  size_t size, capacity;
  Draft() {
    data = nullptr;
    size = 0;
    capacity = 0;
  }
  ~Draft() { delete[] data; }
  void swap(Draft& other) noexcept {
    std::swap(data, other.data);
    std::swap(size, other.size);
    std::swap(capacity, other.capacity);
  }
  Draft(const Draft& other) : size(other.size), capacity(other.capacity) {
    if (capacity != 0)
      data = new char[capacity];
    else
      data = nullptr;
    for (size_t i = 0; i < size; i++) {
      data[i] = other.data[i];
    }
  }
  Draft& operator=(const Draft& other) {
    Draft copy{other};
    swap(copy);
    return *this;
  }
  Draft(Draft&& other) noexcept
      : data(other.data), size(other.size), capacity(other.capacity) {
    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
  }
  Draft& operator=(Draft&& moved) noexcept {
    Draft copy(std::move(moved));
    swap(copy);
    return *this;
  }
  void append(const std::string& s) { append(s.c_str()); }
  void append(const char* s) {
    if (s == nullptr) return;
    size_t size1 = std::strlen(s);
    size_t new_size = size + size1;
    if (new_size > capacity) {
      while (new_size > capacity) {
        if (capacity == 0) {
          capacity = 16;
        } else {
          capacity *= 2;
        }
      }
      char* new_data = new char[capacity];
      for (size_t i = 0; i < size; i++) {
        new_data[i] = data[i];
      }
      delete[] data;
      data = new_data;
    }
    for (size_t i = 0; i < size1; i++) {
      data[size++] = s[i];
    }
  }
  void clear() {
    size = capacity = 0;
    delete[] data;
    data = nullptr;
  }
};
std::ostream& operator<<(std::ostream& out, const Draft& draft) {
  if (draft.size == 0) {
    out << "(empty)";
  } else {
    for (size_t i = 0; i < draft.size; i++) {
      out << draft.data[i];
    }
  }
  return out;
}
int main() {
  std::map<std::string, Draft> drafts;
  std::string cmd;
  while (std::cin >> cmd) {
    try {
      if (cmd == "new") {
        std::string name;
        std::cin >> name;
        drafts[name] = Draft();
      } else if (cmd == "append") {
        std::string name, text;
        std::cin >> name >> text;
        if (!drafts.contains(name)) {
          throw std::runtime_error("error: Draft " + name + " does not exist");
        }
        drafts[name].append(text);
      } else if (cmd == "copy") {
        std::string dst, src;
        std::cin >> dst >> src;
        if (!drafts.contains(dst)) {
          throw std::runtime_error("error: Draft " + dst + " does not exist");
        }
        if (!drafts.contains(src)) {
          throw std::runtime_error("error: Draft " + src + " does not exist");
        }
        drafts[dst] = drafts[src];
      } else if (cmd == "move") {
        std::string dst, src;
        std::cin >> dst >> src;
        if (!drafts.contains(dst)) {
          throw std::runtime_error("error: Draft " + dst + " does not exist");
        }
        if (!drafts.contains(src)) {
          throw std::runtime_error("error: Draft " + src + " does not exist");
        }
        drafts[dst] = std::move(drafts[src]);
      } else if (cmd == "show") {
        std::string name;
        std::cin >> name;
        if (!drafts.contains(name)) {
          throw std::runtime_error("error: Draft " + name + " does not exist");
        }
        std::cout << drafts[name] << "\n";
      } else if (cmd == "quit") {
        break;
      } else {
        throw std::runtime_error("error: unknown command " + cmd);
      }
    } catch (const std::exception& e) {
      std::cout << e.what() << "\n";
    }
  }
}
