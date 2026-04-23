#include "matrix.h"
int determinant(matrix *A, double *result) {
  int flag = 0;
  if (!A || !result)
    flag = 1;
  else if (A->matrix == NULL)
    flag = 1;
  else if (A->columns != A->rows)
    flag = 2;
  else if (A->rows == 1)
    *result = A->matrix[0][0];
  else
    *result = minor(A);
  return flag;
}
