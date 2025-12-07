#ifndef S21_MATRIX_OPP_H
#define S21_MATRIX_OPP_H

#include <cmath>
#include <stdexcept>

#define EPSILON 1e-7

class S21Matrix {
 private:
  int rows_, cols_;
  double** matrix_;

  void AllocateMatrix();
  void DeallocateMatrix();
  void CopyMatrix(const S21Matrix& other);

 public:
  S21Matrix();
  S21Matrix(int rows, int cols);
  S21Matrix(const S21Matrix& other);
  S21Matrix(S21Matrix&& other) noexcept;
  ~S21Matrix();

  int get_rows() const { return rows_; }
  int get_cols() const { return cols_; }
  void set_rows(int rows);
  void set_cols(int cols);

  bool EqMatrix(const S21Matrix& other) const;
  void SumMatrix(const S21Matrix& other);
  void SubMatrix(const S21Matrix& other);
  void MulNumber(const double num);
  void MulMatrix(const S21Matrix& other);
  S21Matrix Transpose() const;
  S21Matrix GetMinor(int excluded_row, int excluded_col) const;
  S21Matrix CalcComplements() const;
  double Determinant() const;
  S21Matrix InverseMatrix() const;

  S21Matrix operator+(const S21Matrix& other) const;
  S21Matrix operator-(const S21Matrix& other) const;
  S21Matrix operator*(const S21Matrix& other) const;
  S21Matrix operator*(double num) const;
  friend S21Matrix operator*(double num, const S21Matrix& matrix);
  bool operator==(const S21Matrix& other) const;
  S21Matrix& operator=(const S21Matrix& other);
  S21Matrix& operator=(S21Matrix&& other) noexcept;
  S21Matrix& operator+=(const S21Matrix& other);
  S21Matrix& operator-=(const S21Matrix& other);
  S21Matrix& operator*=(const S21Matrix& other);
  S21Matrix& operator*=(double num);
  double& operator()(int i, int j);
  const double& operator()(int i, int j) const;
};

#endif