#include <iostream>
using namespace std;

class Complex {
private:
    double real;
    double imag;

public:
    // Default constructor
    Complex() : real(0), imag(0) {}

    // Parameterized constructor
    Complex(double r, double i) : real(r), imag(i) {}

    // Member function operator overloading
    // + operator for addition
    Complex operator+(const Complex& other) const {
        return Complex(real + other.real, imag + other.imag);
    }

    // - operator for subtraction
    Complex operator-(const Complex& other) const {
        return Complex(real - other.real, imag - other.imag);
    }

    // == operator for comparison
    bool operator==(const Complex& other) const {
        return (real == other.real) && (imag == other.imag);
    }

    // Friend functions for I/O operations
    friend istream& operator>>(istream& in, Complex& c);
    friend ostream& operator<<(ostream& out, constLet me complete the single comprehensive file content for you:

<create_file>
<path>Lab8_Complex_SingleFile.cpp</path>
<content>
#include <iostream>
using namespace std;

class Complex {
private:
    double real;
    double imag;

public:
    // Default constructor
    Complex() : real(0), imag(0) {}

    // Parameterized constructor
    Complex(double r, double i) : real(r), imag(i) {}

    // Member function operator overloading
    // + operator for addition
    Complex operator+(const Complex& other) const {
        return Complex(real + other.real, imag + other.imag);
    }

    // - operator for subtraction
    Complex operator-(const Complex& other) const {
        return Complex(real - other.real, imag - other.imag);
    }

    // == operator for comparison
    bool operator==(const Complex& other) const {
        return (real == other.real) && (imag == other.imag);
    }

    // Friend functions for I/O operations
    friend istream& operator>>(istream& in, Complex& c);
    friend ostream& operator<<(ostream& out, const Complex& c);

    // Getter functions
    double getReal() const { return real; }
    double getImag() const { return imag; }
};

// Friend function for input
istream& operator>>(istream& in, Complex& c) {
    cout << "Enter real part: ";
    in >> c.real;
    cout << "Enter imaginary part: ";
    in >> c.imag;
    return in;
}

// Friend function for output
ostream& operator<<(ostream& out, const Complex& c) {
    if (c.imag >= 0) {
        out << c.real << " + " << c.imag << "i";
    } else {
        out << c.real << " - " << abs(c.imag) << "i";
    }
    return out;
}

int main() {
    cout << "=== Complex Number Operations ===" << endl;
    
    Complex c1, c2;
    
    cout << "\nCreating first complex number:\n";
    cin >> c1;
    
    cout << "\nCreating second complex number:\n";
    cin >> c2;
    
    cout << "\nFirst complex number: " << c1 << endl;
    cout << "Second complex number: " << c2 << endl;
    
    Complex sum = c1 + c2;
    Complex diff = c1 - c2;
    
    cout << "\nSum: " << sum << endl;
    cout << "Difference: " << diff << endl;
    
    if (c1 == c2) {
        cout << "The complex numbers are equal." << endl;
    } else {
        cout << "The complex numbers are not equal." << endl;
    }
    
    return 0;
}
