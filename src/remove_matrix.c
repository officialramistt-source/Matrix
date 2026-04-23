#include "matrix.h"
void remove_matrix(matrix *A) {
  int flag = 0;
  if (A == NULL) {
    flag = 1;
  } else if (flag == 0 && A->matrix == NULL) {
    A->columns = 0;
    A->rows = 0;
    flag = 1;
  }
  if (flag == 1) return;

  for (int i = 0; i < A->rows; i++) {
    if (A->matrix[i]) free(A->matrix[i]);
  }

  free(A->matrix);
  A->matrix = NULL;
  A->columns = 0;
  A->rows = 0;
}
