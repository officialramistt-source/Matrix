#include "matrix.h"
int sum_matrix(matrix* A, matrix* B, matrix* result) {
  int flag = 0;
  if (A == NULL || B == NULL || result == NULL || A->matrix == NULL ||
      B->matrix == NULL)
    flag = 1;
  else if (A->columns != B->columns || A->rows != B->rows)
    flag = 2;
  int status_matrix = 1;
  if (flag == 0) status_matrix = create_matrix(A->rows, A->columns, result);
  if (status_matrix == 1 && flag == 0) flag = 1;
  for (int i = 0; flag == 0 && i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
    }
  }
  return flag;
}
