#include "s21_string.h"

s21_size_t s21_strcspn(const char *str1, const char *str2) {
  s21_size_t count = 0;

  if (str1 == S21_NULL || str2 == S21_NULL) {
    return 0;
  }

  while (str1[count] != '\0') {
    const char *reject_ptr = str2;

    while (*reject_ptr != '\0') {
      if (str1[count] == *reject_ptr) {
        return count;
      }
      reject_ptr++;
    }

    count++;
  }

  return count;
}