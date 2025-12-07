/* s21_strncat - конкатенация строк. Добавляет строку,
 на которую указывает src, в конец строки, на которую указывает dest,
 длиной до n символов.

s21_strncmp - сравнение строк. Сравнивает не более первых n байтов str1 и str2.

s21_strncpy - копирование строк. Копирует до n символов
 из строки, на которую указывает src, в dest.

s21_strlen - вычисление длины строки. Вычисляет длину строки str,
не включая завершающий нулевой символ. */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>  //для тестов
#include <string.h>  //для тестов

#include "s21_string.h"

char *s21_strncat(char *dest, const char *src, s21_size_t n) {
  char *destination = dest;

  while (*dest != '\0') {
    dest++;
  }

  while (n > 0 && *src != '\0') {
    *dest++ = *src++;
    n--;
  }

  *dest = '\0';

  return destination;
}

int s21_strncmp(const char *str1, const char *str2, s21_size_t n) {
  if (n == 0) {
    return 0;
  }

  while (n > 0) {
    if (*str1 != *str2) {
      return ((unsigned char)*str1 - (unsigned char)*str2);
    }
    if (*str1 == '\0') {
      break;
    }
    str1++;
    str2++;
    n--;
  }
  return 0;
}

char *s21_strncpy(char *dest, const char *src, s21_size_t n) {
  char *destination = dest;

  while (n > 0 && *src != '\0') {
    *dest++ = *src++;
    n--;
  }

  while (n > 0) {
    *dest++ = '\0';
    n--;
  }
  return destination;
}

s21_size_t s21_strlen(const char *str) {
  s21_size_t result = 0;
  while (*str != '\0') {
    str++;
    result++;
  }
  return result;
}