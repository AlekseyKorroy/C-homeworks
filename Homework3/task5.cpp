/*
 *Ресурс: принтер, добавлен метод rename, позволяющий переименовать принтер не нарушая принципов RAII и не передавая владение.
 * При исключении RAII сработал, так как сначала вывелось released lab-printer, а потом уже error: unknown error
 */
#include <string>
#include <iostream>
class PrinterGuard {
private:
  inline static int active_ = 0;
  std::string name_;
  bool acquired_ = false;
public:
  explicit PrinterGuard(const std::string& name): name_(name) {
    acquired_ = true;
    active_++;
    std::cout<<"acquired "<<name_<<"\n";
  }
  ~PrinterGuard() {
    acquired_ = false;
    active_--;
    std::cout<<"released "<<name_<<"\n";
  }
  void rename(const std::string& newName) {
    if (!acquired_){
      throw std::runtime_error("error: Can't rename released guard");
    }
    std::cout << "renamed " << name_ << " -> " << newName << "\n";
    name_ = newName;
  }
  PrinterGuard(const PrinterGuard& guard) = delete;
  PrinterGuard(PrinterGuard&& guard) = delete;
  PrinterGuard& operator=(const PrinterGuard& guard) = delete;
  PrinterGuard& operator=(PrinterGuard&& guard) = delete;
  void use() {
    if (acquired_) {
      std::cout<<"using "<<name_<<"\n";
    }
    else {
      throw std::runtime_error("error: You can't use printer "+name_);
    }
  }
  static bool is_free() {
    return active_==0;
  }
};
int main() {
  {
    PrinterGuard guard("lab-printer");
    guard.use();
    guard.rename("home-printer");
    guard.use();
  }
  if (PrinterGuard::is_free()) {
    std::cout<<"free\n";
  }

  try{
    PrinterGuard guard("lab-printer");
    guard.use();
    throw std::runtime_error("error: unknown error");
  }catch (const std::exception& e) {
    std::cout<<e.what()<<"\n";
  }
  if (PrinterGuard::is_free()) {
    std::cout<<"free\n";
  }
}
