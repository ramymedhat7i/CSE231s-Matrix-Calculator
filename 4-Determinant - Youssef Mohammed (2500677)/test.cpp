// Tests for row operations and determinant
#define main calculatorMain
#include "ASU_PROGRAMMING_CODE.cpp"
#undef main

int main() {
    // the matrix [4 3;2 1]
    Matrix a = createMatrix(2, 2);
    a[0][0] = 4; a[0][1] = 3;
    a[1][0] = 2; a[1][1] = 1;

    cout << "divideRow, expected [2 1.5]" << endl;
    printMatrix(Matrix(1, divideRow(a[0], 2)));

    cout << "subtractRows, expected [0 1]" << endl;
    printMatrix(Matrix(1, subtractRows(a[0], a[1], 2)));

    cout << "findPivotRow, expected 0" << endl;
    cout << findPivotRow(a, 0) << endl;

    cout << "findDeterminant, expected -2" << endl;
    findDeterminant(a).print();
    cout << endl;

    return 0;
}
