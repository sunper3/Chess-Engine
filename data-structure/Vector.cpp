#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
template <typename T> class Vector {
public:
  Vector() : size{0}, capacity{0} {}
  Vector(size_t n, T val) : size{0}, capacity{0} {
    for (int i = 0; i < n; i++) {
      push(val);
    }
  }
  T pop() {
    if (size == 0) {
      throw std::out_of_range("Vector is empty.");
    }
    size--;
    return data[size];
  }
  void push(T &val) {
    if (size == capacity) {
      reserve(capacity == 0 ? 1 : capacity * 2);
    }
    data[size] = val;
    size++;
  }

  T &operator[](size_t i) {
    if (i >= size || i < 0) {
      throw std::out_of_range("index out of bound.");
    }
    return data[i];
  }

  void reserve(size_t new_capacity) {

    if (new_capacity <= capacity)
      return;

    T *new_data = new T[new_capacity];

    for (size_t i = 0; i < size; i++) {
      new_data[i] = std::move(data[i]);
    }
    delete[] data;

    data = new_data;
    capacity = new_capacity;
  }

private:
  size_t size;
  size_t capacity;
  T *data;
};

int main() {

  Vector<int> nums(5, 10);
  for (int i = 0; i < 5; i++) {
    std::cout << nums[i];
  }

  return 0;
}