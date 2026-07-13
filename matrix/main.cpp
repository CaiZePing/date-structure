#include "matrix.hpp"

#define ROWS 3
#define COLS 3

int main() {
    Matrix matrix;

    if (!initMatrix(&matrix, ROWS, COLS)) {
        printf("Failed to initialize matrix.\n");
        return 1;
    }

    double values[ROWS][COLS] = {
        {1.0, 2.0, 3.0},
        {4.0, 5.0, 6.0},
        {7.0, 8.0, 9.0}
    };

    // Set the matrix elements
    setMatrixElements(&matrix, (const double*)values);

    // Print the matrix
    printMatrix(&matrix);

    printf("\n");

    Matrix cofactor;

    getCofactor(&matrix, 0, 0, &cofactor);

    // Free the allocated memory
    freeMatrix(&matrix);

    return 0;
}