#pragma once

#include <cstddef>
#include <initializer_list>
#include <string>

class Array {
public:
  Array();
  Array(const size_t &n, unsigned char t = 0);
  Array(const std::initializer_list<unsigned char> &t);
  Array(const std::string &t);
  Array(const Array &other);
  Array(Array &&other) noexcept;
  ~Array() noexcept;

  void Resize(size_t new_size);
  unsigned char getItem(size_t i) const;
  void PushItem(unsigned char t);
  void PopItem();
  size_t getSize() const;
  void Destroy();

private:
  size_t size_array;
  unsigned char *data_array;
  size_t capacity;
};
