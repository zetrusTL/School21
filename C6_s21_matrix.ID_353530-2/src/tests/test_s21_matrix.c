#include <check.h>

#include "../s21_matrix.h"

START_TEST(create_positive) {
  matrix_t m = {0};
  ck_assert_int_eq(s21_create_matrix(3, 4, &m), OK);
  ck_assert_ptr_nonnull(m.matrix);
  ck_assert_int_eq(m.rows, 3);
  ck_assert_int_eq(m.columns, 4);
  s21_remove_matrix(&m);
}
END_TEST

START_TEST(create_negative) {
  matrix_t m = {0};
  ck_assert_int_eq(s21_create_matrix(0, 5, &m), INCORRECT);
  ck_assert_int_eq(s21_create_matrix(5, 0, &m), INCORRECT);
  ck_assert_int_eq(s21_create_matrix(-1, 5, &m), INCORRECT);
  ck_assert_int_eq(s21_create_matrix(5, -1, &m), INCORRECT);
  ck_assert_int_eq(s21_create_matrix(5, 5, NULL), INCORRECT);
}
END_TEST

START_TEST(remove_null) {
  s21_remove_matrix(NULL);
  matrix_t m = {0};
  m.matrix = NULL;
  s21_remove_matrix(&m);
}
END_TEST

START_TEST(eq_basic) {
  matrix_t a = {0}, b = {0};
  s21_create_matrix(2, 2, &a);
  s21_create_matrix(2, 2, &b);
  a.matrix[0][0] = 1.0;
  a.matrix[0][1] = 2.0;
  a.matrix[1][0] = 3.0;
  a.matrix[1][1] = 4.0;
  b.matrix[0][0] = 1.0;
  b.matrix[0][1] = 2.0;
  b.matrix[1][0] = 3.0;
  b.matrix[1][1] = 4.0;
  ck_assert_int_eq(s21_eq_matrix(&a, &b), SUCCESS);
  b.matrix[1][1] = 4.00000005;
  ck_assert_int_eq(s21_eq_matrix(&a, &b), SUCCESS);
  b.matrix[1][1] = 4.1;
  ck_assert_int_eq(s21_eq_matrix(&a, &b), FAILURE);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
}
END_TEST

START_TEST(eq_invalid) {
  matrix_t a = {0}, b = {0};
  s21_create_matrix(2, 2, &a);
  s21_create_matrix(3, 2, &b);
  ck_assert_int_eq(s21_eq_matrix(&a, &b), FAILURE);
  ck_assert_int_eq(s21_eq_matrix(NULL, &b), FAILURE);
  ck_assert_int_eq(s21_eq_matrix(&a, NULL), FAILURE);
  ck_assert_int_eq(s21_eq_matrix(NULL, NULL), FAILURE);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
}
END_TEST

START_TEST(sum_basic) {
  matrix_t a = {0}, b = {0}, res = {0};
  s21_create_matrix(2, 2, &a);
  s21_create_matrix(2, 2, &b);
  a.matrix[0][0] = 1;
  a.matrix[0][1] = 2;
  a.matrix[1][0] = 3;
  a.matrix[1][1] = 4;
  b.matrix[0][0] = 5;
  b.matrix[0][1] = 6;
  b.matrix[1][0] = 7;
  b.matrix[1][1] = 8;
  ck_assert_int_eq(s21_sum_matrix(&a, &b, &res), OK);
  ck_assert_double_eq_tol(res.matrix[0][0], 6, EPS);
  ck_assert_double_eq_tol(res.matrix[0][1], 8, EPS);
  ck_assert_double_eq_tol(res.matrix[1][0], 10, EPS);
  ck_assert_double_eq_tol(res.matrix[1][1], 12, EPS);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(sum_invalid) {
  matrix_t a = {0}, b = {0}, res = {0};
  s21_create_matrix(2, 2, &a);
  s21_create_matrix(3, 2, &b);
  ck_assert_int_eq(s21_sum_matrix(&a, &b, &res), CALC_ERR);
  ck_assert_int_eq(s21_sum_matrix(NULL, &b, &res), INCORRECT);
  ck_assert_int_eq(s21_sum_matrix(&a, NULL, &res), INCORRECT);
  ck_assert_int_eq(s21_sum_matrix(&a, &a, NULL), INCORRECT);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
}
END_TEST

START_TEST(sub_basic) {
  matrix_t a = {0}, b = {0}, res = {0};
  s21_create_matrix(2, 2, &a);
  s21_create_matrix(2, 2, &b);
  a.matrix[0][0] = 5;
  a.matrix[0][1] = 6;
  a.matrix[1][0] = 7;
  a.matrix[1][1] = 8;
  b.matrix[0][0] = 1;
  b.matrix[0][1] = 2;
  b.matrix[1][0] = 3;
  b.matrix[1][1] = 4;
  ck_assert_int_eq(s21_sub_matrix(&a, &b, &res), OK);
  ck_assert_double_eq_tol(res.matrix[0][0], 4, EPS);
  ck_assert_double_eq_tol(res.matrix[0][1], 4, EPS);
  ck_assert_double_eq_tol(res.matrix[1][0], 4, EPS);
  ck_assert_double_eq_tol(res.matrix[1][1], 4, EPS);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(mult_number_basic) {
  matrix_t a = {0}, res = {0};
  s21_create_matrix(2, 2, &a);
  a.matrix[0][0] = 1;
  a.matrix[0][1] = 2;
  a.matrix[1][0] = 3;
  a.matrix[1][1] = 4;
  ck_assert_int_eq(s21_mult_number(&a, 2.5, &res), OK);
  ck_assert_double_eq_tol(res.matrix[0][0], 2.5, EPS);
  ck_assert_double_eq_tol(res.matrix[0][1], 5.0, EPS);
  ck_assert_double_eq_tol(res.matrix[1][0], 7.5, EPS);
  ck_assert_double_eq_tol(res.matrix[1][1], 10.0, EPS);
  s21_remove_matrix(&a);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(mult_number_zero) {
  matrix_t a = {0}, res = {0};
  s21_create_matrix(2, 2, &a);
  a.matrix[0][0] = 1;
  a.matrix[0][1] = 2;
  a.matrix[1][0] = 3;
  a.matrix[1][1] = 4;
  ck_assert_int_eq(s21_mult_number(&a, 0.0, &res), OK);
  ck_assert_double_eq_tol(res.matrix[0][0], 0.0, EPS);
  ck_assert_double_eq_tol(res.matrix[0][1], 0.0, EPS);
  ck_assert_double_eq_tol(res.matrix[1][0], 0.0, EPS);
  ck_assert_double_eq_tol(res.matrix[1][1], 0.0, EPS);
  s21_remove_matrix(&a);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(mult_number_invalid) {
  ck_assert_int_eq(s21_mult_number(NULL, 2.0, NULL), INCORRECT);
  matrix_t a = {0};
  s21_create_matrix(2, 2, &a);
  ck_assert_int_eq(s21_mult_number(&a, 2.0, NULL), INCORRECT);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(mult_matrix_basic) {
  matrix_t a = {0}, b = {0}, res = {0};
  s21_create_matrix(2, 3, &a);
  s21_create_matrix(3, 2, &b);
  a.matrix[0][0] = 1;
  a.matrix[0][1] = 2;
  a.matrix[0][2] = 3;
  a.matrix[1][0] = 4;
  a.matrix[1][1] = 5;
  a.matrix[1][2] = 6;
  b.matrix[0][0] = 7;
  b.matrix[0][1] = 8;
  b.matrix[1][0] = 9;
  b.matrix[1][1] = 10;
  b.matrix[2][0] = 11;
  b.matrix[2][1] = 12;
  ck_assert_int_eq(s21_mult_matrix(&a, &b, &res), OK);
  ck_assert_double_eq_tol(res.matrix[0][0], 58, EPS);
  ck_assert_double_eq_tol(res.matrix[0][1], 64, EPS);
  ck_assert_double_eq_tol(res.matrix[1][0], 139, EPS);
  ck_assert_double_eq_tol(res.matrix[1][1], 154, EPS);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(mult_matrix_invalid) {
  matrix_t a = {0}, b = {0}, res = {0};
  s21_create_matrix(2, 2, &a);
  s21_create_matrix(3, 3, &b);
  ck_assert_int_eq(s21_mult_matrix(&a, &b, &res), CALC_ERR);
  ck_assert_int_eq(s21_mult_matrix(NULL, &b, &res), INCORRECT);
  ck_assert_int_eq(s21_mult_matrix(&a, NULL, &res), INCORRECT);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
}
END_TEST

START_TEST(transpose_basic) {
  matrix_t a = {0}, res = {0};
  s21_create_matrix(2, 3, &a);
  a.matrix[0][0] = 1;
  a.matrix[0][1] = 2;
  a.matrix[0][2] = 3;
  a.matrix[1][0] = 4;
  a.matrix[1][1] = 5;
  a.matrix[1][2] = 6;
  ck_assert_int_eq(s21_transpose(&a, &res), OK);
  ck_assert_int_eq(res.rows, 3);
  ck_assert_int_eq(res.columns, 2);
  ck_assert_double_eq_tol(res.matrix[0][0], 1, EPS);
  ck_assert_double_eq_tol(res.matrix[0][1], 4, EPS);
  ck_assert_double_eq_tol(res.matrix[1][0], 2, EPS);
  ck_assert_double_eq_tol(res.matrix[1][1], 5, EPS);
  ck_assert_double_eq_tol(res.matrix[2][0], 3, EPS);
  ck_assert_double_eq_tol(res.matrix[2][1], 6, EPS);
  s21_remove_matrix(&a);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(transpose_invalid) {
  matrix_t a = {0};
  s21_create_matrix(2, 2, &a);
  ck_assert_int_eq(s21_transpose(NULL, &a), INCORRECT);
  ck_assert_int_eq(s21_transpose(&a, NULL), INCORRECT);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(det_1x1) {
  matrix_t a = {0};
  s21_create_matrix(1, 1, &a);
  a.matrix[0][0] = 5.0;
  double det = 0.0;
  ck_assert_int_eq(s21_determinant(&a, &det), OK);
  ck_assert_double_eq_tol(det, 5.0, EPS);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(det_2x2) {
  matrix_t a = {0};
  s21_create_matrix(2, 2, &a);
  a.matrix[0][0] = 1;
  a.matrix[0][1] = 2;
  a.matrix[1][0] = 3;
  a.matrix[1][1] = 4;
  double det = 0.0;
  ck_assert_int_eq(s21_determinant(&a, &det), OK);
  ck_assert_double_eq_tol(det, -2.0, EPS);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(det_3x3) {
  matrix_t a = {0};
  s21_create_matrix(3, 3, &a);
  a.matrix[0][0] = 1;
  a.matrix[0][1] = 2;
  a.matrix[0][2] = 3;
  a.matrix[1][0] = 4;
  a.matrix[1][1] = 5;
  a.matrix[1][2] = 6;
  a.matrix[2][0] = 7;
  a.matrix[2][1] = 8;
  a.matrix[2][2] = 9;
  double det = 0.0;
  ck_assert_int_eq(s21_determinant(&a, &det), OK);
  ck_assert_double_eq_tol(det, 0.0, EPS);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(det_4x4) {
  matrix_t a = {0};
  s21_create_matrix(4, 4, &a);
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++) a.matrix[i][j] = 0;
  a.matrix[0][0] = 1;
  a.matrix[1][1] = 2;
  a.matrix[2][2] = 3;
  a.matrix[3][3] = 4;
  double det = 0.0;
  ck_assert_int_eq(s21_determinant(&a, &det), OK);
  ck_assert_double_eq_tol(det, 24.0, EPS);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(det_invalid) {
  matrix_t a = {0};
  s21_create_matrix(2, 3, &a);
  double det = 0.0;
  ck_assert_int_eq(s21_determinant(&a, &det), INCORRECT);
  ck_assert_int_eq(s21_determinant(NULL, &det), INCORRECT);
  ck_assert_int_eq(s21_determinant(&a, NULL), INCORRECT);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(complements_2x2) {
  matrix_t a = {0}, res = {0};
  s21_create_matrix(2, 2, &a);
  a.matrix[0][0] = 1;
  a.matrix[0][1] = 2;
  a.matrix[1][0] = 3;
  a.matrix[1][1] = 4;
  ck_assert_int_eq(s21_calc_complements(&a, &res), OK);
  ck_assert_double_eq_tol(res.matrix[0][0], 4, EPS);
  ck_assert_double_eq_tol(res.matrix[0][1], -3, EPS);
  ck_assert_double_eq_tol(res.matrix[1][0], -2, EPS);
  ck_assert_double_eq_tol(res.matrix[1][1], 1, EPS);
  s21_remove_matrix(&a);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(complements_1x1) {
  matrix_t a = {0}, res = {0};
  s21_create_matrix(1, 1, &a);
  a.matrix[0][0] = 7.0;
  ck_assert_int_eq(s21_calc_complements(&a, &res), OK);
  ck_assert_double_eq_tol(res.matrix[0][0], 1.0, EPS);
  s21_remove_matrix(&a);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(complements_invalid) {
  matrix_t a = {0};
  s21_create_matrix(2, 3, &a);
  matrix_t res = {0};
  ck_assert_int_eq(s21_calc_complements(&a, &res), INCORRECT);
  ck_assert_int_eq(s21_calc_complements(NULL, &res), INCORRECT);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(inverse_2x2) {
  matrix_t a = {0}, inv = {0}, prod = {0}, ident = {0};
  s21_create_matrix(2, 2, &a);
  a.matrix[0][0] = 4;
  a.matrix[0][1] = 7;
  a.matrix[1][0] = 2;
  a.matrix[1][1] = 6;
  ck_assert_int_eq(s21_inverse_matrix(&a, &inv), OK);
  ck_assert_int_eq(s21_mult_matrix(&a, &inv, &prod), OK);
  s21_create_matrix(2, 2, &ident);
  ident.matrix[0][0] = 1;
  ident.matrix[0][1] = 0;
  ident.matrix[1][0] = 0;
  ident.matrix[1][1] = 1;
  ck_assert_int_eq(s21_eq_matrix(&prod, &ident), SUCCESS);
  s21_remove_matrix(&a);
  s21_remove_matrix(&inv);
  s21_remove_matrix(&prod);
  s21_remove_matrix(&ident);
}
END_TEST

START_TEST(inverse_singular) {
  matrix_t a = {0}, inv = {0};
  s21_create_matrix(2, 2, &a);
  a.matrix[0][0] = 1;
  a.matrix[0][1] = 2;
  a.matrix[1][0] = 2;
  a.matrix[1][1] = 4;
  ck_assert_int_eq(s21_inverse_matrix(&a, &inv), CALC_ERR);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(inverse_1x1) {
  matrix_t a = {0}, inv = {0};
  s21_create_matrix(1, 1, &a);
  a.matrix[0][0] = 5.0;
  ck_assert_int_eq(s21_inverse_matrix(&a, &inv), OK);
  ck_assert_double_eq_tol(inv.matrix[0][0], 0.2, EPS);
  s21_remove_matrix(&a);
  s21_remove_matrix(&inv);
}
END_TEST

START_TEST(inverse_identity_3x3) {
  matrix_t id = {0}, inv = {0}, m = {0}, prod = {0};
  s21_create_matrix(3, 3, &id);
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) id.matrix[i][j] = (i == j) ? 1.0 : 0.0;
  ck_assert_int_eq(s21_inverse_matrix(&id, &inv), OK);
  s21_create_matrix(3, 3, &m);
  m.matrix[0][0] = 5;
  m.matrix[0][1] = 6;
  m.matrix[0][2] = 7;
  m.matrix[1][0] = 1;
  m.matrix[1][1] = 2;
  m.matrix[1][2] = 3;
  m.matrix[2][0] = 4;
  m.matrix[2][1] = 5;
  m.matrix[2][2] = 6;
  ck_assert_int_eq(s21_mult_matrix(&m, &id, &prod), OK);
  ck_assert_int_eq(s21_eq_matrix(&prod, &m), SUCCESS);
  s21_remove_matrix(&id);
  s21_remove_matrix(&inv);
  s21_remove_matrix(&m);
  s21_remove_matrix(&prod);
}
END_TEST

START_TEST(inverse_invalid) {
  matrix_t a = {0}, inv = {0};
  s21_create_matrix(2, 3, &a);
  ck_assert_int_eq(s21_inverse_matrix(&a, &inv), INCORRECT);
  ck_assert_int_eq(s21_inverse_matrix(NULL, &inv), INCORRECT);
  s21_remove_matrix(&a);
}
END_TEST

Suite *matrix_suite(void) {
  Suite *s = suite_create("s21_matrix");
  TCase *tc_core = tcase_create("core");
  tcase_add_test(tc_core, create_positive);
  tcase_add_test(tc_core, create_negative);
  tcase_add_test(tc_core, remove_null);
  tcase_add_test(tc_core, eq_basic);
  tcase_add_test(tc_core, eq_invalid);
  tcase_add_test(tc_core, sum_basic);
  tcase_add_test(tc_core, sum_invalid);
  tcase_add_test(tc_core, sub_basic);
  tcase_add_test(tc_core, mult_number_basic);
  tcase_add_test(tc_core, mult_number_zero);
  tcase_add_test(tc_core, mult_number_invalid);
  tcase_add_test(tc_core, mult_matrix_basic);
  tcase_add_test(tc_core, mult_matrix_invalid);
  tcase_add_test(tc_core, transpose_basic);
  tcase_add_test(tc_core, transpose_invalid);
  tcase_add_test(tc_core, det_1x1);
  tcase_add_test(tc_core, det_2x2);
  tcase_add_test(tc_core, det_3x3);
  tcase_add_test(tc_core, det_4x4);
  tcase_add_test(tc_core, det_invalid);
  tcase_add_test(tc_core, complements_2x2);
  tcase_add_test(tc_core, complements_1x1);
  tcase_add_test(tc_core, complements_invalid);
  tcase_add_test(tc_core, inverse_2x2);
  tcase_add_test(tc_core, inverse_singular);
  tcase_add_test(tc_core, inverse_1x1);
  tcase_add_test(tc_core, inverse_identity_3x3);
  tcase_add_test(tc_core, inverse_invalid);
  suite_add_tcase(s, tc_core);
  return s;
}

int main(void) {
  Suite *s = matrix_suite();
  SRunner *r = srunner_create(s);
  srunner_run_all(r, CK_ENV);
  int fails = srunner_ntests_failed(r);
  srunner_free(r);
  return (fails == 0) ? 0 : 1;
}
