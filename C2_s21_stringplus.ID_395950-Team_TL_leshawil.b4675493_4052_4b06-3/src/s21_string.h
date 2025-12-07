#ifndef S21_STRING_H_
#define S21_STRING_H_

#include <limits.h>  // <-- УБЕДИТЕСЬ, ЧТО ЭТА СТРОКА ЕСТЬ
#include <stdarg.h>
#include <stdlib.h>

typedef unsigned long s21_size_t;
#define S21_NULL ((void *)0)

typedef struct {
  int minus;             // флаг '-' (выравнивание влево)
  int plus;              // флаг '+' (явный знак)
  int space;             // флаг ' ' (пробел)
  int width;             // ширина поля
  int precision;         // точность
  int is_precision_set;  // флаг установленной точности
  char length;           // модификатор длины (h, l)
} format_specifier;

void *s21_memchr(const void *str, int c, s21_size_t n);
int s21_memcmp(const void *str1, const void *str2, s21_size_t n);
void *s21_memcpy(void *dest, const void *src, s21_size_t n);
void *s21_memset(void *str, int c, s21_size_t n);
char *s21_strncat(char *dest, const char *src, s21_size_t n);
char *s21_strchr(const char *str, int c);
int s21_strncmp(const char *str1, const char *str2, s21_size_t n);
char *s21_strncpy(char *dest, const char *src, s21_size_t n);
s21_size_t s21_strcspn(const char *str1, const char *str2);
char *s21_strerror(int errnum);
s21_size_t s21_strlen(const char *str);
char *s21_strpbrk(const char *str1, const char *str2);
char *s21_strrchr(const char *str, int c);
char *s21_strstr(const char *haystack, const char *needle);
char *s21_strtok(char *str, const char *delim);

// Функция sprintf
int s21_sprintf(char *str, const char *format, ...);

#endif