#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct Matrix {
    int rows;
    int cols;
    double** data;
};

// 初始化
bool initMatrix(Matrix* matrix, int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        return false;
    }
    matrix->rows = rows;
    matrix->cols = cols;
    matrix->data = (double**)malloc(rows * sizeof(double*));
    if (matrix->data == NULL) {
        return false;
    }
    for (int i = 0; i < rows; ++i) {
        matrix->data[i] = (double*)malloc(cols * sizeof(double));
        if (matrix->data[i] == NULL) {
            // Free previously allocated memory
            for (int j = 0; j < i; ++j) {
                free(matrix->data[j]);
            }
            free(matrix->data);
            return false;
        }
    }
    return true;
}

// 释放内存
void freeMatrix(Matrix* matrix) {
    if (matrix->data != NULL) {
        for (int i = 0; i < matrix->rows; ++i) {
            free(matrix->data[i]);
        }
        free(matrix->data);
        matrix->data = NULL;
    }
    matrix->rows = 0;
    matrix->cols = 0;
}

// 打印矩阵
void printMatrix(const Matrix* matrix) {
    if (matrix->data == NULL) {
        printf("Matrix is not initialized.\n");
        return;
    }
    for (int i = 0; i < matrix->rows; ++i) {
        for (int j = 0; j < matrix->cols; ++j) {
            printf("%.2lf ", matrix->data[i][j]);
        }
        printf("\n");
    }
}

// 设置整个矩阵，以 行优先顺序
bool setMatrixElements(Matrix* matrix, const double* values) {
    if (matrix->data == NULL || values == NULL) {
        return false;
    }
    for (int i = 0; i < matrix->rows; ++i) {
        for (int j = 0; j < matrix->cols; ++j) {
            matrix->data[i][j] = values[i * matrix->cols + j];
        }
    }
    return true;
}

// 设置矩阵元素
bool setMatrixElement(Matrix* matrix, int row, int col, double value) {
    if (row < 0 || row >= matrix->rows || col < 0 || col >= matrix->cols) {
        return false;
    }
    matrix->data[row][col] = value;
    return true;
}

// 获取矩阵元素
bool getMatrixElement(const Matrix* matrix, int row, int col, double* value) {
    if (row < 0 || row >= matrix->rows || col < 0 || col >= matrix->cols || value == NULL) {
        return false;
    }
    *value = matrix->data[row][col];
    return true;
}

// 获取矩阵的代数余子式
bool getCofactor(const Matrix* matrix, Matrix* cofactor) {
    if (matrix->data == NULL || cofactor == NULL) {
        return false;
    }

    // Initialize the cofactor matrix with size (rows) x (cols)
    if (!initMatrix(cofactor, matrix->rows, matrix->cols)) {
        return false;
    }

    for (int i = 0; i < matrix->rows; ++i) {
        for (int j = 0; j < matrix->cols; ++j) {
            for (int k = 0; k < matrix->rows; ++k) {
                for (int l = 0; l < matrix->cols; ++l) {
                    // Skip the current row and column
                    if (k != i && l != j) {
                        // Calculate the index in the cofactor matrix
                        cofactor->data[cofactorRow][cofactorCol] = matrix->data[k][l];
                    }
                }
            }
        }
    }
    return true;
}