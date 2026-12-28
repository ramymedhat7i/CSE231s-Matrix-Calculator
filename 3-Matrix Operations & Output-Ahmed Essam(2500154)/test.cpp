
#define main calculatorMain // hide the calculator’s main
#include "ASU_PROGRAMMING_CODE.cpp"
#undef main

int main() {
    // the matrix [4 3;2 1]
    Matrix a = createMatrix(2, 2);
    a[0][0] = 4; a[0][1] = 3;
    a[1][0] = 2; a[1][1] = 1;

    cout << "Add, expected[8 6;4 2]" << endl;
    printMatrix(addOrSubtract(a, a, "+"));

    cout << "Subtract, expected[0 0;0 0]" << endl;
    printMatrix(addOrSubtract(a, a, "-"));

    cout << "Multiply, expected[22 15;10 7]" << endl;
    printMatrix(multiplyMatrices(a, a));

    cout << "Transpose, expected[4 2;3 1]" << endl;
    printMatrix(transposeMatrix(a));

    cout << "Power 2, expected[22 15;10 7]" << endl;
    printMatrix(powerMatrix(a, 2));

    return 0;
}
