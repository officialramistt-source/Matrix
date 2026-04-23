#include "matrix.h"
int create_matrix(int rows, int columns, matrix *result) {
  int flag = 0;
  if (result == NULL) flag = 1;
  if (flag == 0) {
    result->rows = 0;
    result->columns = 0;
    result->matrix = NULL;
  }
  if (rows <= 0 || columns <= 0) {
    flag = 1;
  }

  if (flag == 0) {
    result->matrix = (double **)calloc(rows, sizeof(double *));
    if (result->matrix == NULL) {
      flag = 1;
    }
  }

  // Выделяем память под каждую строку
  for (int i = 0; flag == 0 && i < rows; i++) {
    result->matrix[i] = (double *)calloc(columns, sizeof(double));
    if (result->matrix[i] == NULL) {
      // Освобождаем уже выделенные строки при ошибке
      for (int j = 0; j < i; j++) {
        free(result->matrix[j]);
      }
      free(result->matrix);
      result->matrix = NULL;
      flag = 1;
    }
  }

  if (flag == 0) {
    result->rows = rows;
    result->columns = columns;
  }
  return flag;
}
