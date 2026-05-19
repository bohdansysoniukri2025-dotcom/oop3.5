#include "Money.h"
#include <cstdlib>
#include <algorithm>

Money::Money() : Array() {}

Money::Money(int n, int initial) : Array() {
    if (n < 0 || n > MAX_SIZE) {
        std::cerr << "Помилка Money: Розмір має бути від 0 до 100!" << std::endl;
        std::exit(1);
    }
    if (initial < 0 || initial > 9) {
        std::cerr << "Помилка Money: Початкова цифра має бути від 0 до 9!" << std::endl;
        std::exit(1);
    }
    count = n;
    for (int i = 0; i < count; ++i) arr[i] = initial;
}

void Money::setDigit(int index, int digit) {
    if (digit < 0 || digit > 9) {
        std::cerr << "Помилка Money: Значення " << digit << " недопустиме! Дозволено лише цифри 0-9." << std::endl;
        std::exit(1);
    }
    setElement(index, digit);
}

Money::operator std::string() const {
    if (count == 0) return "0.00";
    std::string s = "";
    
    if (count > 2) {
        for (int i = count - 1; i >= 2; --i) {
            s += std::to_string(arr[i]);
        }
    } else {
        s += "0";
    }
    
    s += ".";
    if (count > 1) s += std::to_string(arr[1]); else s += "0";
    if (count > 0) s += std::to_string(arr[0]); else s += "0";
    
    return s;
}

bool Money::operator<(const Money& other) const {
    if (count != other.count) return count < other.count;
    for (int i = count - 1; i >= 0; --i) {
        if (arr[i] != other.arr[i]) return arr[i] < other.arr[i];
    }
    return false;
}

Money Money::operator+(const Money& other) const {
    Money res;
    int max_len = std::max(count, other.count);
    int carry = 0;
    int i = 0;
    
    while (i < max_len || carry > 0) {
        if (i >= MAX_SIZE) {
            std::cerr << "Помилка: Перевищення макс. суми (більше 100 цифр)!" << std::endl;
            std::exit(1);
        }
        int sum = carry;
        if (i < count) sum += arr[i];
        if (i < other.count) sum += other.arr[i];
        
        res.arr[i] = sum % 10;
        carry = sum / 10;
        i++;
    }
    res.count = i;
    return res;
}

Money Money::operator-(const Money& other) const {
    if (*this < other) {
        std::cerr << "Помилка: Неможливо відняти більшу суму від меншої!" << std::endl;
        std::exit(1);
    }
    Money res;
    int borrow = 0;
    res.count = count;
    
    for (int i = 0; i < count; ++i) {
        int diff = arr[i] - borrow;
        if (i < other.count) diff -= other.arr[i];
        
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        res.arr[i] = diff;
    }
    
    while (res.count > 0 && res.arr[res.count - 1] == 0) {
        res.count--;
    }
    return res;
}

Money& Money::operator+=(const Money& other) {
    *this = *this + other;
    return *this;
}

Money& Money::operator=(const Money& other) {
    if (this != &other) {
        count = other.count;
        for (int i = 0; i < MAX_SIZE; ++i) arr[i] = other.arr[i];
    }
    return *this;
}

std::istream& operator>>(std::istream& is, Money& m) {
    std::string s;
    is >> s;
    
    std::string clean = "";
    size_t dot_pos = s.find('.');
    if (dot_pos != std::string::npos) {
        std::string whole = s.substr(0, dot_pos);
        std::string frac = s.substr(dot_pos + 1);
        if (frac.length() == 1) frac += "0";
        if (frac.length() > 2) frac = frac.substr(0, 2);
        clean = whole + frac;
    } else {
        clean = s + "00";
    }
    
    size_t non_zero = clean.find_first_not_of('0');
    if (non_zero != std::string::npos) clean = clean.substr(non_zero);
    else clean = "0";
    
    if (clean == "0") {
        m.count = 0;
        return is;
    }
    
    m.count = clean.length();
    if (m.count > Array::MAX_SIZE) {
        std::cerr << "Помилка вводу: число занадто велике!" << std::endl;
        std::exit(1);
    }
    
    for (int i = 0; i < m.count; ++i) {
        char c = clean[m.count - 1 - i];
        if (c < '0' || c > '9') {
            std::cerr << "Помилка вводу: дозволені лише цифри!" << std::endl;
            std::exit(1);
        }
        m.arr[i] = c - '0';
    }
    return is;
}

std::ostream& operator<<(std::ostream& os, const Money& m) {
    os << std::string(m);
    return os;
}