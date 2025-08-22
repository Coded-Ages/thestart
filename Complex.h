#ifndef COMPLEX_H
#define COMPLEX_H

#include <iostream>
using namespace std;

class Complex {
private:
    double real;
    double imag;

public:
    // Default constructor
    Complex();
    
    // Parameterized constructor
    Complex(double r, double i);
    
    // Member function operator overloading
    Complex operator+(const Complex& other) const;
    Complex operator-(const Complex& other) const;
    bool operator==(const Complex& other) const;
    
    // Friend functions for I/O operations
    friend istream& operator>>(istream& in, Complex& c);
    friend ostream& operator<<(ostream& out, const Complex& c);
    
    // Getter functions
    double getReal() const;
    double getImag() const;
};

#endif
