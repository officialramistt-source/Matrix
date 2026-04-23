#include <check.h>

#include "../matrix.h"

START_TEST(test_create_matrix) {
  matrix A;
  ck_assert_int_eq(create_matrix(3, 3, &A), 0);
  ck_assert_ptr_nonnull(A.matrix);
  remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);

  ck_assert_int_eq(create_matrix(3, 5, &A), 0);
  ck_assert_ptr_nonnull(A.matrix);
  remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);

  ck_assert_int_eq(create_matrix(0, 0, &A), 1);
  ck_assert_int_eq(create_matrix(0, 1, &A), 1);
  ck_assert_int_eq(create_matrix(1, 0, &A), 1);
  ck_assert_int_eq(create_matrix(-1, -1, &A), 1);
  ck_assert_int_eq(create_matrix(-1, 1, &A), 1);
  ck_assert_int_eq(create_matrix(1, -1, &A), 1);
  ck_assert_int_eq(create_matrix(1, 1, NULL), 1);
  ck_assert_int_eq(create_matrix(100000000, 1000000000, &A), 1);
}
END_TEST

START_TEST(test_remove_matrix) {
  matrix A;
  create_matrix(20, 20, &A);
  ck_assert_ptr_nonnull(A.matrix);
  remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);

  A.rows = 5;
  A.columns = 5;
  remove_matrix(&A);
  ck_assert_ptr_null(A.matrix);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_int_eq(A.columns, 0);
}
END_TEST

START_TEST(test_eq_matrix) {
  matrix A, B;
  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = 1.0, A.matrix[0][1] = 2.0, A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0, A.matrix[1][1] = 5.0, A.matrix[1][2] = 6.0;
  A.matrix[2][0] = 7.0, A.matrix[2][1] = 8.0, A.matrix[2][2] = 9.0;

  B.matrix[0][0] = 1.0, B.matrix[0][1] = 2.0, B.matrix[0][2] = 3.0;
  B.matrix[1][0] = 4.0, B.matrix[1][1] = 5.0, B.matrix[1][2] = 6.0;
  B.matrix[2][0] = 7.0, B.matrix[2][1] = 8.0, B.matrix[2][2] = 9.0;

  ck_assert_int_eq(eq_matrix(&A, &B), 1);
  remove_matrix(&A);
  remove_matrix(&B);

  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = 9.0, A.matrix[0][1] = 2.0, A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0, A.matrix[1][1] = 5.0, A.matrix[1][2] = 6.0;
  A.matrix[2][0] = 7.0, A.matrix[2][1] = 8.0, A.matrix[2][2] = 9.0;

  B.matrix[0][0] = 1.0, B.matrix[0][1] = 2.0, B.matrix[0][2] = 3.0;
  B.matrix[1][0] = 4.0, B.matrix[1][1] = 5.0, B.matrix[1][2] = 6.0;
  B.matrix[2][0] = 7.0, B.matrix[2][1] = 8.0, B.matrix[2][2] = 9.0;

  ck_assert_int_eq(eq_matrix(&A, &B), 0);
  remove_matrix(&A);
  remove_matrix(&B);

  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = 1.0, A.matrix[0][1] = 2.0, A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0, A.matrix[1][1] = 5.0, A.matrix[1][2] = 6.0;
  A.matrix[2][0] = 7.0, A.matrix[2][1] = -8.0, A.matrix[2][2] = 9.0;

  B.matrix[0][0] = 1.0, B.matrix[0][1] = 2.0, B.matrix[0][2] = 3.0;
  B.matrix[1][0] = 4.0, B.matrix[1][1] = 5.0, B.matrix[1][2] = 6.0;
  B.matrix[2][0] = 7.0, B.matrix[2][1] = 8.0, B.matrix[2][2] = 9.0;

  ck_assert_int_eq(eq_matrix(&A, &B), 0);
  remove_matrix(&A);
  remove_matrix(&B);

  create_matrix(3, 3, &A);
  create_matrix(2, 3, &B);

  A.matrix[0][0] = 1.0, A.matrix[0][1] = 2.0, A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0, A.matrix[1][1] = 5.0, A.matrix[1][2] = 6.0;
  A.matrix[2][0] = 7.0, A.matrix[2][1] = 8.0, A.matrix[2][2] = 9.0;

  B.matrix[0][0] = 1.0, B.matrix[0][1] = 2.0, B.matrix[0][2] = 3.0;
  B.matrix[1][0] = 4.0, B.matrix[1][1] = 5.0, B.matrix[1][2] = 6.0;

  ck_assert_int_eq(eq_matrix(&A, &B), 0);
  remove_matrix(&A);
  remove_matrix(&B);

  create_matrix(3, 3, &A);

  A.matrix[0][0] = 1.0, A.matrix[0][1] = 2.0, A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0, A.matrix[1][1] = 5.0, A.matrix[1][2] = 6.0;
  A.matrix[2][0] = 7.0, A.matrix[2][1] = 8.0, A.matrix[2][2] = 9.0;

  ck_assert_int_eq(eq_matrix(&A, &B), 0);
  ck_assert_int_eq(eq_matrix(&A, NULL), 0);
  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(eq_matrix(&A, &B), 0);
  ck_assert_int_eq(eq_matrix(NULL, NULL), 0);

  A.rows = -1;
  A.columns = 1;
  B.rows = 1;
  B.columns = -1;
  ck_assert_int_eq(eq_matrix(&A, &B), 0);
}
END_TEST

START_TEST(test_sum_matrix) {
  matrix A, B, R;

  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = 1.0, A.matrix[0][1] = 2.0, A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0, A.matrix[1][1] = 5.0, A.matrix[1][2] = 6.0;
  A.matrix[2][0] = 7.0, A.matrix[2][1] = 8.0, A.matrix[2][2] = 9.0;

  B.matrix[0][0] = 1.0, B.matrix[0][1] = 2.0, B.matrix[0][2] = 3.0;
  B.matrix[1][0] = 4.0, B.matrix[1][1] = 5.0, B.matrix[1][2] = 6.0;
  B.matrix[2][0] = 7.0, B.matrix[2][1] = 8.0, B.matrix[2][2] = 9.0;

  ck_assert_int_eq(sum_matrix(&A, &B, &R), 0);
  int k = 0;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      k += 2;
      ck_assert_double_eq_tol(R.matrix[i][j], k, 1e-6);
    }
  }
  remove_matrix(&A);
  remove_matrix(&B);
  remove_matrix(&R);

  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = -1.0, A.matrix[0][1] = -2.0, A.matrix[0][2] = -3.0;
  A.matrix[1][0] = -4.0, A.matrix[1][1] = -5.0, A.matrix[1][2] = -6.0;
  A.matrix[2][0] = -7.0, A.matrix[2][1] = -8.0, A.matrix[2][2] = -9.0;

  B.matrix[0][0] = 1.0, B.matrix[0][1] = 2.0, B.matrix[0][2] = 3.0;
  B.matrix[1][0] = 4.0, B.matrix[1][1] = 5.0, B.matrix[1][2] = 6.0;
  B.matrix[2][0] = 7.0, B.matrix[2][1] = 8.0, B.matrix[2][2] = 9.0;

  ck_assert_int_eq(sum_matrix(&A, &B, &R), 0);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      ck_assert_double_eq_tol(R.matrix[i][j], 0, 1e-6);
    }
  }
  remove_matrix(&A);
  remove_matrix(&B);
  remove_matrix(&R);

  create_matrix(3, 2, &A);
  create_matrix(2, 3, &B);
  ck_assert_int_eq(sum_matrix(&A, &B, &R), 2);
  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(sum_matrix(&A, &B, &R), 1);
  ck_assert_int_eq(sum_matrix(NULL, &B, &R), 1);
  ck_assert_int_eq(sum_matrix(&A, NULL, &R), 1);
  ck_assert_int_eq(sum_matrix(&A, &B, NULL), 1);

  create_matrix(3, 2, &A);
  create_matrix(3, 2, &B);
  ck_assert_int_eq(sum_matrix(&A, &B, &R), 0);
  ck_assert_int_eq(sum_matrix(&A, &B, NULL), 1);
  ck_assert_int_eq(sum_matrix(&A, NULL, &R), 1);
  ck_assert_int_eq(sum_matrix(NULL, &B, &R), 1);
  remove_matrix(&A);
  remove_matrix(&B);
  remove_matrix(&R);

  A.rows = -1;
  A.columns = 1;
  B.rows = 1;
  B.columns = -1;
  ck_assert_int_eq(sum_matrix(&A, &B, &R), 1);
}
END_TEST

START_TEST(test_sub_matrix) {
  matrix A, B, R;

  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = 1.0, A.matrix[0][1] = 2.0, A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0, A.matrix[1][1] = 5.0, A.matrix[1][2] = 6.0;
  A.matrix[2][0] = 7.0, A.matrix[2][1] = 8.0, A.matrix[2][2] = 9.0;

  B.matrix[0][0] = 1.0, B.matrix[0][1] = 2.0, B.matrix[0][2] = 3.0;
  B.matrix[1][0] = 4.0, B.matrix[1][1] = 5.0, B.matrix[1][2] = 6.0;
  B.matrix[2][0] = 7.0, B.matrix[2][1] = 8.0, B.matrix[2][2] = 9.0;

  ck_assert_int_eq(sub_matrix(&A, &B, &R), 0);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      ck_assert_double_eq_tol(R.matrix[i][j], 0, 1e-6);
    }
  }
  remove_matrix(&A);
  remove_matrix(&B);
  remove_matrix(&R);

  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = -1.0, A.matrix[0][1] = -2.0, A.matrix[0][2] = -3.0;
  A.matrix[1][0] = -4.0, A.matrix[1][1] = -5.0, A.matrix[1][2] = -6.0;
  A.matrix[2][0] = -7.0, A.matrix[2][1] = -8.0, A.matrix[2][2] = -9.0;

  B.matrix[0][0] = 1.0, B.matrix[0][1] = 2.0, B.matrix[0][2] = 3.0;
  B.matrix[1][0] = 4.0, B.matrix[1][1] = 5.0, B.matrix[1][2] = 6.0;
  B.matrix[2][0] = 7.0, B.matrix[2][1] = 8.0, B.matrix[2][2] = 9.0;

  ck_assert_int_eq(sub_matrix(&A, &B, &R), 0);
  int k = 0;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      k -= 2;
      ck_assert_double_eq_tol(R.matrix[i][j], k, 1e-6);
    }
  }
  remove_matrix(&A);
  remove_matrix(&B);
  remove_matrix(&R);

  create_matrix(3, 2, &A);
  create_matrix(2, 3, &B);
  ck_assert_int_eq(sub_matrix(&A, &B, &R), 2);
  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(sub_matrix(&A, &B, &R), 1);
  ck_assert_int_eq(sub_matrix(NULL, &B, &R), 1);
  ck_assert_int_eq(sub_matrix(&A, NULL, &R), 1);
  ck_assert_int_eq(sub_matrix(&A, &B, NULL), 1);

  create_matrix(3, 2, &A);
  create_matrix(3, 2, &B);
  ck_assert_int_eq(sub_matrix(&A, &B, &R), 0);
  ck_assert_int_eq(sub_matrix(&A, &B, NULL), 1);
  ck_assert_int_eq(sub_matrix(&A, NULL, &R), 1);
  ck_assert_int_eq(sub_matrix(NULL, &B, &R), 1);
  remove_matrix(&A);
  remove_matrix(&B);
  remove_matrix(&R);

  A.rows = 1;
  A.columns = -1;
  B.rows = -1;
  B.columns = 1;
  ck_assert_int_eq(sub_matrix(&A, &B, &R), 1);
}
END_TEST

START_TEST(test_mult_number) {
  matrix A = {0}, R = {0};

  create_matrix(3, 3, &A);

  A.matrix[0][0] = -1.0, A.matrix[0][1] = -2.0, A.matrix[0][2] = -3.0;
  A.matrix[1][0] = -4.0, A.matrix[1][1] = -5.0, A.matrix[1][2] = -6.0;
  A.matrix[2][0] = -7.0, A.matrix[2][1] = -8.0, A.matrix[2][2] = -9.0;

  ck_assert_int_eq(mult_number(&A, 2.0, &R), 0);
  int k = 0;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      k -= 2;
      ck_assert_double_eq_tol(R.matrix[i][j], k, 1e-6);
    }
  }
  remove_matrix(&A);
  remove_matrix(&R);

  create_matrix(3, 3, &A);

  A.matrix[0][0] = 1.0, A.matrix[0][1] = 2.0, A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0, A.matrix[1][1] = 5.0, A.matrix[1][2] = 6.0;
  A.matrix[2][0] = 7.0, A.matrix[2][1] = 8.0, A.matrix[2][2] = 9.0;

  ck_assert_int_eq(mult_number(&A, 2.0, &R), 0);
  k = 0;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      k += 2;
      ck_assert_double_eq_tol(R.matrix[i][j], k, 1e-6);
    }
  }
  remove_matrix(&A);
  remove_matrix(&R);

  ck_assert_int_eq(mult_number(NULL, 2.0, &R), 1);

  create_matrix(2, 2, &A);
  ck_assert_int_eq(mult_number(&A, 2.0, NULL), 1);
  remove_matrix(&A);

  ck_assert_int_eq(create_matrix(1, 1, &A), 0);
  ck_assert_int_eq(mult_number(&A, 2.0, &R), 0);
  ck_assert_double_eq_tol(R.matrix[0][0], 0, 1e-6);
  remove_matrix(&A);
  remove_matrix(&R);
}
END_TEST

START_TEST(test_mult_matrix) {
  matrix A = {0}, B = {0}, R = {0};

  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = 1.0, A.matrix[0][1] = 2.0, A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 4.0, A.matrix[1][1] = 5.0, A.matrix[1][2] = 6.0;
  A.matrix[2][0] = 7.0, A.matrix[2][1] = 8.0, A.matrix[2][2] = 9.0;

  B.matrix[0][0] = 1.0, B.matrix[0][1] = 2.0, B.matrix[0][2] = 3.0;
  B.matrix[1][0] = 4.0, B.matrix[1][1] = 5.0, B.matrix[1][2] = 6.0;
  B.matrix[2][0] = 7.0, B.matrix[2][1] = 8.0, B.matrix[2][2] = 9.0;

  ck_assert_int_eq(mult_matrix(&A, &B, &R), 0);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      double res = 0.0;
      for (int l = 0; l < A.rows || l < B.rows; l++) {
        res += A.matrix[i][l] * B.matrix[l][j];
      }
      ck_assert_double_eq_tol(R.matrix[i][j], res, 1e-6);
    }
  }
  remove_matrix(&A);
  remove_matrix(&B);
  remove_matrix(&R);

  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = -1.0, A.matrix[0][1] = -2.0, A.matrix[0][2] = -3.0;
  A.matrix[1][0] = -4.0, A.matrix[1][1] = -5.0, A.matrix[1][2] = -6.0;
  A.matrix[2][0] = -7.0, A.matrix[2][1] = -8.0, A.matrix[2][2] = -9.0;

  B.matrix[0][0] = 1.0, B.matrix[0][1] = 2.0, B.matrix[0][2] = 3.0;
  B.matrix[1][0] = 4.0, B.matrix[1][1] = 5.0, B.matrix[1][2] = 6.0;
  B.matrix[2][0] = 7.0, B.matrix[2][1] = 8.0, B.matrix[2][2] = 9.0;

  ck_assert_int_eq(mult_matrix(&A, &B, &R), 0);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      double res = 0.0;
      for (int l = 0; l < A.rows || l < B.rows; l++) {
        res += A.matrix[i][l] * B.matrix[l][j];
      }
      ck_assert_double_eq_tol(R.matrix[i][j], res, 1e-6);
    }
  }
  remove_matrix(&A);
  remove_matrix(&B);
  remove_matrix(&R);

  create_matrix(3, 2, &A);
  create_matrix(2, 3, &B);

  A.matrix[0][0] = -1.0, A.matrix[0][1] = -2.0;
  A.matrix[1][0] = -4.0, A.matrix[1][1] = -5.0;
  A.matrix[2][0] = -7.0, A.matrix[2][1] = -8.0;

  B.matrix[0][0] = 1.0, B.matrix[0][1] = 2.0, B.matrix[0][2] = 3.0;
  B.matrix[1][0] = 4.0, B.matrix[1][1] = 5.0, B.matrix[1][2] = 6.0;

  ck_assert_int_eq(mult_matrix(&A, &B, &R), 0);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      double res = 0.0;
      for (int l = 0; l < A.columns; l++) {
        res += A.matrix[i][l] * B.matrix[l][j];
      }
      ck_assert_double_eq_tol(R.matrix[i][j], res, 1e-6);
    }
  }
  remove_matrix(&A);
  remove_matrix(&B);
  remove_matrix(&R);

  create_matrix(2, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = -1.0, A.matrix[0][1] = -2.0, A.matrix[0][2] = -3.0;
  A.matrix[1][0] = -4.0, A.matrix[1][1] = -5.0, A.matrix[1][2] = -6.0;

  B.matrix[0][0] = 1.0, B.matrix[0][1] = 2.0, B.matrix[0][2] = 3.0;
  B.matrix[1][0] = 4.0, B.matrix[1][1] = 5.0, B.matrix[1][2] = 6.0;
  B.matrix[2][0] = 7.0, B.matrix[2][1] = 8.0, B.matrix[2][2] = 9.0;

  ck_assert_int_eq(mult_matrix(&A, &B, &R), 0);
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 3; j++) {
      double res = 0.0;
      for (int l = 0; l < A.columns; l++) {
        res += A.matrix[i][l] * B.matrix[l][j];
      }
      ck_assert_double_eq_tol(R.matrix[i][j], res, 1e-6);
    }
  }
  remove_matrix(&A);
  remove_matrix(&B);
  remove_matrix(&R);

  create_matrix(3, 2, &A);
  create_matrix(3, 2, &B);

  A.matrix[0][0] = -1.0, A.matrix[0][1] = -2.0;
  A.matrix[1][0] = -4.0, A.matrix[1][1] = -5.0;
  A.matrix[2][0] = -7.0, A.matrix[2][1] = -8.0;

  B.matrix[0][0] = 1.0, B.matrix[0][1] = 2.0;
  B.matrix[1][0] = 4.0, B.matrix[1][1] = 5.0;
  B.matrix[2][0] = 7.0, B.matrix[2][1] = 8.0;

  ck_assert_int_eq(mult_matrix(&A, &B, &R), 2);
  remove_matrix(&A);
  remove_matrix(&B);
  remove_matrix(&R);

  ck_assert_int_eq(mult_matrix(&A, &B, &R), 1);
  ck_assert_int_eq(mult_matrix(NULL, &B, &R), 1);
  ck_assert_int_eq(mult_matrix(&A, NULL, &R), 1);
  ck_assert_int_eq(mult_matrix(&A, &B, NULL), 1);

  create_matrix(3, 2, &A);
  create_matrix(2, 3, &B);
  ck_assert_int_eq(mult_matrix(&A, &B, &R), 0);
  ck_assert_int_eq(mult_matrix(&A, &B, NULL), 1);
  ck_assert_int_eq(mult_matrix(&A, NULL, &R), 1);
  ck_assert_int_eq(mult_matrix(NULL, &B, &R), 1);
  remove_matrix(&A);
  remove_matrix(&B);
  remove_matrix(&R);

  create_matrix(3, 2, &A);
  B.rows = -1;
  B.columns = 1;
  ck_assert_int_eq(mult_matrix(&A, &B, &R), 1);
  remove_matrix(&A);

  create_matrix(3, 2, &B);
  A.rows = -1;
  A.columns = 1;
  ck_assert_int_eq(mult_matrix(&A, &B, &R), 1);
  remove_matrix(&B);
}
END_TEST

START_TEST(test_transpose) {
  matrix A = {0}, R = {0};
  create_matrix(2, 3, &A);

  A.matrix[0][0] = 1.0, A.matrix[0][1] = 2.0, A.matrix[0][2] = 7.0;
  A.matrix[1][0] = 4.0, A.matrix[1][1] = 5.0, A.matrix[1][2] = 8.0;

  ck_assert_int_eq(transpose(&A, &R), 0);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 2; j++) {
      ck_assert_double_eq_tol(R.matrix[i][j], A.matrix[j][i], 1e-6);
    }
  }
  ck_assert_int_eq(R.rows, 3);
  ck_assert_int_eq(R.columns, 2);
  ck_assert_int_eq(transpose(NULL, &R), 1);
  ck_assert_int_eq(transpose(&A, NULL), 1);
  remove_matrix(&A);
  remove_matrix(&R);

  create_matrix(3, 3, &A);

  A.matrix[0][0] = 1.0, A.matrix[0][1] = 2.0, A.matrix[0][2] = 7.0;
  A.matrix[1][0] = 4.0, A.matrix[1][1] = 5.0, A.matrix[1][2] = 8.0;
  A.matrix[2][0] = 4.0, A.matrix[2][1] = 5.0, A.matrix[2][2] = 8.0;

  ck_assert_int_eq(transpose(&A, &R), 0);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      ck_assert_double_eq_tol(R.matrix[i][j], A.matrix[j][i], 1e-6);
    }
  }
  ck_assert_int_eq(R.rows, 3);
  ck_assert_int_eq(R.columns, 3);
  remove_matrix(&A);
  remove_matrix(&R);

  create_matrix(4, 3, &A);

  A.matrix[0][0] = 1.0, A.matrix[0][1] = 2.0, A.matrix[0][2] = 7.0;
  A.matrix[1][0] = 4.0, A.matrix[1][1] = 5.0, A.matrix[1][2] = 8.0;
  A.matrix[2][0] = 4.0, A.matrix[2][1] = 5.0, A.matrix[2][2] = 8.0;
  A.matrix[3][0] = 4.0, A.matrix[3][1] = 5.0, A.matrix[3][2] = 8.0;

  ck_assert_int_eq(transpose(&A, &R), 0);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
      ck_assert_double_eq_tol(R.matrix[i][j], A.matrix[j][i], 1e-6);
    }
  }
  ck_assert_int_eq(R.rows, 3);
  ck_assert_int_eq(R.columns, 4);
  remove_matrix(&A);
  remove_matrix(&R);

  A = (matrix){0};
  A.rows = 0;
  ck_assert_int_eq(transpose(&A, &R), 1);
}
END_TEST

START_TEST(test_calc_complements) {
  matrix A, R;
  create_matrix(2, 1, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;

  ck_assert_int_eq(calc_complements(&A, &R), 2);
  remove_matrix(&A);

  create_matrix(1, 1, &A);

  A.matrix[0][0] = 100;

  ck_assert_int_eq(calc_complements(&A, &R), 0);
  ck_assert_double_eq_tol(R.matrix[0][0], 1.0, 1e-6);
  ck_assert_int_eq(calc_complements(NULL, &R), 1);
  ck_assert_int_eq(calc_complements(&A, NULL), 1);
  remove_matrix(&A);
  remove_matrix(&R);

  create_matrix(2, 2, &A);

  A.matrix[0][0] = 100.0, A.matrix[0][1] = -2.0;
  A.matrix[1][0] = 0.0, A.matrix[1][1] = 3.0;

  ck_assert_int_eq(calc_complements(&A, &R), 0);

  ck_assert_double_eq_tol(R.matrix[0][0], 3.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], 0.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], 2.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], 100.0, 1e-6);
  remove_matrix(&A);
  remove_matrix(&R);

  create_matrix(3, 3, &A);

  A.matrix[0][0] = 1.0, A.matrix[0][1] = 2.0, A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 0.0, A.matrix[1][1] = 4.0, A.matrix[1][2] = 2.0;
  A.matrix[2][0] = 5.0, A.matrix[2][1] = 2.0, A.matrix[2][2] = 1.0;

  ck_assert_int_eq(calc_complements(&A, &R), 0);
  ck_assert_double_eq_tol(R.matrix[0][0], 0.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], 10.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][2], -20.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], 4.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], -14.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][2], 8.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][0], -8.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][1], -2.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][2], 4.0, 1e-6);
  remove_matrix(&A);
  remove_matrix(&R);

  create_matrix(4, 4, &A);

  A.matrix[0][0] = 2.0, A.matrix[0][1] = -3.0, A.matrix[0][2] = 4.0,
  A.matrix[0][3] = 1.0;
  A.matrix[1][0] = 4.0, A.matrix[1][1] = -2.0, A.matrix[1][2] = 3.0,
  A.matrix[1][3] = 2.0;
  A.matrix[2][0] = 3.0, A.matrix[2][1] = -1.0, A.matrix[2][2] = 4.0,
  A.matrix[2][3] = 3.0;
  A.matrix[3][0] = 1.0, A.matrix[3][1] = -1.0, A.matrix[3][2] = 2.0,
  A.matrix[3][3] = 0.0;

  ck_assert_int_eq(calc_complements(&A, &R), 0);
  ck_assert_double_eq_tol(R.matrix[0][0], 7.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], 11.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][2], 2.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][3], -6.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], -8.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], 2.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][2], 5.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][3], 2.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][0], 3.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][1], -5.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][2], -4.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][3], -5.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[3][0], -8.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[3][1], -15.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[3][2], -12.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[3][3], 19.0, 1e-6);
  remove_matrix(&A);
  remove_matrix(&R);
}
END_TEST

START_TEST(test_determinant) {
  matrix A;
  double d = 0.0;
  create_matrix(2, 1, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;

  ck_assert_int_eq(determinant(&A, &d), 2);
  remove_matrix(&A);

  create_matrix(1, 1, &A);

  A.matrix[0][0] = 100;

  ck_assert_int_eq(determinant(&A, &d), 0);
  ck_assert_double_eq_tol(d, 100, 1e-6);
  ck_assert_int_eq(determinant(NULL, &d), 1);
  ck_assert_int_eq(determinant(&A, NULL), 1);
  remove_matrix(&A);

  create_matrix(2, 2, &A);
  d = 0.0;

  A.matrix[0][0] = 100.0, A.matrix[0][1] = -2.0;
  A.matrix[1][0] = 0.0, A.matrix[1][1] = 3.0;

  ck_assert_int_eq(determinant(&A, &d), 0);
  ck_assert_double_eq_tol(d, 300, 1e-6);
  remove_matrix(&A);

  create_matrix(3, 3, &A);
  d = 0.0;

  A.matrix[0][0] = 1.0, A.matrix[0][1] = 2.0, A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 0.0, A.matrix[1][1] = 4.0, A.matrix[1][2] = 2.0;
  A.matrix[2][0] = 5.0, A.matrix[2][1] = 2.0, A.matrix[2][2] = 1.0;

  ck_assert_int_eq(determinant(&A, &d), 0);
  ck_assert_double_eq_tol(d, -40, 1e-6);
  remove_matrix(&A);

  create_matrix(4, 4, &A);
  d = 0.0;

  A.matrix[0][0] = 2.0, A.matrix[0][1] = -3.0, A.matrix[0][2] = 4.0,
  A.matrix[0][3] = 1.0;
  A.matrix[1][0] = 4.0, A.matrix[1][1] = -2.0, A.matrix[1][2] = 3.0,
  A.matrix[1][3] = 2.0;
  A.matrix[2][0] = 3.0, A.matrix[2][1] = -1.0, A.matrix[2][2] = 4.0,
  A.matrix[2][3] = 3.0;
  A.matrix[3][0] = 1.0, A.matrix[3][1] = -1.0, A.matrix[3][2] = 2.0,
  A.matrix[3][3] = 0.0;

  ck_assert_int_eq(determinant(&A, &d), 0);
  ck_assert_double_eq_tol(d, -17, 1e-6);
  remove_matrix(&A);

  create_matrix(4, 4, &A);
  double det;

  A.matrix[0][0] = 2.0, A.matrix[0][1] = -3.0, A.matrix[0][2] = 4.0,
  A.matrix[0][3] = 1.0;
  A.matrix[1][0] = 4.0, A.matrix[1][1] = -2.0, A.matrix[1][2] = 3.0,
  A.matrix[1][3] = 2.0;
  A.matrix[2][0] = 3.0, A.matrix[2][1] = -1.0, A.matrix[2][2] = 4.0,
  A.matrix[2][3] = 3.0;
  A.matrix[3][0] = 1.0, A.matrix[3][1] = -1.0, A.matrix[3][2] = 2.0,
  A.matrix[3][3] = 0.0;

  ck_assert_int_eq(determinant(&A, &det), 0);
  ck_assert_double_eq_tol(det, -17, 1e-6);
  remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_matrix) {
  matrix A, R;
  create_matrix(2, 1, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;

  ck_assert_int_eq(inverse_matrix(&A, &R), 2);
  remove_matrix(&A);

  create_matrix(1, 1, &A);

  A.matrix[0][0] = 100;

  ck_assert_int_eq(inverse_matrix(&A, &R), 0);
  ck_assert_double_eq_tol(R.matrix[0][0], 0.01, 1e-6);
  ck_assert_int_eq(inverse_matrix(NULL, &R), 1);
  ck_assert_int_eq(inverse_matrix(&A, NULL), 1);
  remove_matrix(&A);
  remove_matrix(&R);

  create_matrix(2, 2, &A);

  A.matrix[0][0] = 100.0, A.matrix[0][1] = -2.0;
  A.matrix[1][0] = 0.0, A.matrix[1][1] = 3.0;

  ck_assert_int_eq(inverse_matrix(&A, &R), 0);
  ck_assert_double_eq_tol(R.matrix[0][0], 0.01, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], 1.0 / 150, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], 0.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], 1.0 / 3, 1e-6);
  remove_matrix(&A);
  remove_matrix(&R);

  create_matrix(3, 3, &A);

  A.matrix[0][0] = 1.0, A.matrix[0][1] = 2.0, A.matrix[0][2] = 3.0;
  A.matrix[1][0] = 0.0, A.matrix[1][1] = 4.0, A.matrix[1][2] = 2.0;
  A.matrix[2][0] = 5.0, A.matrix[2][1] = 2.0, A.matrix[2][2] = 1.0;

  ck_assert_int_eq(inverse_matrix(&A, &R), 0);
  ck_assert_double_eq_tol(R.matrix[0][0], 0.0, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], -0.1, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][2], 1.0 / 5, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], -0.25, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], 7.0 / 20, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][2], 1.0 / 20, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][0], 0.5, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][1], -0.2, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][2], -0.1, 1e-6);
  remove_matrix(&A);
  remove_matrix(&R);

  create_matrix(4, 4, &A);

  A.matrix[0][0] = 2.0, A.matrix[0][1] = -3.0, A.matrix[0][2] = 4.0,
  A.matrix[0][3] = 1.0;
  A.matrix[1][0] = 4.0, A.matrix[1][1] = -2.0, A.matrix[1][2] = 3.0,
  A.matrix[1][3] = 2.0;
  A.matrix[2][0] = 3.0, A.matrix[2][1] = -1.0, A.matrix[2][2] = 4.0,
  A.matrix[2][3] = 3.0;
  A.matrix[3][0] = 1.0, A.matrix[3][1] = -1.0, A.matrix[3][2] = 2.0,
  A.matrix[3][3] = 0.0;

  ck_assert_int_eq(inverse_matrix(&A, &R), 0);
  ck_assert_double_eq_tol(R.matrix[0][0], -7.0 / 17, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][1], 8.0 / 17, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][2], -3.0 / 17, 1e-6);
  ck_assert_double_eq_tol(R.matrix[0][3], 8.0 / 17, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][0], -11.0 / 17, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][1], -2.0 / 17, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][2], 5.0 / 17, 1e-6);
  ck_assert_double_eq_tol(R.matrix[1][3], 15.0 / 17, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][0], -2.0 / 17, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][1], -5.0 / 17, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][2], 4.0 / 17, 1e-6);
  ck_assert_double_eq_tol(R.matrix[2][3], 12.0 / 17, 1e-6);
  ck_assert_double_eq_tol(R.matrix[3][0], 6.0 / 17, 1e-6);
  ck_assert_double_eq_tol(R.matrix[3][1], -2.0 / 17, 1e-6);
  ck_assert_double_eq_tol(R.matrix[3][2], 5.0 / 17, 1e-6);
  ck_assert_double_eq_tol(R.matrix[3][3], -19.0 / 17, 1e-6);
  remove_matrix(&A);
  remove_matrix(&R);

  A.rows = 0;
  A.columns = 2;
  ck_assert_int_eq(inverse_matrix(&A, &R), 1);
}
END_TEST

int main() {
  Suite *s;
  SRunner *sr;
  s = suite_create("matrix");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_create_matrix);
  tcase_add_test(tc, test_remove_matrix);
  tcase_add_test(tc, test_eq_matrix);
  tcase_add_test(tc, test_sub_matrix);
  tcase_add_test(tc, test_sum_matrix);
  tcase_add_test(tc, test_mult_number);
  tcase_add_test(tc, test_mult_matrix);
  tcase_add_test(tc, test_transpose);
  tcase_add_test(tc, test_calc_complements);
  tcase_add_test(tc, test_determinant);
  tcase_add_test(tc, test_inverse_matrix);
  suite_add_tcase(s, tc);
  sr = srunner_create(s);
  srunner_run_all(sr, CK_NORMAL);
  int failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (failed) ? 1 : 0;
}
