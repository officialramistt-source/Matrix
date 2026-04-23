
#ifndef matrix_H
#define matrix_H

#define SUCCESS 1
#define FAILURE 0

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct matrix_struct {
  double **matrix;
  int rows;
  int columns;
} matrix;

int create_matrix(int rows, int columns, matrix *result);
void remove_matrix(matrix *A);
int eq_matrix(matrix *A, matrix *B);
int sum_matrix(matrix *A, matrix *B, matrix *result);
int sub_matrix(matrix *A, matrix *B, matrix *result);
int mult_number(matrix *A, double number, matrix *result);
int mult_matrix(matrix *A, matrix *B, matrix *result);
int transpose(matrix *A, matrix *result);
double minor(matrix *A);
int calc_complements(matrix *A, matrix *result);
int determinant(matrix *A, double *result);
int inverse_matrix(matrix *A, matrix *result);
#endif