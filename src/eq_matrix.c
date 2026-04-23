#include "matrix.h"
#define SUCCESS 1
#define FAILURE 0
int eq_matrix(matrix *A, matrix *B) {
  int flag = SUCCESS;
  if (A == NULL || B == NULL || A->matrix == NULL || B->matrix == NULL ||
      A->columns != B->columns || A->rows != B->rows)
    flag = FAILURE;

  for (int i = 0; flag == SUCCESS && i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (fabs(A->matrix[i][j] - B->matrix[i][j]) > 0.999999e-6) flag = FAILURE;
    }
  }
  return flag;
}
