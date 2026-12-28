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

// ==================== Input ====================
string readLine() {
    string line;
    getline(cin, line);
    int length = line.length();
    if (length > 0 && line[length - 1] == '\r') line = line.substr(0, length - 1);  // Windows files
    return line;
}

// checks that the text is a correct number, then converts it
double textToNumber(string text) {
    int length = text.length(), digits = 0, dots = 0;
    for (int i = 0; i < length; i++) {
        bool isSign = i == 0 && (text[i] == '+' || text[i] == '-');
        if (isdigit(text[i])) digits++;
        else if (text[i] == '.') dots++;
        else if (!isSign) stopWithError();
    }
    if (digits == 0 || dots > 1) stopWithError();
    return stod(text);                              // string to double
}

// turns a text like 3, 2i or 4-5i into a complex number
ComplexNumber textToComplex(string text) {
    if (text == "") stopWithError();
    int last = text.length() - 1;
    if (text[last] != 'i') return ComplexNumber(textToNumber(text), 0);

    text = text.substr(0, last);                    // remove the i
    int signPosition = 0;                           // where the imaginary part starts
    for (int i = 1; i < last; i++)
        if (text[i] == '+' || text[i] == '-') signPosition = i;

    string realText = text.substr(0, signPosition);
    string imaginaryText = text.substr(signPosition);
    if (realText == "") realText = "0";
    if (imaginaryText == "" || imaginaryText == "+" || imaginaryText == "-")
        imaginaryText = imaginaryText + "1";
    return ComplexNumber(textToNumber(realText), textToNumber(imaginaryText));
}

// reads a matrix like [1 2;3 4]
Matrix readMatrix() {
    string line = readLine();
    int length = line.length();
    if (length < 3 || line[0] != '[' || line[length - 1] != ']') stopWithError();

    Matrix matrix;
    Row currentRow;
    string numberText = "";
    for (int i = 1; i < length; i++) {
        bool endOfRow = line[i] == ';' || i == length - 1;
        if (line[i] == ' ' || endOfRow) {           // a number has ended
            currentRow.push_back(textToComplex(numberText));
            numberText = "";
        }
        else {
            numberText = numberText + line[i];
        }
        if (endOfRow) {
            matrix.push_back(currentRow);
            currentRow.clear();
        }
    }

    int rows = matrix.size(), columns = matrix[0].size();
    if (rows > maxSize || columns > maxSize) stopWithError();
    for (int row = 1; row < rows; row++)
        if (matrix[row].size() != matrix[0].size()) stopWithError();
    return matrix;
}

// ==================== Matrix operations ====================
Matrix createMatrix(int rows, int columns) {        // a matrix full of zeros
    return Matrix(rows, Row(columns));
}

bool isSquare(Matrix matrix) {
    return matrix.size() == matrix[0].size();
}

Matrix addOrSubtract(Matrix first, Matrix second, string operation) {
    if (first.size() != second.size() || first[0].size() != second[0].size()) stopWithError();
    int rows = first.size(), columns = first[0].size();
    for (int row = 0; row < rows; row++)
        for (int column = 0; column < columns; column++) {
            if (operation == "+") first[row][column] = first[row][column].add(second[row][column]);
            else first[row][column] = first[row][column].subtract(second[row][column]);
        }
    return first;
}

Matrix multiplyMatrices(Matrix first, Matrix second) {
    if (first[0].size() != second.size()) stopWithError();
    int rows = first.size(), columns = second[0].size(), shared = second.size();
    Matrix result = createMatrix(rows, columns);
    for (int row = 0; row < rows; row++)
        for (int column = 0; column < columns; column++)
            for (int i = 0; i < shared; i++)
                result[row][column] = result[row][column].add(first[row][i].multiply(second[i][column]));
    return result;
}

Matrix transposeMatrix(Matrix matrix) {
    int rows = matrix.size(), columns = matrix[0].size();
    Matrix result = createMatrix(columns, rows);
    for (int row = 0; row < rows; row++)
        for (int column = 0; column < columns; column++)
            result[column][row] = matrix[row][column];
    return result;
}

Matrix powerMatrix(Matrix matrix, double power) {
    if (!isSquare(matrix) || power < 1 || power != (int)power) stopWithError();
    Matrix result = matrix;
    for (int count = 1; count < power; count++) result = multiplyMatrices(result, matrix);
    return result;
}

// ---------- Row operations, used by determinant and inverse ----------
Row divideRow(Row row, ComplexNumber number) {
    int size = row.size();
    for (int i = 0; i < size; i++) row[i] = row[i].divide(number);
    return row;
}

// row - factor * otherRow
Row subtractRows(Row row, Row otherRow, ComplexNumber factor) {
    int size = row.size();
    for (int i = 0; i < size; i++) row[i] = row[i].subtract(factor.multiply(otherRow[i]));
    return row;
}

// first row, from the diagonal down, that is not zero in this column
int findPivotRow(Matrix matrix, int column) {
    int size = matrix.size();
    for (int row = column; row < size; row++)
        if (!matrix[row][column].isZero()) return row;
    return -1;                                      // all of them are zeros
}

// make zeros under the diagonal, then multiply the diagonal values
ComplexNumber findDeterminant(Matrix matrix) {
    if (!isSquare(matrix)) stopWithError();
    int size = matrix.size();
    ComplexNumber determinant(1, 0);
    for (int column = 0; column < size; column++) {
        int pivotRow = findPivotRow(matrix, column);
        if (pivotRow == -1) return ComplexNumber(0, 0);
        if (pivotRow != column) {
            swap(matrix[pivotRow], matrix[column]);
            determinant = determinant.multiply(ComplexNumber(-1, 0));   // swapping flips the sign
        }
        ComplexNumber pivot = matrix[column][column];
        determinant = determinant.multiply(pivot);
        for (int row = column + 1; row < size; row++) {
            ComplexNumber factor = matrix[row][column].divide(pivot);
            matrix[row] = subtractRows(matrix[row], matrix[column], factor);
        }
    }
    return determinant;
}

Matrix findInverse(Matrix matrix) {
    if (!isSquare(matrix)) stopWithError();
    int size = matrix.size();
    Matrix inverse = createMatrix(size, size);
    for (int i = 0; i < size; i++) inverse[i][i] = ComplexNumber(1, 0);

    for (int column = 0; column < size; column++) {
        int pivotRow = findPivotRow(matrix, column);
        if (pivotRow == -1) stopWithError();        // no inverse
        swap(matrix[pivotRow], matrix[column]);
        swap(inverse[pivotRow], inverse[column]);

        ComplexNumber pivot = matrix[column][column];       // make the pivot 1
        matrix[column] = divideRow(matrix[column], pivot);
        inverse[column] = divideRow(inverse[column], pivot);

        for (int row = 0; row < size; row++) {              // make the others 0
            if (row == column) continue;
            ComplexNumber factor = matrix[row][column];
            matrix[row] = subtractRows(matrix[row], matrix[column], factor);
            inverse[row] = subtractRows(inverse[row], inverse[column], factor);
        }
    }
    return inverse;
}

// ==================== Output and main ====================
void printMatrix(Matrix matrix) {
    int rows = matrix.size(), columns = matrix[0].size();
    cout << "[";
    for (int row = 0; row < rows; row++) {
        if (row > 0) cout << ";";
        for (int column = 0; column < columns; column++) {
            if (column > 0) cout << " ";
            matrix[row][column].print();
        }
    }
    cout << "]" << endl;
}




int main() {
    cout.precision(12);

    // 1) Test ComplexNumber::divide
    cout << "=== 1. ComplexNumber::divide ===" << endl;
    ComplexNumber z1(4, 2), z2(1, 1);
    cout << "(4+2i)/(1+i) = ";
    z1.divide(z2).print(); // Expected: 3-i
    cout << "  (Expected: 3-i)" << endl << endl;

    // 2) Test divideRow
    cout << "=== 2. divideRow ===" << endl;
    Row r = { ComplexNumber(4, 2), ComplexNumber(2, 0) };
    Row rDiv = divideRow(r, ComplexNumber(1, 1));
    cout << "Row / (1+i) = [";
    rDiv[0].print();
    cout << " ";
    rDiv[1].print();
    cout << "]  (Expected: [3-i 1-i])" << endl << endl;

    // 3) Test findInverse (Real 2x2) + check A * A^-1 = I
    cout << "=== 3. findInverse (Real 2x2) ===" << endl;
    Matrix A = {
        { ComplexNumber(4, 0), ComplexNumber(7, 0) },
        { ComplexNumber(2, 0), ComplexNumber(6, 0) }
    };
    Matrix invA = findInverse(A);
    cout << "inv(A) = ";
    printMatrix(invA); // Expected: [0.6 -0.7;-0.2 0.4]
    cout << "A * inv(A) = ";
    printMatrix(multiplyMatrices(A, invA)); // Expected: [1 0;0 1]
    cout << endl;

    // 4) Test findInverse (Row swap needed: pivot (0,0) == 0)
    cout << "=== 4. findInverse (Row Swap) ===" << endl;
    Matrix S = {
        { ComplexNumber(0, 0), ComplexNumber(2, 0) },
        { ComplexNumber(1, 0), ComplexNumber(3, 0) }
    };
    cout << "inv(S) = ";
    printMatrix(findInverse(S)); // Expected: [-1.5 1;0.5 0]
    cout << endl;

    // 5) Test findInverse (Complex 2x2)
    cout << "=== 5. findInverse (Complex 2x2) ===" << endl;
    Matrix C = {
        { ComplexNumber(1, 0), ComplexNumber(0, 1) },
        { ComplexNumber(0, 1), ComplexNumber(1, 0) }
    };
    Matrix invC = findInverse(C);
    cout << "inv(C) = ";
    printMatrix(invC); // Expected: [0.5 -0.5i;-0.5i 0.5]
    cout << "C * inv(C) = ";
    printMatrix(multiplyMatrices(C, invC)); // Expected: [1 0;0 1]
    cout << endl;

    // 6) Test findInverse (3x3)
    cout << "=== 6. findInverse (3x3) ===" << endl;
    Matrix M = {
        { ComplexNumber(1, 0), ComplexNumber(2, 0), ComplexNumber(3, 0) },
        { ComplexNumber(0, 0), ComplexNumber(1, 0), ComplexNumber(4, 0) },
        { ComplexNumber(5, 0), ComplexNumber(6, 0), ComplexNumber(0, 0) }
    };
    Matrix invM = findInverse(M);
    cout << "inv(M) = ";
    printMatrix(invM); // Expected: [-24 18 5;20 -15 -4;-5 4 1]
    cout << "M * inv(M) = ";
    printMatrix(multiplyMatrices(M, invM)); // Expected: [1 0 0;0 1 0;0 0 1]
    cout << endl;

    // 7) Test Matrix Divide (P / A = P * inv(A))
    cout << "=== 7. Matrix Divide (P / A) ===" << endl;
    Matrix P = {
        { ComplexNumber(6, 0), ComplexNumber(13, 0) },
        { ComplexNumber(6, 0), ComplexNumber(8, 0) }
    };
    cout << "P / A = ";
    printMatrix(multiplyMatrices(P, findInverse(A))); // Expected: [1 1;2 -1]
    cout << endl;

    return 0;
}
