#include "array.h"

#include <stdexcept>

Array::Array() : size_array(0), capacity(1) {
  data_array = new unsigned char[capacity];
}

Array::Array(const Array &other)
    : size_array(other.size_array), capacity(other.capacity) {
  data_array = new unsigned char[size_array];
  for (size_t i = 0; i < size_array; ++i) {
    data_array[i] = other.data_array[i];
  }
}

Array::Array(Array &&other) noexcept
    : size_array(other.size_array), data_array(other.data_array),
      capacity(other.capacity) {
  other.size_array = 0;
  other.data_array = nullptr;
  other.capacity = 0;
}

unsigned char Array::getItem(size_t i) const {
  if (i >= size_array) {
    throw std::out_of_range("Ошибка index out range");
  }
  return data_array[i];
}

size_t Array::getSize() const { return size_array; }

void Array::Resize(size_t new_size) {
  capacity = new_size;
  unsigned char *new_data = new unsigned char[capacity];
  for (size_t i = 0; i < size_array; ++i) {
    new_data[i] = data_array[i];
  }
  delete[] data_array;
  data_array = new_data;
}

void Array::PushItem(unsigned char t) {
  if (capacity == size_array) {
    Resize(capacity * 2);
  }
  data_array[size_array++] = t;
}

void Array::Destroy() {
  size_array = 0;
  capacity = 0;
  delete[] data_array;
  data_array = nullptr;
}

void Array::PopItem() {
  if (size_array) {
    --size_array;
  }
}

Array::~Array() noexcept { Destroy(); }
