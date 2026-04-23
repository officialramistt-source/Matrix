#include "matrix.h"
int inverse_matrix(matrix *A, matrix *result) {
  int flag = 0;
  if (!A || !result)
    flag = 1;
  else if (A->matrix == NULL)
    flag = 1;
  double det = 0;
  double *ptr_det = &det;
  if (flag == 0) determinant(A, ptr_det);
  if (det == 0 && flag == 0) flag = 2;

  if (flag == 0) {
    det = 1 / det;

    matrix temp = {0};
    calc_complements(A, result);
    transpose(result, &temp);
    remove_matrix(result);
    mult_number(&temp, det, result);
    remove_matrix(&temp);
  }
  ptr_det = NULL;
  return flag;
}
