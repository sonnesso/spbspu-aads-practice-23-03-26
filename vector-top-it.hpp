#ifndef VECTOR_TOP_IT_HPP
#define VECTOR_TOP_IT_HPP

#include <cstddef>
#include <stdexcept>

namespace topit {

template < class T >
class Vector {
public:
  Vector();
  explicit Vector(size_t n);
  explicit Vector(size_t n, const T& val);
  ~Vector();

  Vector(const Vector&) = delete;
  Vector& operator=(const Vector&) = delete;

  size_t getSize() const noexcept;
  size_t getCapacity() const noexcept;
  bool isEmpty() const noexcept;

  T& operator[](size_t idx) noexcept;
  const T& operator[](size_t idx) const noexcept;
  T& at(size_t idx);
  const T& at(size_t idx) const;

  void pushBack(const T& value);

private:
  T* data_;
  size_t size_;
  size_t capacity_;
};

template < class T >
bool operator==(const Vector< T >& lhs, const Vector< T >& rhs);

template < class T >
bool operator!=(const Vector< T >& lhs, const Vector< T >& rhs);
}

template < class T >
topit::Vector< T >::Vector() : data_(nullptr), size_(0), capacity_(0) {
}

template < class T >
topit::Vector< T >::Vector(size_t n)
  : data_(n ? new T[n] : nullptr)
  , size_(n)
  , capacity_(n) {}

template < class T >
topit::Vector< T >::Vector(size_t n, const T& val)
  : Vector(n)
{
  for (size_t i = 0; i < size_; ++i)
    data_[i] = val;
}

template < class T >
topit::Vector< T >::~Vector() {
  delete[] data_;
}

template < class T >
size_t topit::Vector< T >::getSize() const noexcept {
  return size_;
}

template < class T >
size_t topit::Vector< T >::getCapacity() const noexcept {
  return capacity_;
}

template < class T >
bool topit::Vector< T >::isEmpty() const noexcept {
  return size_ == 0;
}

template < class T >
T& topit::Vector< T >::operator[](size_t idx) noexcept {
  return data_[idx];
}

template < class T >
const T& topit::Vector< T >::operator[](size_t idx) const noexcept {
  return data_[idx];
}

template < class T >
T& topit::Vector< T >::at(size_t idx) {
  if (idx >= size_)
    throw std::out_of_range("vector::at");
  return data_[idx];
}

template < class T >
const T& topit::Vector< T >::at(size_t idx) const {
  if (idx >= size_)
    throw std::out_of_range("vector::at");
  return data_[idx];
}

template < class T >
void topit::Vector< T >::pushBack(const T& value) {
  if (size_ == capacity_) {
    size_t new_cap = (capacity_ == 0) ? 1 : capacity_ * 2;
    T* new_data = new T[new_cap];
    for (size_t i = 0; i < size_; ++i)
      new_data[i] = data_[i];
    delete[] data_;
    data_ = new_data;
    capacity_ = new_cap;
  }
  data_[size_] = value;
  ++size_;
}

template < class T >
bool topit::operator==(const Vector< T >& lhs, const Vector< T >& rhs) {
  if (lhs.getSize() != rhs.getSize()) return false;
  for (size_t i = 0; i < lhs.getSize(); ++i)
    if (lhs[i] != rhs[i]) return false;
  return true;
}

template < class T >
bool topit::operator!=(const Vector< T >& lhs, const Vector< T >& rhs) {
  return !(lhs == rhs);
}

#endif
