#ifndef ARRAY_H
#define ARRAY_H

#include <string>

class Array {
protected:
    static const int MAX_SIZE = 100; 
    int arr[MAX_SIZE];               
    int count;                   

    void rangeCheck(int index) const; 

public:
    Array();
    Array(int n, int initial = 0);
    virtual ~Array() {}

    int operator[](int index) const;
    virtual void setElement(int index, int value);
    int getCount() const;
    virtual operator std::string() const;
};

#endif 