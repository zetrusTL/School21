#include "s21_matrix.h"

#include <math.h>
#include <stdlib.h>

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  if (rows <= 0 || columns <= 0 || result == NULL) {
    return INCORRECT;
  }
  result->rows = rows;
  result->columns = columns;
  result->matrix = (double **)calloc(rows, sizeof(double *));
  if (!result->matrix) return INCORRECT;

  for (int i = 0; i < rows; i++) {
    result->matrix[i] = (double *)calloc(columns, sizeof(double));
    if (!result->matrix[i]) {
      for (int j = 0; j < i; j++) free(result->matrix[j]);
      free(result->matrix);
      result->matrix = NULL;
      return INCORRECT;
    }
  }
  return OK;
}

void s21_remove_matrix(matrix_t *A) {
  if (A == NULL || A->matrix == NULL) return;
  for (int i = 0; i < A->rows; i++) {
    free(A->matrix[i]);
  }
  free(A->matrix);
  A->matrix = NULL;
  A->rows = 0;
  A->columns = 0;
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  if (A == NULL || B == NULL || A->matrix == NULL || B->matrix == NULL) {
    return FAILURE;
  }
  if (A->rows != B->rows || A->columns != B->columns) {
    return FAILURE;
  }
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (fabs(A->matrix[i][j] - B->matrix[i][j]) > EPS) {
        return FAILURE;
      }
    }
  }
  return SUCCESS;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (A == NULL || B == NULL || result == NULL || A->matrix == NULL ||
      B->matrix == NULL) {
    return INCORRECT;
  }
  if (A->rows != B->rows || A->columns != B->columns) {
    return CALC_ERR;
  }
  if (s21_create_matrix(A->rows, A->columns, result) != OK) return INCORRECT;
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
    }
  }
  return OK;
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (A == NULL || B == NULL || result == NULL || A->matrix == NULL ||
      B->matrix == NULL) {
    return INCORRECT;
  }
  if (A->rows != B->rows || A->columns != B->columns) {
    return CALC_ERR;
  }
  if (s21_create_matrix(A->rows, A->columns, result) != OK) return INCORRECT;
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
    }
  }
  return OK;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  if (A == NULL || result == NULL || A->matrix == NULL) return INCORRECT;
  if (s21_create_matrix(A->rows, A->columns, result) != OK) return INCORRECT;
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] * number;
    }
  }
  return OK;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (A == NULL || B == NULL || result == NULL || A->matrix == NULL ||
      B->matrix == NULL) {
    return INCORRECT;
  }
  if (A->columns != B->rows) {
    return CALC_ERR;
  }
  if (s21_create_matrix(A->rows, B->columns, result) != OK) return INCORRECT;
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < B->columns; j++) {
      double sum = 0.0;
      for (int k = 0; k < A->columns; k++) {
        sum += A->matrix[i][k] * B->matrix[k][j];
      }
      result->matrix[i][j] = sum;
    }
  }
  return OK;
}

int s21_transpose(matrix_t *A, matrix_t *result) {
  if (A == NULL || result == NULL || A->matrix == NULL) {
    return INCORRECT;
  }
  if (s21_create_matrix(A->columns, A->rows, result) != OK) return INCORRECT;
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[j][i] = A->matrix[i][j];
    }
  }
  return OK;
}

static int minor_matrix(matrix_t *A, int row, int col, matrix_t *result) {
  if (s21_create_matrix(A->rows - 1, A->columns - 1, result) != OK)
    return INCORRECT;
  int r = 0, c = 0;
  for (int i = 0; i < A->rows; i++) {
    if (i == row) continue;
    c = 0;
    for (int j = 0; j < A->columns; j++) {
      if (j == col) continue;
      result->matrix[r][c] = A->matrix[i][j];
      c++;
    }
    r++;
  }
  return OK;
}

int s21_determinant(matrix_t *A, double *result) {
  if (A == NULL || result == NULL || A->matrix == NULL) {
    return INCORRECT;
  }
  if (A->rows != A->columns) {
    return INCORRECT;
  }
  if (A->rows == 1) {
    *result = A->matrix[0][0];
    return OK;
  }
  if (A->rows == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
    return OK;
  }
  double det = 0.0;
  for (int j = 0; j < A->columns; j++) {
    matrix_t minor = {0};
    if (minor_matrix(A, 0, j, &minor) != OK) return INCORRECT;
    double minor_det = 0.0;
    s21_determinant(&minor, &minor_det);
    det += (j % 2 == 0 ? 1 : -1) * A->matrix[0][j] * minor_det;
    s21_remove_matrix(&minor);
  }
  *result = det;
  return OK;
}

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  if (A == NULL || result == NULL || A->matrix == NULL) {
    return INCORRECT;
  }
  if (A->rows != A->columns) {
    return INCORRECT;
  }
  if (s21_create_matrix(A->rows, A->columns, result) != OK) return INCORRECT;
  if (A->rows == 1) {
    result->matrix[0][0] = 1.0;
    return OK;
  }
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      matrix_t minor = {0};
      minor_matrix(A, i, j, &minor);
      double minor_det = 0.0;
      s21_determinant(&minor, &minor_det);
      result->matrix[i][j] = ((i + j) % 2 == 0 ? 1 : -1) * minor_det;
      s21_remove_matrix(&minor);
    }
  }
  return OK;
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (A == NULL || result == NULL || A->matrix == NULL) {
    return INCORRECT;
  }
  if (A->rows != A->columns) {
    return INCORRECT;
  }
  double det = 0.0;
  int status = s21_determinant(A, &det);
  if (status != OK) return status;
  if (fabs(det) < 1e-7) return CALC_ERR;

  if (A->rows == 1) {
    if (s21_create_matrix(1, 1, result) != OK) return INCORRECT;
    result->matrix[0][0] = 1.0 / A->matrix[0][0];
    return OK;
  }

  matrix_t complements = {0}, trans = {0};
  s21_calc_complements(A, &complements);
  s21_transpose(&complements, &trans);
  s21_mult_number(&trans, 1.0 / det, result);
  s21_remove_matrix(&complements);
  s21_remove_matrix(&trans);
  return OK;
}
