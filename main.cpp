#include <iostream>
#include <fstream>
#include "Matrix.h"
using namespace std;

int main() {
    ifstream fin("input.txt");
    if (!fin) {
        cout << "Error: input.txt not found.\n";
        return 1;
    }

    int n;
    fin >> n;

    // Build matrices of correct size
    Matrix A(n), B(n);

    // Read matrix A
    A.readFromStream(fin);

    // Read matrix B
    B.readFromStream(fin);

    fin.close();

    cout << "Matrix A:\n";
    A.print();

    cout << "\nMatrix B:\n";
    B.print();

    cout << "\nA + B:\n";
    Matrix C = A + B;
    C.print();

    cout << "\nA * B:\n";
    Matrix D = A * B;
    D.print();

    cout << "\nMain diagonal sum of A: "
         << A.sumMainDiagonal() << endl;

    cout << "Secondary diagonal sum of A: "
         << A.sumSecondaryDiagonal() << endl;

    cout << "\nSwap rows 0 and 1 (pass by value):\n";
    Matrix tempA = A;   // pass by value
    tempA.swapRows(0, 1);
    tempA.print();

    cout << "\nUpdate A[0][0] to 100:\n";
    Matrix tempA2 = A;  // original must remain unchanged
    tempA2.updateValue(0, 0, 100);
    tempA2.print();

    return 0;
}

