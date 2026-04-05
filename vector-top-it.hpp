#ifndef VECTOR_HPP
#define VECTOR_HPP

#include <cstddef>
#include <stdexcept>

namespace topit {
  template < class T >
  class Vector {
    public:
      class iter;
      class const_iter;

      Vector();
      Vector(size_t n, const T& val);
      ~Vector();

      Vector(const Vector& rhs);
      Vector& operator=(const Vector& rhs);
      Vector(Vector&& rhs) noexcept;
      Vector& operator=(Vector&& rhs) noexcept;
      void swap(Vector& rhs) noexcept;

      bool isEmpty() const noexcept;
      size_t getSize() const noexcept;
      size_t getCapacity() const noexcept;

      T& operator[](size_t idx) noexcept;
      const T& operator[](size_t idx) const noexcept;
      T& at(size_t idx);
      const T& at(size_t idx) const;

      void pushBack(const T& val);
      void pushFront(const T& val);

      void insert(size_t pos, const T& val);
      void insert(size_t pos, const Vector& rhs, size_t beg, size_t end);
      void erase(size_t pos);

      iter begin() noexcept;
      const_iter begin() const noexcept;
      const_iter cbegin() const noexcept;
      iter end() noexcept;
      const_iter end() const noexcept;
      const_iter cend() const noexcept;

      iter insert(iter pos, const T& val);
      iter insert(const_iter pos, const T& val);
      template < class InputIt >
      iter insert(iter pos, InputIt first, InputIt last);

      iter erase(iter pos);
      iter erase(const_iter pos);
      iter erase(iter first, iter last);
    private:
      T* data_;
      size_t size_;
      size_t capacity_;

      explicit Vector(size_t n);
      size_t index_of(const_iter it) const;
  };

  template < class T >
  class Vector< T >::iter {
    public:
      iter(T* ptr = nullptr) : ptr_(ptr) {}

      T& operator*() const { return *ptr_; }
      T* operator->() const { return ptr_; }

      iter& operator++() { ++ptr_; return *this; }
      iter operator++(int) { iter tmp = *this; ++ptr_; return tmp; }
      iter& operator--() { --ptr_; return *this; }
      iter operator--(int) { iter tmp = *this; --ptr_; return tmp; }

      iter& operator+=(ptrdiff_t n) { ptr_ += n; return *this; }
      iter& operator-=(ptrdiff_t n) { ptr_ -= n; return *this; }

      ptrdiff_t operator-(const iter& other) const { return ptr_ - other.ptr_; }

      bool operator==(const iter& other) const { return ptr_ == other.ptr_; }
      bool operator!=(const iter& other) const { return ptr_ != other.ptr_; }
    private:
      T* ptr_;
  };

  template < class T >
  Vector< T >::iter operator+(Vector< T >::iter it, ptrdiff_t n) {
    it += n;
    return it;
  }

  template < class T >
  Vector< T >::iter operator+(ptrdiff_t n, Vector< T >::iter it) {
    it += n;
    return it;
  }

  template < class T >
  Vector< T >::iter operator-(Vector< T >::iter it, ptrdiff_t n) {
    it -= n;
    return it;
  }

  template < class T >
  class Vector< T >::const_iter {
    public:
      const_iter(const T* ptr = nullptr) : ptr_(ptr) {}
      const_iter(const iter& it) : ptr_(it.ptr_) {}

      const T& operator*() const { return *ptr_; }
      const T* operator->() const { return ptr_; }

      const_iter& operator++() { ++ptr_; return *this; }
      const_iter operator++(int) { const_iter tmp = *this; ++ptr_; return tmp; }
      const_iter& operator--() { --ptr_; return *this; }
      const_iter operator--(int) { const_iter tmp = *this; --ptr_; return tmp; }

      const_iter& operator+=(ptrdiff_t n) { ptr_ += n; return *this; }
      const_iter& operator-=(ptrdiff_t n) { ptr_ -= n; return *this; }

      ptrdiff_t operator-(const const_iter& other) const { return ptr_ - other.ptr_; }

      bool operator==(const const_iter& other) const { return ptr_ == other.ptr_; }
      bool operator!=(const const_iter& other) const { return ptr_ != other.ptr_; }
    private:
      const T* ptr_;
  };

  template < class T >
  Vector< T >::const_iter operator+(Vector< T >::const_iter it, ptrdiff_t n) {
    it += n;
    return it;
  }

  template < class T >
  Vector< T >::const_iter operator+(ptrdiff_t n, Vector< T >::const_iter it) {
    it += n;
    return it;
  }

  template < class T >
  Vector< T >::const_iter operator-(Vector< T >::const_iter it, ptrdiff_t n) {
    it -= n;
    return it;
  }

  template < class T >
  Vector< T >::Vector() : data_(nullptr), size_(0), capacity_(0) {}

  template < class T >
  Vector< T >::Vector(size_t n) : data_(n ? new T[n] : nullptr), size_(n), capacity_(n) {}

  template < class T >
  Vector< T >::Vector(size_t n, const T& val) : Vector(n) {
    for (size_t i = 0; i < size_; ++i)
      data_[i] = val;
  }

  template < class T >
  Vector< T >::~Vector() {
    delete[] data_;
  }

  template < class T >
  Vector< T >::Vector(const Vector& rhs) : Vector(rhs.getSize()) {
    for (size_t i = 0; i < size_; ++i)
      data_[i] = rhs.data_[i];
  }

  template < class T >
  Vector< T >& Vector< T >::operator=(const Vector& rhs) {
    if (this == &rhs)
      return *this;
    Vector cpy(rhs);
    swap(cpy);
    return *this;
  }

  template < class T >
  Vector< T >::Vector(Vector&& rhs) noexcept
    : data_(rhs.data_), size_(rhs.size_), capacity_(rhs.capacity_) {
    rhs.data_ = nullptr;
    rhs.size_ = 0;
    rhs.capacity_ = 0;
  }

  template < class T >
  Vector< T >& Vector< T >::operator=(Vector&& rhs) noexcept {
    if (this == &rhs)
      return *this;
    Vector cpy(std::move(rhs));
    swap(cpy);
    return *this;
  }

  template < class T >
  void Vector< T >::swap(Vector& rhs) noexcept {
    T* tmp_data = data_;
    data_ = rhs.data_;
    rhs.data_ = tmp_data;

    size_t tmp_size = size_;
    size_ = rhs.size_;
    rhs.size_ = tmp_size;

    size_t tmp_cap = capacity_;
    capacity_ = rhs.capacity_;
    rhs.capacity_ = tmp_cap;
  }

  template < class T >
  bool Vector< T >::isEmpty() const noexcept {
    return size_ == 0;
  }

  template < class T >
  size_t Vector< T >::getSize() const noexcept {
    return size_;
  }

  template < class T >
  size_t Vector< T >::getCapacity() const noexcept {
    return capacity_;
  }

  template < class T >
  T& Vector< T >::operator[](size_t idx) noexcept {
    return data_[idx];
  }

  template < class T >
  const T& Vector< T >::operator[](size_t idx) const noexcept {
    return data_[idx];
  }

  template < class T >
  T& Vector< T >::at(size_t idx) {
    if (idx >= size_)
      throw std::out_of_range("vector::at");
    return data_[idx];
  }

  template < class T >
  const T& Vector< T >::at(size_t idx) const {
    if (idx >= size_)
      throw std::out_of_range("vector::at");
    return data_[idx];
  }

  template < class T >
  void Vector< T >::pushBack(const T& val) {
    if (size_ == capacity_) {
      size_t new_cap = (capacity_ == 0) ? 1 : capacity_ * 2;
      T* new_data = new T[new_cap];
      for (size_t i = 0; i < size_; ++i)
        new_data[i] = data_[i];
      delete[] data_;
      data_ = new_data;
      capacity_ = new_cap;
    }
    data_[size_++] = val;
  }

  template < class T >
  void Vector< T >::pushFront(const T& val) {
    Vector cpy(*this);
    Vector res(getSize() + 1);
    res[0] = val;
    for (size_t i = 0; i < getSize(); ++i)
      res[i + 1] = cpy[i];
    swap(res);
  }

  template < class T >
  void Vector< T >::insert(size_t pos, const T& val) {
    if (pos > size_)
      throw std::out_of_range("vector::insert");
    pushBack(val);
    for (size_t i = size_ - 1; i > pos; --i)
      data_[i] = data_[i - 1];
    data_[pos] = val;
  }

  template < class T >
  void Vector< T >::insert(size_t pos, const Vector& rhs, size_t beg, size_t end) {
    if (pos > size_ || beg > end || end > rhs.getSize())
      throw std::out_of_range("vector::insert range");
    size_t count = end - beg;
    for (size_t i = 0; i < count; ++i)
      pushBack(T());
    for (size_t i = size_ - 1; i >= pos + count; --i)
      data_[i] = data_[i - count];
    for (size_t i = 0; i < count; ++i)
      data_[pos + i] = rhs.data_[beg + i];
  }

  template < class T >
  void Vector< T >::erase(size_t pos) {
    if (pos >= size_)
      throw std::out_of_range("vector::erase");
    for (size_t i = pos; i < size_ - 1; ++i)
      data_[i] = data_[i + 1];
    --size_;
  }

  template < class T >
  typename Vector< T >::iter Vector< T >::begin() noexcept {
    return iter(data_);
  }

  template < class T >
  typename Vector< T >::const_iter Vector< T >::begin() const noexcept {
    return const_iter(data_);
  }

  template < class T >
  typename Vector< T >::const_iter Vector< T >::cbegin() const noexcept {
    return const_iter(data_);
  }

  template < class T >
  typename Vector< T >::iter Vector< T >::end() noexcept {
    return iter(data_ + size_);
  }

  template < class T >
  typename Vector< T >::const_iter Vector< T >::end() const noexcept {
    return const_iter(data_ + size_);
  }

  template < class T >
  typename Vector< T >::const_iter Vector< T >::cend() const noexcept {
    return const_iter(data_ + size_);
  }

  template < class T >
  size_t Vector< T >::index_of(const_iter it) const {
    return static_cast<size_t>(it - cbegin());
  }

  template < class T >
  typename Vector< T >::iter Vector< T >::insert(iter pos, const T& val) {
    size_t idx = static_cast<size_t>(pos - begin());
    insert(idx, val);
    return begin() + idx;
  }

  template < class T >
  typename Vector< T >::iter Vector< T >::insert(const_iter pos, const T& val) {
    size_t idx = index_of(pos);
    insert(idx, val);
    return begin() + idx;
  }

  template < class T >
  template < class InputIt >
  typename Vector< T >::iter Vector< T >::insert(iter pos, InputIt first, InputIt last) {
    size_t idx = static_cast<size_t>(pos - begin());
    size_t cnt = 0;
    for (InputIt it = first; it != last; ++it)
      ++cnt;
    InputIt it = first;
    for (size_t i = 0; i < cnt; ++i) {
      insert(idx + i, *it);
      ++it;
    }
    return begin() + idx;
  }

  template < class T >
  typename Vector< T >::iter Vector< T >::erase(iter pos) {
    size_t idx = static_cast<size_t>(pos - begin());
    erase(idx);
    return begin() + idx;
  }

  template < class T >
  typename Vector< T >::iter Vector< T >::erase(const_iter pos) {
    size_t idx = index_of(pos);
    erase(idx);
    return begin() + idx;
  }

  template < class T >
  typename Vector< T >::iter Vector< T >::erase(iter first, iter last) {
    size_t f = static_cast<size_t>(first - begin());
    size_t l = static_cast<size_t>(last - begin());
    size_t cnt = l - f;
    for (size_t i = f; i < size_ - cnt; ++i)
      data_[i] = data_[i + cnt];
    size_ -= cnt;
    return begin() + f;
  }

  template < class T >
  bool operator==(const Vector< T >& lhs, const Vector< T >& rhs) {
    if (lhs.getSize() != rhs.getSize())
      return false;
    for (size_t i = 0; i < lhs.getSize(); ++i)
      if (lhs[i] != rhs[i])
        return false;
    return true;
  }

  template < class T >
  bool operator!=(const Vector< T >& lhs, const Vector< T >& rhs) {
    return !(lhs == rhs);
  }
}
#endif
