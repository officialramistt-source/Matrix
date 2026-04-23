#include "matrix.h"
int transpose(matrix *A, matrix *result) {
  int flag = 0;
  if (!A || !result)
    flag = 1;
  else if (A->matrix == NULL)
    flag = 1;
  else if (A->rows <= 0 || A->columns <= 0)
    flag = 2;
  int status_matrix = 1;
  // remove_matrix(result);
  if (flag == 0) status_matrix = create_matrix(A->columns, A->rows, result);
  if (status_matrix == 1) flag = 1;
  for (int i = 0; flag == 0 && i < result->rows; i++) {
    for (int j = 0; j < result->columns; j++) {
      result->matrix[i][j] = A->matrix[j][i];
    }
  }

  return flag;
}
