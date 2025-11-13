#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
using namespace std;

class Matrix {
private:
    int size;
    int** data;

public:
    Matrix();
    Matrix(int n);
    Matrix(const Matrix& other);
    Matrix& operator=(const Matrix& other);
    ~Matrix();

    void readFromFile(const char* filename);

    // ADD THIS:
    void readFromStream(std::istream& in);

    void print() const;
    Matrix operator+(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;
    int sumMainDiagonal() const;
    int sumSecondaryDiagonal() const;
    void swapRows(int r1, int r2);
    void swapCols(int c1, int c2);
    void updateValue(int r, int c, int value);
};

#endif

