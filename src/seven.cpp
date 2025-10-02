#include "Seven.h"

#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <stdexcept>
#include <string>

Seven::Seven() : arr() {}

Seven::Seven(const size_t &n, unsigned char t) {
  if (((t - '0') > 6) || ((t - '0') < 0)) {
    throw std::logic_error("Символы - цифры от 0 до 6");
  }
  for (size_t i = 0; i < n; ++i) {
    arr.PushItem(t);
  }
}

Seven::Seven(const std::initializer_list<unsigned char> &t) : arr() {
  Array temp;
  for (unsigned char value : t) {
    if (((value - '0') > 6) || ((value - '0') < 0)) {
      throw std::logic_error("Символы - цифры от 0 до 6");
    }
    temp.PushItem(value);
  }
  size_t n = t.size();
  for (size_t i = 0; i < n; ++i) {
    arr.PushItem(temp.getItem(n - 1 - i));
  }
}

Seven::Seven(const std::string &t) {
  size_t n = t.length();
  for (size_t i = 0; i < n; ++i) {
    if (((t[i] - '0') > 6) || ((t[i] - '0') < 0)) {
      throw std::logic_error("Символы - цифры от 0 до 6");
    }
    arr.PushItem(t[t.length() - 1 - i]);
  }
}

Seven::Seven(const Seven &other) : arr(other.arr) {}

Seven::Seven(Seven &&other) noexcept : arr(std::move(other.arr)) {}

Seven Seven::add(const Seven &other) const {
  size_t iter;
  Seven res;
  if (getSize() > other.getSize()) {
    iter = getSize();
  } else {
    iter = other.getSize();
  }
  int x, y;
  int b = 0;
  for (size_t i = 0; (i < iter) || b; ++i) {
    if (i < getSize()) {
      x = getItem(i) - '0';
    } else {
      x = 0;
    }
    if (i < other.getSize()) {
      y = other.getItem(i) - '0';
    } else {
      y = 0;
    }
    int sum = x + y + b;
    b = sum / 7;
    res.arr.PushItem(static_cast<unsigned char>((sum % 7) + '0'));
  }
  return res;
}

Seven Seven::sub(const Seven &other) const {
  if (this->less(other)) {
    throw std::logic_error("Отрицательный результат");
  }
  Seven res;
  int b = 0;
  int x, y;
  for (size_t i = 0; i < getSize(); ++i) {
    x = getItem(i) - '0';
    if (i < other.getSize()) {
      y = other.getItem(i) - '0';
    } else {
      y = 0;
    }
    x -= b;
    if ((x - y) < 0) {
      x += 7;
      b = 1;
    } else {
      b = 0;
    }
    res.arr.PushItem(static_cast<unsigned char>((x - y) + '0'));
  }
  while ((res.getSize() > 1) && (res.getItem(res.getSize() - 1) == '0')) {
    res.arr.PopItem();
  }
  return res;
}

bool Seven::more(const Seven &other) const {
  if (getSize() > other.getSize()) {
    return true;
  } else if (getSize() < other.getSize()) {
    return false;
  }
  for (size_t i = getSize(); i > 0; --i) {
    size_t idx = i - 1;
    if (getItem(idx) > other.getItem(idx)) {
      return true;
    } else if (getItem(idx) < other.getItem(idx)) {
      return false;
    }
  }
  return false;
}

bool Seven::less(const Seven &other) const {
  if (getSize() < other.getSize()) {
    return true;
  } else if (getSize() > other.getSize()) {
    return false;
  }
  for (size_t i = getSize(); i > 0; --i) {
    size_t idx = i - 1;
    if (getItem(idx) < other.getItem(idx)) {
      return true;
    } else if (getItem(idx) > other.getItem(idx)) {
      return false;
    }
  }
  return false;
}

bool Seven::equal(const Seven &other) const {
  if (getSize() != other.getSize()) {
    return false;
  }
  for (size_t i = 0; i < getSize(); ++i) {
    if (getItem(i) != other.getItem(i)) {
      return false;
    }
  }
  return true;
}

std::ostream &Seven::print(std::ostream &output_stream) {
  for (size_t i = getSize(); i > 0; --i) {
    output_stream << getItem(i - 1);
  }
  return output_stream;
}

unsigned char Seven::getItem(size_t i) const { return arr.getItem(i); }

size_t Seven::getSize() const { return arr.getSize(); }

Seven::~Seven() noexcept {}
