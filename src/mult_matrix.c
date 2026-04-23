#include "matrix.h"
int mult_matrix(matrix *A, matrix *B, matrix *result) {
  int flag = 0;
  if (!A || !B || !result)
    flag = 1;
  else if (A->matrix == NULL || B->matrix == NULL)
    flag = 1;
  else if (A->columns != B->rows)
    flag = 2;
  int status_matrix = 1;
  if (flag == 0) status_matrix = create_matrix(A->rows, B->columns, result);
  if (status_matrix == 1 && flag == 0) flag = 1;
  for (int i = 0; flag == 0 && i < result->rows; i++) {
    for (int j = 0; j < result->columns; j++) {
      result->matrix[i][j] = 0;
      int i2_j1 = 0;
      while (i2_j1 < A->columns) {
        result->matrix[i][j] += (A->matrix[i][i2_j1]) * (B->matrix[i2_j1][j]);
        i2_j1++;
      }
    }
  }
  return flag;
}
