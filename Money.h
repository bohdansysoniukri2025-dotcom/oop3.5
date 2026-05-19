#ifndef MONEY_H
#define MONEY_H

#include "Array.h"
#include <iostream>
#include <string>

class Money : public Array {
public:
    Money();
    Money(int n, int initial = 0);

    void setDigit(int index, int digit);
    operator std::string() const override;

    bool operator<(const Money& other) const;
    Money operator+(const Money& other) const;
    Money operator-(const Money& other) const;
    Money& operator+=(const Money& other);
    Money& operator=(const Money& other);

    friend std::istream& operator>>(std::istream& is, Money& m);
    friend std::ostream& operator<<(std::ostream& os, const Money& m);
};

#endif // MONEY_H