#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

const int maxSize = 100;
const double tolerance = 0.000001;

void stopWithError() {
    cout << "ERROR" << endl;
    exit(0);
}


double roundNumber(double number) {
    number = round(number * 10000) / 10000;
    if (number == 0) return 0;
    return number;
}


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
        if (imaginary == 0) {
            cout << real;
            return;
        }
        if (real != 0) cout << real;
        if (real != 0 && imaginary > 0) cout << "+";
        if (imaginary == -1) cout << "-";
        else if (imaginary != 1) cout << imaginary;
        cout << "i";
    }
};

typedef vector<ComplexNumber> Row;
typedef vector<Row> Matrix;


string readLine() {
    string line;
    getline(cin, line);
    int length = line.length();
    if (length > 0 && line[length - 1] == '\r') line = line.substr(0, length - 1);
    return line;
}


double textToNumber(string text) {
    int length = text.length(), digits = 0, dots = 0;
    for (int i = 0; i < length; i++) {
        bool isSign = i == 0 && (text[i] == '+' || text[i] == '-');
        if (isdigit(text[i])) digits++;
        else if (text[i] == '.') dots++;
        else if (!isSign) stopWithError();
    }
    if (digits == 0 || dots > 1) stopWithError();
    return stod(text);
}


ComplexNumber textToComplex(string text) {
    if (text == "") stopWithError();
    int last = text.length() - 1;
    if (text[last] != 'i') return ComplexNumber(textToNumber(text), 0);

    text = text.substr(0, last);
    int signPosition = 0;
    for (int i = 1; i < last; i++)
        if (text[i] == '+' || text[i] == '-') signPosition = i;

    string realText = text.substr(0, signPosition);
    string imaginaryText = text.substr(signPosition);
    if (realText == "") realText = "0";
    if (imaginaryText == "" || imaginaryText == "+" || imaginaryText == "-")
        imaginaryText = imaginaryText + "1";
    return ComplexNumber(textToNumber(realText), textToNumber(imaginaryText));
}


Matrix readMatrix() {
    string line = readLine();
    int length = line.length();
    if (length < 3 || line[0] != '[' || line[length - 1] != ']') stopWithError();

    Matrix matrix;
    Row currentRow;
    string numberText = "";
    for (int i = 1; i < length; i++) {
        bool endOfRow = line[i] == ';' || i == length - 1;
        if (line[i] == ' ' || endOfRow) {
            currentRow.push_back(textToComplex(numberText));
            numberText = "";
        } else {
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


Matrix createMatrix(int rows, int columns) {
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


Row divideRow(Row row, ComplexNumber number) {
    int size = row.size();
    for (int i = 0; i < size; i++) row[i] = row[i].divide(number);
    return row;
}


Row subtractRows(Row row, Row otherRow, ComplexNumber factor) {
    int size = row.size();
    for (int i = 0; i < size; i++) row[i] = row[i].subtract(factor.multiply(otherRow[i]));
    return row;
}


int findPivotRow(Matrix matrix, int column) {
    int size = matrix.size();
    for (int row = column; row < size; row++)
        if (!matrix[row][column].isZero()) return row;
    return -1;
}


ComplexNumber findDeterminant(Matrix matrix) {
    if (!isSquare(matrix)) stopWithError();
    int size = matrix.size();
    ComplexNumber determinant(1, 0);
    for (int column = 0; column < size; column++) {
        int pivotRow = findPivotRow(matrix, column);
        if (pivotRow == -1) return ComplexNumber(0, 0);
        if (pivotRow != column) {
            swap(matrix[pivotRow], matrix[column]);
            determinant = determinant.multiply(ComplexNumber(-1, 0));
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
        if (pivotRow == -1) stopWithError();
        swap(matrix[pivotRow], matrix[column]);
        swap(inverse[pivotRow], inverse[column]);

        ComplexNumber pivot = matrix[column][column];
        matrix[column] = divideRow(matrix[column], pivot);
        inverse[column] = divideRow(inverse[column], pivot);

        for (int row = 0; row < size; row++) {
            if (row == column) continue;
            ComplexNumber factor = matrix[row][column];
            matrix[row] = subtractRows(matrix[row], matrix[column], factor);
            inverse[row] = subtractRows(inverse[row], inverse[column], factor);
        }
    }
    return inverse;
}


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
    Matrix first = readMatrix();
    string operation = readLine();

    if (operation == "+" || operation == "-") printMatrix(addOrSubtract(first, readMatrix(), operation));
    else if (operation == "*") printMatrix(multiplyMatrices(first, readMatrix()));
    else if (operation == "/") printMatrix(multiplyMatrices(first, findInverse(readMatrix())));
    else if (operation == "I") printMatrix(findInverse(first));
    else if (operation == "T") printMatrix(transposeMatrix(first));
    else if (operation == "^") printMatrix(powerMatrix(first, textToNumber(readLine())));
    else if (operation == "D") {
        findDeterminant(first).print();
        cout << endl;
    }
    else stopWithError();
    return 0;
}
