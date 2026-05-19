#include "Array.h"
#include <iostream>
#include <cstdlib>

void Array::rangeCheck(int index) const {
    if (index < 0 || index >= MAX_SIZE) {
        std::cerr << "Помилка: Вихід за межі масиву (індекс " << index << ")!" << std::endl;
        std::exit(1);
    }
}

Array::Array() {
    count = 0;
    for (int i = 0; i < MAX_SIZE; ++i) {
        arr[i] = 0;
    }
}

Array::Array(int n, int initial) {
    if (n < 0 || n > MAX_SIZE) {
        std::cerr << "Помилка: Недопустима кількість елементів масиву!" << std::endl;
        std::exit(1);
    }
    count = n;
    for (int i = 0; i < MAX_SIZE; ++i) {
        if (i < count) {
            arr[i] = initial;
        } else {
            arr[i] = 0;
        }
    }
}

int Array::operator[](int index) const {
    rangeCheck(index);
    return arr[index];
}

void Array::setElement(int index, int value) {
    rangeCheck(index);
    arr[index] = value;
    if (index >= count) count = index + 1; 
}

int Array::getCount() const {
    return count;
}

Array::operator std::string() const {
    if (count == 0) return "Empty Array";
    std::string s = "[";
    for (int i = 0; i < count; ++i) {
        s += std::to_string(arr[i]);
        if (i < count - 1) s += ", ";
    }
    s += "]";
    return s;
}