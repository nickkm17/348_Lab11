#include "Matrix.h"
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

// Default constructor
Matrix::Matrix() {
    size = 0;
    data = nullptr;
}

// Constructor with size
Matrix::Matrix(int n) {
    size = n;
    data = new int*[size];
    for (int i = 0; i < size; i++) {
        data[i] = new int[size];
        for (int j = 0; j < size; j++)
            data[i][j] = 0;
    }
}

// Copy constructor
Matrix::Matrix(const Matrix& other) {
    size = other.size;
    data = new int*[size];
    for (int i = 0; i < size; i++) {
        data[i] = new int[size];
        for (int j = 0; j < size; j++)
            data[i][j] = other.data[i][j];
    }
}

// Assignment operator
Matrix& Matrix::operator=(const Matrix& other) {
    if (this == &other)
        return *this;

    if (data != nullptr) {
        for (int i = 0; i < size; i++)
            delete[] data[i];
        delete[] data;
    }

    size = other.size;
    data = new int*[size];
    for (int i = 0; i < size; i++) {
        data[i] = new int[size];
        for (int j = 0; j < size; j++)
            data[i][j] = other.data[i][j];
    }

    return *this;
}

// Destructor
Matrix::~Matrix() {
    if (data != nullptr) {
        for (int i = 0; i < size; i++)
            delete[] data[i];
        delete[] data;
    }
}


void Matrix::readFromFile(const char* filename) {
    ifstream fin(filename);
    if (!fin) return;
    readFromStream(fin);
}

// Read matrix from stream (used for A and B)
void Matrix::readFromStream(std::istream& in) {

    // read size if object not yet built
    if (size == 0)
        in >> size;

    // allocate memory
    data = new int*[size];
    for (int i = 0; i < size; i++)
        data[i] = new int[size];

    // read values
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            in >> data[i][j];
}

void Matrix::print() const {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++)
            cout << setw(4) << data[i][j];
        cout << endl;
    }
}

Matrix Matrix::operator+(const Matrix& other) const {
    Matrix result(size);
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            result.data[i][j] = data[i][j] + other.data[i][j];
    return result;
}

Matrix Matrix::operator*(const Matrix& other) const {
    Matrix result(size);
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            for (int k = 0; k < size; k++)
                result.data[i][j] += data[i][k] * other.data[k][j];
    return result;
}

int Matrix::sumMainDiagonal() const {
    int sum = 0;
    for (int i = 0; i < size; i++)
        sum += data[i][i];
    return sum;
}

int Matrix::sumSecondaryDiagonal() const {
    int sum = 0;
    for (int i = 0; i < size; i++)
        sum += data[i][size - 1 - i];
    return sum;
}

void Matrix::swapRows(int r1, int r2) {
    if (r1 < 0 || r2 < 0 || r1 >= size || r2 >= size)
        return;
    for (int j = 0; j < size; j++)
        std::swap(data[r1][j], data[r2][j]);
}

void Matrix::swapCols(int c1, int c2) {
    if (c1 < 0 || c2 < 0 || c1 >= size || c2 >= size)
        return;
    for (int i = 0; i < size; i++)
        std::swap(data[i][c1], data[i][c2]);
}

void Matrix::updateValue(int r, int c, int value) {
    if (r < 0 || c < 0 || r >= size || c >= size)
        return;
    data[r][c] = value;
}

