// EECS 348 Lab 11
// Input: User inputed file of a a matrix size n followed by two n x n matrices
// Output: Matrix addition, multiplication, diagonal sum, row swap, column swap, and element update
// ChatGPT helped with main and the matrix class
// Austin Lin
// Creation date: 11/12/2025

#include <iostream>
#include <fstream>
#include <vector>
#include <stdexcept>
using namespace std;

class Matrix {
private:
    vector<vector<int>> data;
    int n;

public:
    Matrix(int size = 0) : n(size) {
        data.resize(n, vector<int>(n, 0));
    }

    // Read matrix from a file stream
    void readFromFile(ifstream& file) {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                file >> data[i][j];
    }

    void display(const string& name = "Matrix") const {
        cout << name << " (" << n << "x" << n << "):\n";
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++)
                cout << data[i][j] << " ";
            cout << endl;
        }
        cout << endl;
    }

    // Matrix Addition
    Matrix operator+(const Matrix& rhs) const {
        if (n != rhs.n)
            throw runtime_error("Matrix sizes must match for addition.");
        Matrix result(n);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                result.data[i][j] = data[i][j] + rhs.data[i][j];
        return result;
    }

    // Matrix Multiplication
    Matrix operator*(const Matrix& rhs) const {
        if (n != rhs.n)
            throw runtime_error("Matrix sizes must match for multiplication.");
        Matrix result(n);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int sum = 0;
                for (int k = 0; k < n; k++)
                    sum += data[i][k] * rhs.data[k][j];
                result.data[i][j] = sum;
            }
        }
        return result;
    }

    // Diagonal sum
    int diagonalSum() const {
        int sum = 0;
        for (int i = 0; i < n; i++)
            sum += data[i][i] + data[i][n - 1 - i];
        return sum;
    }

    // Swap rows
    Matrix rowSwap(int r1 = 0, int r2 = 1) const {
        if (r1 < 0 || r1 >= n || r2 < 0 || r2 >= n)
            throw runtime_error("Row indices out of range.");
        Matrix copy = *this;
        swap(copy.data[r1], copy.data[r2]);
        return copy;
    }

    // Swap columns
    Matrix colSwap(int c1 = 0, int c2 = 1) const {
        if (c1 < 0 || c1 >= n || c2 < 0 || c2 >= n)
            throw runtime_error("Column indices out of range.");
        Matrix copy = *this;
        for (int i = 0; i < n; i++)
            swap(copy.data[i][c1], copy.data[i][c2]);
        return copy;
    }

    // Update an element
    Matrix update(int r = 0, int c = 0, int value = 100) const {
        if (r < 0 || r >= n || c < 0 || c >= n)
            throw runtime_error("Indices out of range.");
        Matrix copy = *this;
        copy.data[r][c] = value;
        return copy;
    }
};

// Function to choose matrix A or B
int chooseMatrix() {
    int choice;
    while (true) {
        cout << "Choose a matrix (1 = A, 2 = B): ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Enter 1 or 2.\n";
            continue;
        }

        if (choice == 1 || choice == 2)
            return choice;

        cout << "Invalid choice. Enter 1 or 2.\n";
    }
}

// Function to validate integer input
int safeInt(const string& prompt) {
    int val;
    while (true) {
        cout << prompt;
        cin >> val;

        if (!cin.fail())
            return val;

        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Enter an integer.\n";
    }
}

int main() {
    try {
        string filename;
        cout << "Enter input filename: ";
        cin >> filename;

        ifstream file(filename);
        if (!file) {
            cout << "Could not open file.\n";
            return 1;
        }

        int N;
        file >> N;
        if (N <= 0) {
            cout << "Invalid matrix size.\n";
            return 1;
        }

        Matrix A(N), B(N);
        A.readFromFile(file);
        B.readFromFile(file);
        file.close();

        A.display("Matrix A");
        B.display("Matrix B");

        // Addition
        Matrix C = A + B;
        C.display("A + B");

        // Multiplication
        Matrix D = A * B;
        D.display("A * B");

        cout << "Diagonal sum of A = " << A.diagonalSum() << "\n\n";

        // User chooses matrix for row swap
        cout << "\n--- Row Swap Operation ---\n";
        int which = chooseMatrix();
        Matrix target = (which == 1 ? A : B);
        int r1 = safeInt("Enter first row index: ");
        int r2 = safeInt("Enter second row index: ");
        Matrix swappedRow = target.rowSwap(r1, r2);
        swappedRow.display("Result of row swap");

        // User chooses matrix for column swap
        cout << "\n--- Column Swap Operation ---\n";
        which = chooseMatrix();
        target = (which == 1 ? A : B);
        int c1 = safeInt("Enter first column index: ");
        int c2 = safeInt("Enter second column index: ");
        Matrix swappedCol = target.colSwap(c1, c2);
        swappedCol.display("Result of column swap");

        // User chooses matrix to update element
        cout << "\n--- Update Element Operation ---\n";
        which = chooseMatrix();
        target = (which == 1 ? A : B);
        int ur = safeInt("Enter row index: ");
        int uc = safeInt("Enter column index: ");
        int newVal = safeInt("Enter new value: ");
        Matrix updated = target.update(ur, uc, newVal);
        updated.display("Result of update");

    } catch (const exception& e) {
        cout << "ERROR: " << e.what() << endl;
    }

    return 0;
}
