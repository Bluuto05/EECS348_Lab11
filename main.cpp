// Lab 11 EECS 348
// Lucia Ulate
// main file

#include <iostream>   // Provides input/output stream objects like std::cout and std::cin
#include <fstream>    // Provides file stream classes std::ifstream and std::ofstream
#include <iomanip>    // Provides manipulators like std::setw for formatted output
#include <string>     // Provides the std::string class
#include <cstdlib>    // Provides std::exit and general utilities

// matrix class
class Matrix {
private:
    int n;        // Size of the matrix (number of rows and columns, n x n)
    int** data;   // Pointer to a dynamically allocated 2D array of integers

    // Helper function to allocate memory for an n x n matrix
    void allocate(int size) {
        n = size;                  // Store the size in the member variable
        if (n <= 0) {              // If size is not positive
            data = nullptr;        // Set data pointer to null
            return;                // Exit the function without allocating
        }
        data = new int*[n];        // Allocate an array of int* for the rows
        for (int i = 0; i < n; ++i) { // Loop over each row index
            data[i] = new int[n];  // Allocate an array of n ints for each row
        }
    }

public:
    // Default constructor (creates an empty matrix)
    Matrix() : n(0), data(nullptr) {}   // Initialize size to 0 and data pointer to null

    // Constructor that creates an n x n matrix with given size
    Matrix(int size) : n(0), data(nullptr) {
        allocate(size);                 // Call helper to allocate storage
    }

    // Copy constructor for deep copying another Matrix
    Matrix(const Matrix& other) : n(0), data(nullptr) {
        allocate(other.n);              // Allocate memory with the same size as 'other'
        for (int i = 0; i < n; ++i) {   // Loop through rows
            for (int j = 0; j < n; ++j) { // Loop through columns
                data[i][j] = other.data[i][j]; // Copy each element
            }
        }
    }

    // Copy assignment operator for deep copying
    Matrix& operator=(const Matrix& other) {
        if (this == &other) return *this;   // Guard against self-assignment

        // Free existing memory before reusing this object
        for (int i = 0; i < n; ++i) {       // Loop over current rows
            delete[] data[i];               // Delete each row array
        }
        delete[] data;                      // Delete the array of row pointers

        // Allocate new memory and copy from 'other'
        allocate(other.n);                  // Allocate memory with new size
        for (int i = 0; i < n; ++i) {       // Loop through rows
            for (int j = 0; j < n; ++j) {   // Loop through columns
                data[i][j] = other.data[i][j]; // Copy each element
            }
        }
        return *this;                       // Return reference to this object
    }

    // Destructor to free dynamic memory
    ~Matrix() {
        for (int i = 0; i < n; ++i) {  // Loop through each row
            delete[] data[i];          // Free each row array
        }
        delete[] data;                 // Free the array of row pointers
    }

    // Getter for the size of the matrix
    int size() const { return n; }

    // Read matrix entries from an input stream (like file or std::cin)
    void read(std::istream& in) {
        for (int i = 0; i < n; ++i) {      // Loop through each row
            for (int j = 0; j < n; ++j) {  // Loop through each column
                in >> data[i][j];          // Read an integer into the matrix
            }
        }
    }

    // Compute the maximum number of digits of any element for aligning output
    int maxWidth() const {
        int maxVal = 0;                       // Store the largest absolute value
        for (int i = 0; i < n; ++i) {         // Loop through rows
            for (int j = 0; j < n; ++j) {     // Loop through columns
                int v = data[i][j];           // Get current element
                if (v < 0) v = -v;            // Take absolute value for width check
                if (v > maxVal) maxVal = v;   // Update maxVal if this is larger
            }
        }
        int w = 1;                            // At least width 1
        while (maxVal >= 10) {                // Count how many digits the max has
            maxVal /= 10;                     // Remove one digit
            ++w;                              // Increase width
        }
        return w;                             // Return the computed width
    }

    // Print matrix to an output stream with aligned columns
    void print(std::ostream& out) const {
        int w = maxWidth() + 1;               // Column width plus one space
        for (int i = 0; i < n; ++i) {         // Loop through rows
            for (int j = 0; j < n; ++j) {     // Loop through columns
                out << std::setw(w) << data[i][j]; // Print each element with width w
            }
            out << '\n';                      // New line after each row
        }
    }

    // Getter for one element (const because it doesn't modify the matrix)
    int get(int i, int j) const { return data[i][j]; }

    // Setter for one element
    void set(int i, int j, int value) { data[i][j] = value; }

    // Compute the sum of the main diagonal (where row index == column index)
    int mainDiagonalSum() const {
        int sum = 0;                     // Accumulator for the sum
        for (int i = 0; i < n; ++i) {    // Loop over rows (and columns with same index)
            sum += data[i][i];           // Add element on the main diagonal
        }
        return sum;                      // Return the final sum
    }

    // Compute the sum of the secondary diagonal (where i + j == n - 1)
    int secondaryDiagonalSum() const {
        int sum = 0;                         // Accumulator for the sum
        for (int i = 0; i < n; ++i) {        // Loop over rows
            sum += data[i][n - 1 - i];       // Add element on the opposite diagonal
        }
        return sum;                          // Return the final sum
    }

    // Declare operator+ as a friend to allow access to private data
    friend Matrix operator+(const Matrix& a, const Matrix& b);

    // Declare operator* as a friend to allow access to private data
    friend Matrix operator*(const Matrix& a, const Matrix& b);
};

// Overloaded operator+ to add two matrices
Matrix operator+(const Matrix& a, const Matrix& b) {
    if (a.n != b.n) {                                      // Check that sizes match
        std::cerr << "Error: matrix sizes do not match for addition.\n"; // Error message
        std::exit(1);                                      // Terminate program if mismatch
    }
    Matrix result(a.n);                                    // Create result matrix of same size
    for (int i = 0; i < a.n; ++i) {                        // Loop through rows
        for (int j = 0; j < a.n; ++j) {                    // Loop through columns
            result.data[i][j] = a.data[i][j] + b.data[i][j]; // Element-wise addition
        }
    }
    return result;                                         // Return the summed matrix
}

// Overloaded operator* to multiply two matrices
Matrix operator*(const Matrix& a, const Matrix& b) {
    if (a.n != b.n) {                                      // Check that sizes match
        std::cerr << "Error: matrix sizes do not match for multiplication.\n"; // Error message
        std::exit(1);                                      // Terminate program if mismatch
    }
    Matrix result(a.n);                                    // Create result matrix of same size
    for (int i = 0; i < a.n; ++i) {                        // Loop through rows of 'a'
        for (int j = 0; j < a.n; ++j) {                    // Loop through columns of 'b'
            int sum = 0;                                   // Accumulator for dot product
            for (int k = 0; k < a.n; ++k) {                // Loop over the inner dimension
                sum += a.data[i][k] * b.data[k][j];        // Multiply and accumulate
            }
            result.data[i][j] = sum;                       // Store computed value in result
        }
    }
    return result;                                         // Return the product matrix
}

// Function to swap two rows of a matrix, passed BY VALUE (so original is unchanged)
Matrix swapRows(Matrix m, int r1 = 0, int r2 = 1) {
    int n = m.size();                                      // Get size of the matrix
    if (r1 < 0 || r1 >= n || r2 < 0 || r2 >= n) {          // Check that indices are valid
        std::cerr << "Warning: invalid row indices for swapRows. No swap performed.\n";
        return m;                                          // Return matrix unchanged if invalid
    }
    for (int j = 0; j < n; ++j) {                          // Loop through columns
        int tmp = m.get(r1, j);                            // Save element from row r1
        m.set(r1, j, m.get(r2, j));                        // Move element from row r2 to row r1
        m.set(r2, j, tmp);                                 // Put saved element into row r2
    }
    return m;                                              // Return the modified copy
}

// Function to swap two columns of a matrix, passed BY VALUE (so original is unchanged)
Matrix swapCols(Matrix m, int c1 = 0, int c2 = 1) {
    int n = m.size();                                      // Get size of the matrix
    if (c1 < 0 || c1 >= n || c2 < 0 || c2 >= n) {          // Check that indices are valid
        std::cerr << "Warning: invalid column indices for swapCols. No swap performed.\n";
        return m;                                          // Return matrix unchanged if invalid
    }
    for (int i = 0; i < n; ++i) {                          // Loop through rows
        int tmp = m.get(i, c1);                            // Save element from column c1
        m.set(i, c1, m.get(i, c2));                        // Move element from column c2 to c1
        m.set(i, c2, tmp);                                 // Put saved element into column c2
    }
    return m;                                              // Return the modified copy
}

// Function to update one element of a matrix, passed by reference
void updateElement(Matrix& m, int row = 0, int col = 0, int value = 100) {
    int n = m.size();                                      // Get size of the matrix
    if (row < 0 || row >= n || col < 0 || col >= n) {      // Check that indices are valid
        std::cerr << "Warning: invalid indices for updateElement. No update performed.\n";
        return;                                            // Exit without change if invalid
    }
    m.set(row, col, value);                                // Set the chosen position to new value
}

// Main function: program entry point (actual stuff starts cooking here)
int main() {
    std::string filename;                                  // Variable to hold the file name
    std::cout << "Enter input filename: ";                 // Prompt user for the file name
    std::cin >> filename;                                  // Read file name from standard input

    std::ifstream in(filename);                            // Open the given file for reading
    if (!in) {                                             // Check if file failed to open
        std::cerr << "Error: could not open file '" << filename << "'.\n";
        return 1;                                          // Return error code
    }

    int N;                                                 // Matrix size variable
    in >> N;                                               // Read size from the file
    if (!in || N <= 0) {                                   // Validate the size read
        std::cerr << "Error: invalid matrix size in file.\n";
        return 1;                                          // Return error code if invalid
    }

    Matrix A(N);                                           // Create first N x N matrix
    Matrix B(N);                                           // Create second N x N matrix

    A.read(in);                                            // Read matrix A data from the file
    B.read(in);                                            // Read matrix B data from the file

    std::cout << "\nMatrix A:\n";                          // Label for first matrix
    A.print(std::cout);                                    // Print matrix A

    std::cout << "\nMatrix B:\n";                          // Label for second matrix
    B.print(std::cout);                                    // Print matrix B

    // 2. Addition using operator+
    Matrix sum = A + B;                                    // Compute A + B using overloaded +
    std::cout << "\nA + B:\n";                             // Label for sum matrix
    sum.print(std::cout);                                  // Print the sum matrix

    // 3. Multiplication using operator*
    Matrix product = A * B;                                // Compute A * B using overloaded *
    std::cout << "\nA * B:\n";                             // Label for product matrix
    product.print(std::cout);                              // Print the product matrix

    // 4. Diagonal sums for A
    int mainA = A.mainDiagonalSum();                       // Compute main diagonal sum of A
    int secA  = A.secondaryDiagonalSum();                  // Compute secondary diagonal sum of A
    std::cout << "\nMatrix A diagonal sums:\n";            // Label for diagonal information
    std::cout << "Main diagonal: " << mainA << "\n";       // Print main diagonal sum
    std::cout << "Secondary diagonal: " << secA << "\n";   // Print secondary diagonal sum
    std::cout << "Total: " << mainA + secA << "\n";        // Print sum of both diagonals

    // 5. Swap rows (on a copy of A so original A is preserved)
    Matrix A_swapped_rows = swapRows(A);                   // Swap rows 0 and 1 by default
    std::cout << "\nMatrix A after swapping rows 0 and 1 (copy):\n";
    A_swapped_rows.print(std::cout);                       // Print matrix with swapped rows

    // 6. Swap columns (on a copy of B so original B is preserved)
    Matrix B_swapped_cols = swapCols(B);                   // Swap columns 0 and 1 by default
    std::cout << "\nMatrix B after swapping columns 0 and 1 (copy):\n";
    B_swapped_cols.print(std::cout);                       // Print matrix with swapped columns

    // 7. Update one element (on A itself, default indices 0,0 and value 100)
    updateElement(A);                                      // Change A(0,0) to 100 by default
    std::cout << "\nMatrix A after updating element (0,0) to 100:\n";
    A.print(std::cout);                                    // Print updated matrix A

    return 0;                                              // Indicate successful program termination
}
