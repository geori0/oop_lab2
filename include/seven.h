#pragma once

#include "array.h"

#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <string>

class Seven {
public:
  Seven();
  Seven(const size_t &n, unsigned char t = 0);
  Seven(const std::initializer_list<unsigned char> &t);
  Seven(const std::string &t);
  Seven(const Seven &other);
  Seven(Seven &&other) noexcept;

  ~Seven() noexcept;

  std::ostream &print(std::ostream &output_stream);
  unsigned char getItem(size_t i) const;
  size_t getsize() const;
  Seven add(const Seven &other) const;
  Seven sub(const Seven &other) const;
  bool more(const Seven &other) const;
  bool equal(const Seven &other) const;
  bool less(const Seven &other) const;
  size_t getSize() const;

private:
  Array arr;
};
