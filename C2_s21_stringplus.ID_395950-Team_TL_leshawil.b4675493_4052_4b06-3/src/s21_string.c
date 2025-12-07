#include "s21_string.h"

/*
ищет первое вхождение символа c в первых n байтах блока памяти str

приводит str к типу unsigned char* (для побайтового поиска)
поочерёдно сравнивает каждый байт с (unsigned char)c
если найдет совпадение, возвращает указатель на этот байт
если не найдет за n итераций, возвращает NULL

*/

void *s21_memchr(const void *str, int c, s21_size_t n) {
  const unsigned char *buffer = (const unsigned char *)str;
  unsigned char target = (unsigned char)c;

  for (s21_size_t i = 0; i < n; ++i) {
    if (buffer[i] == target) {
      return (void *)(buffer + i);
    }
  }
  return S21_NULL;
}

/*
сравнивает первые n байтов блоков памяти str1 и str2.

побайтово сравнивает str1 и str2 как unsigned char*
если все байты равны, возвращает 0
если находит различие, возвращает разницу между несовпадающими байтами (str1[i]
- str2[i])

*/

int s21_memcmp(const void *str1, const void *str2, s21_size_t n) {
  const unsigned char *s1 = (const unsigned char *)str1;
  const unsigned char *s2 = (const unsigned char *)str2;
  int diff = 0;

  for (s21_size_t i = 0; i < n; ++i) {
    if (s1[i] != s2[i]) {
      diff = (int)s1[i] - (int)s2[i];
      break;
    }
  }
  return diff;
}

/*
копирует n байтов из src в dest

поочерёдно копирует байты из src в dest
не проверяет перекрытие областей (поведение не определено, если dest и src
пересекаются) возвращает указатель на dest

*/

void *s21_memcpy(void *dest, const void *src, s21_size_t n) {
  unsigned char *d = (unsigned char *)dest;
  const unsigned char *s = (const unsigned char *)src;

  for (s21_size_t i = 0; i < n; ++i) {
    d[i] = s[i];
  }
  return dest;
}

/*
заполняет первые n байтов блока памяти str значением c

приводит str к unsigned char*
записывает (unsigned char)c в каждый из первых n байтов
возвращает указатель на str

*/

void *s21_memset(void *str, int c, s21_size_t n) {
  unsigned char *buffer = (unsigned char *)str;
  unsigned char value = (unsigned char)c;

  for (s21_size_t i = 0; i < n; ++i) {
    buffer[i] = value;
  }
  return str;
}
