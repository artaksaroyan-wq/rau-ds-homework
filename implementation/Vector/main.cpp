#include "Vector.h"
#include <cassert>
#include <iostream>

// Реализуйте методы Vector<T>:
//   1. Vector()                        - конструктор по умолчанию
//   2. ~Vector()                       - деструктор
//   3. Vector(const Vector& other)     - конструктор копирования
//   4. operator=(const Vector& other)  - оператор присваивания
//   5. push_back(const T& x)           - добавить в конец
//   6. pop_back()                      - удалить с конца
//   7. operator[](int index)           - доступ по индексу
//   8. back()                          - последний элемент
//   9. insert(int pos, const T& val)   - вставить
//  10. erase(int pos)                  - удалить
//  11. swap(Vector& other)             - обменять содержимое
//  12. clear()                         - очистить
//  13. resize(int new_size)            - изменить размер
//  14. front()                         - первый элемент
//
// Напишите для каждой функции один тест:
//   void test_<название_функции>() { ... }
//
// Каждый тест должен проверять:
//   - Нормальный случай
//   - Граничные случаи

void test_push_back() {
    Vector<int> v;

    // Нормальный случай
    v.push_back(5);
    assert(v.size() == 1);
    assert(v[0] == 5);

    v.push_back(10);
    v.push_back(15);
    assert(v.size() == 3);
    assert(v.back() == 15);

    std::cout << "test_push_back passed" << std::endl;
}

void test_pop_back() {
    Vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.pop_back();
    assert(v.size() == 1);
    assert(v.back() == 1);
    std::cout << "test_pop_back passed" << std::endl;
}

void test_operator_bracket() {
    Vector<int> v;
    v.push_back(10);
    v.push_back(20);
    assert(v[0] == 10);
    assert(v[1] == 20);
    std::cout << "test_operator_bracket passed" << std::endl;
}

void test_back() {
    Vector<int> v;
    v.push_back(42);
    assert(v.back() == 42);
    std::cout << "test_back passed" << std::endl;
}

void test_front() {
    Vector<int> v;
    v.push_back(42);
    v.push_back(100);
    assert(v.front() == 42);
    std::cout << "test_front passed" << std::endl;
}

void test_insert() {
    Vector<int> v;
    v.push_back(1);
    v.push_back(3);
    v.insert(1, 2);
    assert(v.size() == 3);
    assert(v[1] == 2);
    std::cout << "test_insert passed" << std::endl;
}

void test_erase() {
    Vector<int> v;
    v.push_back(10);
    v.push_back(20);
    v.erase(0);
    assert(v.size() == 1);
    assert(v[0] == 20);
    std::cout << "test_erase passed" << std::endl;
}

void test_swap() {
    Vector<int> v1;
    v1.push_back(1);
    Vector<int> v2;
    v2.push_back(2);
    v1.swap(v2);
    assert(v1[0] == 2);
    assert(v2[0] == 1);
    std::cout << "test_swap passed" << std::endl;
}

void test_clear() {
    Vector<int> v;
    v.push_back(1);
    v.clear();
    assert(v.empty() == true);
    std::cout << "test_clear passed" << std::endl;
}

void test_resize() {
    Vector<int> v;
    v.push_back(5);
    v.resize(3);
    assert(v.size() == 3);
    std::cout << "test_resize passed" << std::endl;
}

void test_copy_constructor() {
    Vector<int> v1;
    v1.push_back(10);
    Vector<int> v2 = v1;
    assert(v2.size() == 1);
    assert(v2[0] == 10);
    std::cout << "test_copy_constructor passed" << std::endl;
}

void test_assignment_operator() {
    Vector<int> v1;
    v1.push_back(5);
    Vector<int> v2;
    v2 = v1;
    assert(v2.size() == 1);
    assert(v2[0] == 5);
    std::cout << "test_assignment_operator passed" << std::endl;
}

int main() {
    std::cout << "Running Vector tests" << std::endl;

    test_push_back();
    test_pop_back();
    test_operator_bracket();
    test_back();
    test_front();
    test_insert();
    test_erase();
    test_swap();
    test_clear();
    test_resize();
    test_copy_constructor();
    test_assignment_operator();

    std::cout << "All tests passed" << std::endl;
    return 0;
}