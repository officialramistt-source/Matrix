#include "matrix.h"
int mult_number(matrix *A, double number, matrix *result) {
  int flag = 0;
  if (!A || !result)
    flag = 1;
  else if (A->matrix == NULL)
    flag = 1;

  int status_matrix = 1;
  if (flag == 0) status_matrix = create_matrix(A->rows, A->columns, result);
  if (status_matrix == 1) flag = 1;

  for (int i = 0; flag == 0 && i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] * number;
    }
  }
  return flag;
}
