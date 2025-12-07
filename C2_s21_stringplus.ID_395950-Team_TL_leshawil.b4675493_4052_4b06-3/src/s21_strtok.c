#include "s21_string.h"

char *s21_strtok(char *str, const char *delim) {
  static char *last_token = S21_NULL;
  char *token_start;

  if (str != S21_NULL) {
    last_token = str;
  }

  if (last_token == S21_NULL) {
    return S21_NULL;
  }

  while (*last_token != '\0') {
    const char *delim_ptr = delim;
    int is_delimiter = 0;

    while (*delim_ptr != '\0') {
      if (*last_token == *delim_ptr) {
        is_delimiter = 1;
        break;
      }
      delim_ptr++;
    }

    if (!is_delimiter) {
      break;
    }

    last_token++;
  }

  if (*last_token == '\0') {
    last_token = S21_NULL;
    return S21_NULL;
  }

  token_start = last_token;

  while (*last_token != '\0') {
    const char *delim_ptr = delim;
    int is_delimiter = 0;

    while (*delim_ptr != '\0') {
      if (*last_token == *delim_ptr) {
        is_delimiter = 1;
        break;
      }
      delim_ptr++;
    }

    if (is_delimiter) {
      *last_token = '\0';
      last_token++;
      break;
    }

    last_token++;
  }

  if (*last_token == '\0') {
    last_token = S21_NULL;
  }

  return token_start;
}