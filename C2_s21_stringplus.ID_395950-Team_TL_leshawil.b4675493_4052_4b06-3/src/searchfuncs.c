#include "s21_string.h"

/* выполняет поиск первого вхождения символа c (беззнаковый тип)
   в строке, на которую указывает аргумент str */
char *s21_strchr(const char *str, int c) {
  char *result = S21_NULL;
  const char *p = str;

  while (*p != '\0' && result == S21_NULL) {
    if ((unsigned char)*p == (unsigned char)c) {
      result = (char *)p;
    } else {
      p++;
    }
  }
  if (result == S21_NULL && (unsigned char)c == '\0') {
    result = (char *)p;
  }
  return result;
}

/* выполняет поиск последнего вхождения символа c (беззнаковый тип)
   в строке, на которую указывает аргумент str */
char *s21_strrchr(const char *str, int c) {
  char *result = S21_NULL;
  const char *p = str;
  const char *last_occurrence = S21_NULL;

  while (*p != '\0') {
    if ((unsigned char)*p == (unsigned char)c) {
      last_occurrence = p;
    }
    p++;
  }
  if ((unsigned char)c == '\0') {
    result = (char *)p;
  } else if (last_occurrence != S21_NULL) {
    result = (char *)last_occurrence;
  }
  return result;
}

/* находит первый символ в строке str1, который соответствует
   любому символу, указанному в str2 */
char *s21_strpbrk(const char *str1, const char *str2) {
  char *result = S21_NULL;
  const char *p = str1;

  while (*p != '\0' && result == S21_NULL) {
    const char *q = str2;
    while (*q != '\0' && result == S21_NULL) {
      if ((unsigned char)*p == (unsigned char)*q) {
        result = (char *)p;
      } else {
        q++;
      }
    }
    if (result == S21_NULL) {
      p++;
    }
  }
  return result;
}

/* находит первое вхождение всей строки needle (не включая
   завершающий нулевой символ), которая появляется в строке haystack */
char *s21_strstr(const char *haystack, const char *needle) {
  char *result = S21_NULL;
  const char *p = haystack;

  if (*needle == '\0') {
    result = (char *)haystack;
  } else {
    while (*p != '\0' && result == S21_NULL) {
      if ((unsigned char)*p == (unsigned char)*needle) {
        const char *h = p + 1;
        const char *n = needle + 1;
        while (*n != '\0' && *h != '\0' &&
               (unsigned char)*h == (unsigned char)*n) {
          h++;
          n++;
        }
        if (*n == '\0') {
          result = (char *)p;
        }
      }
      if (result == S21_NULL) {
        p++;
      }
    }
  }
  return result;
}