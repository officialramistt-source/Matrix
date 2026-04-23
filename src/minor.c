#include "matrix.h"
double minor(matrix *A) {
  double res = 0;
  int flag = 0;
  if (A->rows == 2 && A->columns == 2) {
    flag = 1;
    res = (A->matrix[0][0] * A->matrix[1][1]) -
          (A->matrix[0][1] * A->matrix[1][0]);
  }
  if (A->rows == 1 && A->columns == 1) {
    flag = 1;
    res = A->matrix[0][0];
  }
  int i1 = 0;
  int j1 = 0;
  int t_i = 0;
  int t_j = 0;
  int flag_m = 0;

  matrix temp = {0};
  int flag_out = 0;
  if (flag == 0 && A->columns > 1)
    create_matrix(A->rows - 1, A->columns - 1, &temp);
  for (int i = 0; flag == 0 && flag_out == 0 && i < A->rows && A->columns > 1;i++) {  // в какой то момент вылетает за границу
    for (int j = 0; j < A->columns && flag_out == 0; j++) {
      if (flag_m == 1) {
        j1++;
      }
      flag_m = 0;
      if (i1 != i && j1 != j) {  // построение матрицы 2 на 2
        temp.matrix[t_i][t_j] = A->matrix[i][j];
        t_j++;
        if (t_j == temp.columns) {
          t_j = 0;
          t_i++;
        }
      }
      if (t_i == temp.rows) {
        res += minor(&temp) * A->matrix[i1][j1] * pow(-1, j1);
        flag_m = 1;
        i = 0;
        t_j = 0;
        t_i = 0;
        if (j1 == A->columns - 1) flag_out = 1;
      }
    }
  }
  if (flag == 0 && A->columns > 1) remove_matrix(&temp);

  return res;
}
