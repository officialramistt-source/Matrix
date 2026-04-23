#include "matrix.h"
int calc_complements(matrix *A, matrix *result) {
  int flag_r = 0;
  if (A == NULL || result == NULL)
    flag_r = 1;
  else if (A->matrix == NULL)
    flag_r = 1;
  else if (A->rows != A->columns || A->columns < 1) {
    flag_r = 2;
  }

  matrix temp = {0};
  int status_create_matrix = 0;
  int code = 0;
  if (flag_r == 0) {
    status_create_matrix = create_matrix(A->rows, A->columns, result);
    if (A->columns > 1)
      code = create_matrix(A->rows - 1, A->columns - 1, &temp);
  }
  if (code != 0 || status_create_matrix != 0) {
    if (status_create_matrix == 0) remove_matrix(result);
    // Если вдруг temp создался (в другой логике), то удаляем и его
    if (code == 0 && A->columns > 1) remove_matrix(&temp);
    flag_r = 1;
  }
  int flag = 0;
  int j1 = 0;
  int i1 = 0;
  int t_i = 0;
  int t_j = 0;
  if (flag_r == 0 && A->rows == 1) result->matrix[0][0] = 1.0;

  int flag_out = 0;
  for (int i = 0; flag_r == 0 && flag_out == 0 && i < A->rows && A->rows != 1;
       i++) {
    for (int j = 0; j < A->columns && flag_out == 0; j++) {
      // переход к вычислению следующего минора
      if (flag == 1) {
        j1++;
        if (j1 == A->columns) {
          j1 = 0;
          i1++;
        }
      }
      flag = 0;
      if (i1 != i && j1 != j) {
        temp.matrix[t_i][t_j] = A->matrix[i][j];
        t_j++;
        if (t_j == A->columns - 1) {
          t_j = 0;
          t_i++;
        }
      }
      // заполение итоговой матрицы определителями
      if (i == A->rows - 1 && j == A->columns - 1) {
        result->matrix[i1][j1] = minor(&temp) * pow(-1, i1 + j1);
        t_j = 0;
        t_i = 0;
        i = 0;
        j = -1;
        flag = 1;
        if (i1 == A->rows - 1 && j1 == A->columns - 1) {
          flag_out = 1;
        }
      }
    }
  }
  if (flag_r == 0 && A->columns > 1) remove_matrix(&temp);

  return flag_r;
}
