#pragma once
#include <exception>
#include <string>

class ColorException : public std::exception {
 public:
  explicit ColorException(const std::string& msg) : msg_(msg) {}

  const char* what() const noexcept override {
    return msg_.c_str();
  }

 private:
  std::string msg_;
};