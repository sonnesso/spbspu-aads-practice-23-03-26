#include "vector-top-it.hpp"
#include <iostream>

using topit::Vector;

bool test1() {
  Vector< int > v;
  return v.isEmpty();
}

bool test2() {
  Vector< int > v;
  return v.getSize() == 0;
}

bool test3() {
  constexpr size_t size = 3ull;
  Vector< int > v(size, 0);
  return v.getSize() == size;
}

bool test4() {
  constexpr size_t size = 3ull;
  Vector< int > v(size, 1);
  try {
    int value = v.at(0);
    return value == 1;
  } catch (...) {
    return false;
  }
}

bool test5() {
  constexpr size_t size = 3ull;
  Vector< int > v(size, 0);
  try {
    v.at(size + 10);
    return false;
  } catch (const std::out_of_range&) {
    return true;
  } catch (...) {
    return false;
  }
}

bool test6() {
  constexpr size_t size = 3ull;
  Vector< int > v(size, 1);
  try {
    const int& value = v.at(0);
    return value == 1;
  } catch (...) {
    return false;
  }
}

bool test7() {
  constexpr size_t size = 3ull;
  Vector< int > v(size, 0);
  try {
    v.at(size + 10);
    return false;
  } catch (const std::out_of_range&) {
    return true;
  } catch (...) {
    return false;
  }
}

// тесты на pushBack, operator[], getCapacity, сравнение??
bool test8_pushBack_empty() {
  Vector< int > v;
  v.pushBack(42);
  return v.getSize() == 1 && v.getCapacity() >= 1 && v[0] == 42;
}

bool test9_pushBack_multiple() {
  Vector< int > v;
  for (int i = 0; i < 10; ++i)
    v.pushBack(i);
  if (v.getSize() != 10) return false;
  for (int i = 0; i < 10; ++i)
    if (v[i] != i) return false;
  return true;
}

bool test10_pushBack_capacity_doubling() {
  Vector< int > v;
  v.pushBack(1);
  if (v.getCapacity() != 1) return false;
  v.pushBack(2);
  if (v.getCapacity() != 2) return false;
  v.pushBack(3);
  if (v.getCapacity() != 4) return false;
  v.pushBack(4);
  if (v.getCapacity() != 4) return false;
  v.pushBack(5);
  if (v.getCapacity() != 8) return false;
  return true;
}

bool test11_operator_square_brackets() {
  Vector< int > v(3, 0);
  v[1] = 99;
  return v[0] == 0 && v[1] == 99 && v[2] == 0;
}

bool test12_getCapacity_initial() {
  Vector< int > v;
  return v.getCapacity() == 0;
}

bool test13_getCapacity_after_construction() {
  Vector< int > v(5);
  return v.getCapacity() == 5;
}

bool test14_operator_eq_and_neq() {
  Vector< int > a(3, 1);
  Vector< int > b(3, 1);
  Vector< int > c(3, 2);
  Vector< int > d(2, 1);

  return (a == b) && !(a != b) &&
         (a != c) && !(a == c) &&
         (a != d) && !(a == d);
}

int main() {
  using test_f = bool(*)();
  using case_t = std::pair< test_f, const char* >;

  case_t tests[] = {
    // исходные тесты
    {test1, "Default constructed vector must be empty"},
    {test2, "Default constructed vector size is zero"},
    {test3, "Vector constructed with size has non-zero size"},
    {test4, "In range access does not generate exceptions"},
    {test5, "Out of range access generates std::out_of_range exception"},
    {test6, "In range access for const vector: same as non-const"},
    {test7, "Out of range access for const vector: same as non-const"},
    // новые
    {test8_pushBack_empty, "pushBack on empty vector adds element and updates size/capacity"},
    {test9_pushBack_multiple, "pushBack preserves order and values after several additions"},
    {test10_pushBack_capacity_doubling, "pushBack doubles capacity when needed (0->1->2->4->8)"},
    {test11_operator_square_brackets, "operator[] allows reading and writing elements"},
    {test12_getCapacity_initial, "getCapacity returns 0 for default constructed vector"},
    {test13_getCapacity_after_construction, "getCapacity equals size after Vector(n)"},
    {test14_operator_eq_and_neq, "operator== and operator!= work correctly"}
  };

  size_t count = sizeof(tests) / sizeof(case_t);
  std::cout << std::boolalpha;

  size_t success = 0;
  for (size_t i = 0; i < count; ++i) {
    bool res = tests[i].first();
    if (res) ++success;
    std::cout << res << ": " << tests[i].second << '\n';
  }

  std::cout << "summary: " << success << " of " << count << " tests passed.\n";
  return (success == count) ? 0 : 1;
}
