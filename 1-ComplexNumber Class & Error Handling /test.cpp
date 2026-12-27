
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

const int maxSize = 100;            // largest number of rows or columns
const double tolerance = 0.000001;  // smaller values are treated as zero

void stopWithError() {
    cout << "ERROR" << endl;
    exit(0);
}

// round to 4 decimal places
double roundNumber(double number) {
    number = round(number * 10000) / 10000;
    if (number == 0) return 0;      // so we never print -0
    return number;
}

// ==================== The complex number class ====================
class ComplexNumber {
private:
    double realPart, imaginaryPart;

public:
    ComplexNumber(double real = 0, double imaginary = 0) {
        realPart = real;
        imaginaryPart = imaginary;
    }

    ComplexNumber add(ComplexNumber other) {
        return ComplexNumber(realPart + other.realPart, imaginaryPart + other.imaginaryPart);
    }

    ComplexNumber subtract(ComplexNumber other) {
        return ComplexNumber(realPart - other.realPart, imaginaryPart - other.imaginaryPart);
    }

    ComplexNumber multiply(ComplexNumber other) {
        double real = realPart * other.realPart - imaginaryPart * other.imaginaryPart;
        double imaginary = realPart * other.imaginaryPart + imaginaryPart * other.realPart;
        return ComplexNumber(real, imaginary);
    }

    ComplexNumber divide(ComplexNumber other) {
        double bottom = other.realPart * other.realPart + other.imaginaryPart * other.imaginaryPart;
        double real = (realPart * other.realPart + imaginaryPart * other.imaginaryPart) / bottom;
        double imaginary = (imaginaryPart * other.realPart - realPart * other.imaginaryPart) / bottom;
        return ComplexNumber(real, imaginary);
    }

    bool isZero() {
        return fabs(realPart) < tolerance && fabs(imaginaryPart) < tolerance;
    }

    void print() {
        double real = roundNumber(realPart);
        double imaginary = roundNumber(imaginaryPart);
        if (imaginary == 0) {                       // a real number only
            cout << real;
            return;
        }
        if (real != 0) cout << real;
        if (real != 0 && imaginary > 0) cout << "+";
        if (imaginary == -1) cout << "-";           // -i, not -1i
        else if (imaginary != 1) cout << imaginary;
        cout << "i";
    }
};

typedef vector<ComplexNumber> Row;
typedef vector<Row> Matrix;

// ==================== Tests ====================
int passed = 0, total = 0;

void check(string testName, bool isCorrect) {
    total++;
    if (isCorrect) {
        passed++;
        cout << "PASS  " << testName << endl;
    } else {
        cout << "FAIL  " << testName << endl;
    }
}

// two numbers are the same if their difference is zero
bool isSame(ComplexNumber first, ComplexNumber second) {
    return first.subtract(second).isZero();
}

void show(string expected, ComplexNumber number) {
    cout << "should be " << expected << "  ->  ";
    number.print();
    cout << endl;
}

int main() {
    ComplexNumber first(1, 2);      // 1+2i
    ComplexNumber second(3, 1);     // 3+i

    check("add", isSame(first.add(second), ComplexNumber(4, 3)));
    check("subtract", isSame(first.subtract(second), ComplexNumber(-2, 1)));
    check("multiply", isSame(first.multiply(second), ComplexNumber(1, 7)));
    check("divide", isSame(first.divide(second), ComplexNumber(0.5, 0.5)));
    check("different numbers", !isSame(first, second));
    check("isZero with zero", ComplexNumber(0, 0).isZero());
    check("isZero with 1+2i", !first.isZero());
    check("roundNumber", roundNumber(3.14159) == 3.1416);
    cout << passed << " / " << total << " PASS" << endl << endl;

    // test print: the two sides must look the same
    show("4+3i", ComplexNumber(4, 3));
    show("4-i", ComplexNumber(4, -1));
    show("2i", ComplexNumber(0, 2));
    show("5", ComplexNumber(5, 0));

    // last test, because it closes the program
    cout << endl << "stopWithError should print ERROR:" << endl;
    stopWithError();
    return 0;
}
