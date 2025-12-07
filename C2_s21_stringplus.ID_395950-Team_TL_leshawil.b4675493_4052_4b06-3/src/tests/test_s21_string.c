#include <check.h>
#include <limits.h>  // Для INT_MIN, UINT_MAX и т.д.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

int sign(int x) {
  if (x > 0) return 1;
  if (x < 0) return -1;
  return 0;
}

START_TEST(test_memchr_full) {
  char str[] = "Hello, World!";
  size_t len = strlen(str);
  ck_assert_ptr_eq(s21_memchr(str, 'W', len), memchr(str, 'W', len));
  ck_assert_ptr_eq(s21_memchr(str, 'H', len), memchr(str, 'H', len));
  ck_assert_ptr_eq(s21_memchr(str, '!', len), memchr(str, '!', len));
  ck_assert_ptr_eq(s21_memchr(str, 'Z', len), memchr(str, 'Z', len));
  ck_assert_ptr_eq(s21_memchr(str, '\0', len + 1), memchr(str, '\0', len + 1));
  ck_assert_ptr_eq(s21_memchr(str, 'o', 5), memchr(str, 'o', 5));
  ck_assert_ptr_eq(s21_memchr(str, 'W', 0), memchr(str, 'W', 0));
  char empty[] = "";
  ck_assert_ptr_eq(s21_memchr(empty, 'a', 0), memchr(empty, 'a', 0));
}
END_TEST

START_TEST(test_memcmp_full) {
  char s1[] = "Hello";
  char s2[] = "Hello, World!";
  char s3[] = "Hello";
  char s4[] = "Helo";
  ck_assert_int_eq(sign(s21_memcmp(s1, s3, 5)), sign(memcmp(s1, s3, 5)));
  ck_assert_int_eq(sign(s21_memcmp(s1, s2, 6)), sign(memcmp(s1, s2, 6)));
  ck_assert_int_eq(sign(s21_memcmp(s2, s1, 6)), sign(memcmp(s2, s1, 6)));
  ck_assert_int_eq(sign(s21_memcmp(s1, s4, 4)), sign(memcmp(s1, s4, 4)));
  ck_assert_int_eq(s21_memcmp(s1, s2, 0), memcmp(s1, s2, 0));
}
END_TEST

START_TEST(test_memcpy_full) {
  char src[] = "Test string for memcpy";
  char dest1[50] = {0};
  char dest2[50] = {0};
  s21_memcpy(dest1, src, strlen(src) + 1);
  memcpy(dest2, src, strlen(src) + 1);
  ck_assert_str_eq(dest1, dest2);

  s21_memcpy(dest1, "123", 3);
  memcpy(dest2, "123", 3);
  ck_assert_mem_eq(dest1, dest2, 3);

  s21_memcpy(dest1, "abc", 0);
  memcpy(dest2, "abc", 0);
  ck_assert_mem_eq(dest1, dest2, 50);
}
END_TEST

START_TEST(test_memset_full) {
  char str1[20] = "Hello, World!";
  char str2[20] = "Hello, World!";
  s21_memset(str1, 'A', 5);
  memset(str2, 'A', 5);
  ck_assert_str_eq(str1, str2);

  s21_memset(str1, 'B', 19);
  str1[19] = '\0';
  memset(str2, 'B', 19);
  str2[19] = '\0';
  ck_assert_mem_eq(str1, str2, 20);

  s21_memset(str1, 'C', 0);
  memset(str2, 'C', (0));
  ck_assert_mem_eq(str1, str2, 20);
}
END_TEST

START_TEST(test_strncat_full) {
  char dest1[50], dest2[50];

  strcpy(dest1, "Hello");
  strcpy(dest2, "Hello");
  s21_strncat(dest1, ", World!", 8);
  strncat(dest2, ", World!", 8);
  ck_assert_str_eq(dest1, dest2);

  strcpy(dest1, "Hello");
  strcpy(dest2, "Hello");
  s21_strncat(dest1, ", World!", 3);
  strncat(dest2, ", World!", 3);
  ck_assert_str_eq(dest1, dest2);

  strcpy(dest1, "Hello");
  strcpy(dest2, "Hello");
  s21_strncat(dest1, "", 5);
  strncat(dest2, "", 5);
  ck_assert_str_eq(dest1, dest2);

  strcpy(dest1, "");
  strcpy(dest2, "");
  s21_strncat(dest1, "World", 5);
  strncat(dest2, "World", 5);
  ck_assert_str_eq(dest1, dest2);

  strcpy(dest1, "Hello");
  strcpy(dest2, "Hello");
  s21_strncat(dest1, ", World!", 0);
  strncat(dest2, ", World!", 0);
  ck_assert_str_eq(dest1, dest2);
}
END_TEST

START_TEST(test_strchr_full) {
  const char *str = "Hello, World!";
  ck_assert_ptr_eq(s21_strchr(str, 'W'), strchr(str, 'W'));
  ck_assert_ptr_eq(s21_strchr(str, 'H'), strchr(str, 'H'));
  ck_assert_ptr_eq(s21_strchr(str, '!'), strchr(str, '!'));
  ck_assert_ptr_eq(s21_strchr(str, 'Z'), strchr(str, 'Z'));
  ck_assert_ptr_eq(s21_strchr(str, '\0'), strchr(str, '\0'));
  const char *empty = "";
  ck_assert_ptr_eq(s21_strchr(empty, 'a'), strchr(empty, 'a'));
  ck_assert_ptr_eq(s21_strchr(empty, '\0'), strchr(empty, '\0'));
}
END_TEST

START_TEST(test_strncmp_full) {
  char s1[] = "Hello";
  char s2[] = "Hello, World!";
  char s3[] = "Hello";
  char s4[] = "Helo";
  ck_assert_int_eq(sign(s21_strncmp(s1, s3, 5)), sign(strncmp(s1, s3, 5)));
  ck_assert_int_eq(sign(s21_strncmp(s1, s2, 6)), sign(strncmp(s1, s2, 6)));
  ck_assert_int_eq(sign(s21_strncmp(s2, s1, 6)), sign(strncmp(s2, s1, 6)));
  ck_assert_int_eq(sign(s21_strncmp(s1, s4, 4)), sign(strncmp(s1, s4, 4)));
  ck_assert_int_eq(s21_strncmp(s1, s2, 0), strncmp(s1, s2, 0));
  ck_assert_int_eq(sign(s21_strncmp("abc", "abd", 2)),
                   sign(strncmp("abc", "abd", 2)));
}
END_TEST

START_TEST(test_strncpy_full) {
  char src[] = "Test String";
  char dest1[20], dest2[20];

  memset(dest1, 'A', 19);
  dest1[19] = '\0';
  memset(dest2, 'A', 19);
  dest2[19] = '\0';
  s21_strncpy(dest1, src, 5);
  strncpy(dest2, src, 5);
  ck_assert_mem_eq(dest1, dest2, 20);

  memset(dest1, 'A', 19);
  dest1[19] = '\0';
  memset(dest2, 'A', 19);
  dest2[19] = '\0';
  s21_strncpy(dest1, src, 11);
  strncpy(dest2, src, 11);
  ck_assert_mem_eq(dest1, dest2, 20);

  memset(dest1, 'A', 19);
  dest1[19] = '\0';
  memset(dest2, 'A', 19);
  dest2[19] = '\0';
  s21_strncpy(dest1, src, 15);
  strncpy(dest2, src, 15);
  ck_assert_mem_eq(dest1, dest2, 20);

  memset(dest1, 'A', 19);
  dest1[19] = '\0';
  memset(dest2, 'A', 19);
  dest2[19] = '\0';
  s21_strncpy(dest1, "", 5);
  strncpy(dest2, "", 5);
  ck_assert_mem_eq(dest1, dest2, 20);
}
END_TEST

START_TEST(test_strcspn_full) {
  ck_assert_uint_eq(s21_strcspn("Hello, World!", "Wrd"),
                    strcspn("Hello, World!", "Wrd"));
  ck_assert_uint_eq(s21_strcspn("Hello, World!", "xyz"),
                    strcspn("Hello, World!", "xyz"));
  ck_assert_uint_eq(s21_strcspn("", "abc"), strcspn("", "abc"));
  ck_assert_uint_eq(s21_strcspn("abc", ""), strcspn("abc", ""));
  ck_assert_uint_eq(s21_strcspn("abc", "a"), strcspn("abc", "a"));
}
END_TEST

START_TEST(test_strerror_full) {
  for (int i = -10; i <= 150; i++) {
    ck_assert_str_eq(s21_strerror(i), strerror(i));
  }
  ck_assert_str_eq(s21_strerror(999), strerror(999));
  ck_assert_str_eq(s21_strerror(-1), strerror(-1));
}
END_TEST

START_TEST(test_strlen_full) {
  ck_assert_uint_eq(s21_strlen("Hello, World!"), strlen("Hello, World!"));
  ck_assert_uint_eq(s21_strlen(""), strlen(""));
  ck_assert_uint_eq(s21_strlen("   "), strlen("   "));
  ck_assert_uint_eq(s21_strlen("Hello\n\t\r"), strlen("Hello\n\t\r"));
}
END_TEST

START_TEST(test_strpbrk_full) {
  const char *str = "Hello, World!";
  ck_assert_ptr_eq(s21_strpbrk(str, "Wrd"), strpbrk(str, "Wrd"));
  ck_assert_ptr_eq(s21_strpbrk(str, "xyz"), strpbrk(str, "xyz"));
  ck_assert_ptr_eq(s21_strpbrk("", "abc"), strpbrk("", "abc"));
  ck_assert_ptr_eq(s21_strpbrk("abc", ""), strpbrk("abc", ""));
  ck_assert_ptr_eq(s21_strpbrk(str, "H"), strpbrk(str, "H"));
}
END_TEST

START_TEST(test_strrchr_full) {
  const char *str = "Hello, World! Hello!";
  ck_assert_ptr_eq(s21_strrchr(str, 'o'), strrchr(str, 'o'));
  ck_assert_ptr_eq(s21_strrchr(str, 'H'), strrchr(str, 'H'));
  ck_assert_ptr_eq(s21_strrchr(str, '!'), strrchr(str, '!'));
  ck_assert_ptr_eq(s21_strrchr(str, 'Z'), strrchr(str, 'Z'));
  ck_assert_ptr_eq(s21_strrchr(str, '\0'), strrchr(str, '\0'));
  const char *empty = "";
  ck_assert_ptr_eq(s21_strrchr(empty, 'a'), strrchr(empty, 'a'));
}
END_TEST

START_TEST(test_strstr_full) {
  const char *haystack = "Hello, World! Hello!";
  ck_assert_ptr_eq(s21_strstr(haystack, "World"), strstr(haystack, "World"));
  ck_assert_ptr_eq(s21_strstr(haystack, "xyz"), strstr(haystack, "xyz"));
  ck_assert_ptr_eq(s21_strstr(haystack, ""), strstr(haystack, ""));
  ck_assert_ptr_eq(s21_strstr("", "abc"), strstr("", "abc"));
  ck_assert_ptr_eq(s21_strstr(haystack, "Hello"), strstr(haystack, "Hello"));
  ck_assert_ptr_eq(s21_strstr(haystack, "lo!"), strstr(haystack, "lo!"));
}
END_TEST

START_TEST(test_strtok_full) {
  char str1[] = "  Hello,World!How;Are:You.  ";
  char str2[] = "  Hello,World!How;Are:You.  ";
  const char *delim = ",!;: .";
  char *token1 = strtok(str1, delim);
  char *token2 = s21_strtok(str2, delim);
  while (token1 != NULL || token2 != NULL) {
    ck_assert_ptr_ne(token1, NULL);  // Дополнительные проверки
    ck_assert_ptr_ne(token2, NULL);
    ck_assert_str_eq(token1, token2);
    token1 = strtok(NULL, delim);
    token2 = s21_strtok(NULL, delim);
  }
  ck_assert_ptr_null(token1);
  ck_assert_ptr_null(token2);

  // Дополнительные тесты для strtok
  char str3[] = "one/two/three";
  char str4[] = "one/two/three";
  const char *delim2 = "/";
  ck_assert_str_eq(s21_strtok(str3, delim2), strtok(str4, delim2));
  ck_assert_str_eq(s21_strtok(NULL, delim2), strtok(NULL, delim2));
  ck_assert_str_eq(s21_strtok(NULL, delim2), strtok(NULL, delim2));
  ck_assert_ptr_null(s21_strtok(NULL, delim2));
  ck_assert_ptr_null(strtok(NULL, delim2));

  char str5[] = "only_one_token";
  char str6[] = "only_one_token";
  const char *delim3 = ":";
  ck_assert_str_eq(s21_strtok(str5, delim3), strtok(str6, delim3));
  ck_assert_ptr_null(s21_strtok(NULL, delim3));
  ck_assert_ptr_null(strtok(NULL, delim3));

  char str7[] = "delim_at_start";
  char str8[] = "delim_at_start";
  const char *delim4 = "d";
  ck_assert_str_eq(s21_strtok(str7, delim4), strtok(str8, delim4));
}
END_TEST

START_TEST(test_sprintf_char) {
  char s21_buffer[50], std_buffer[50];
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Char: %c", 'A'),
                   sprintf(std_buffer, "Char: %c", 'A'));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Char: %5c", 'B'),
                   sprintf(std_buffer, "Char: %5c", 'B'));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Char: %-5c end", 'C'),
                   sprintf(std_buffer, "Char: %-5c end", 'C'));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Char: %c %c", 'X', 'Y'),
                   sprintf(std_buffer, "Char: %c %c", 'X', 'Y'));
  ck_assert_str_eq(s21_buffer, std_buffer);
}
END_TEST

START_TEST(test_sprintf_string) {
  char s21_buffer[100], std_buffer[100];
  ck_assert_int_eq(s21_sprintf(s21_buffer, "String: %s", "Hello"),
                   sprintf(std_buffer, "String: %s", "Hello"));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "String: %10s", "Hello"),
                   sprintf(std_buffer, "String: %10s", "Hello"));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "String: %-10s end", "Hello"),
                   sprintf(std_buffer, "String: %-10s end", "Hello"));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "String: %.3s", "Hello World"),
                   sprintf(std_buffer, "String: %.3s", "Hello World"));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "String: %10.3s", "Hello World"),
                   sprintf(std_buffer, "String: %10.3s", "Hello World"));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(
      s21_sprintf(s21_buffer, "String: %-10.3s end", "Hello World"),
      sprintf(std_buffer, "String: %-10.3s end", "Hello World"));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Null: %s", (char *)NULL),
                   sprintf(std_buffer, "Null: %s", "(null)"));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Empty: %s", ""),
                   sprintf(std_buffer, "Empty: %s", ""));
  ck_assert_str_eq(s21_buffer, std_buffer);
}
END_TEST

START_TEST(test_sprintf_decimal) {
  char s21_buffer[100], std_buffer[100];
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Dec: %d", 123),
                   sprintf(std_buffer, "Dec: %d", 123));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Dec: %d", -123),
                   sprintf(std_buffer, "Dec: %d", -123));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Dec: %+d", 123),
                   sprintf(std_buffer, "Dec: %+d", 123));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Dec: %+d", -123),
                   sprintf(std_buffer, "Dec: %+d", -123));
  ck_assert_str_eq(s21_buffer, std_buffer);  // THIS IS THE FIX
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Dec: % d", 123),
                   sprintf(std_buffer, "Dec: % d", 123));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Dec: % d", -123),
                   sprintf(std_buffer, "Dec: % d", -123));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Dec: %10d", 123),
                   sprintf(std_buffer, "Dec: %10d", 123));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Dec: %-10d end", 123),
                   sprintf(std_buffer, "Dec: %-10d end", 123));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Dec: %.5d", 123),
                   sprintf(std_buffer, "Dec: %.5d", 123));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Dec: %10.5d", 123),
                   sprintf(std_buffer, "Dec: %10.5d", 123));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Dec: %-10.5d end", 123),
                   sprintf(std_buffer, "Dec: %-10.5d end", 123));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(
      s21_sprintf(s21_buffer, "Dec: %hd %ld", (short)12, 123456789L),
      sprintf(std_buffer, "Dec: %hd %ld", (short)12, 123456789L));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Dec: %d %d", INT_MIN, INT_MAX),
                   sprintf(std_buffer, "Dec: %d %d", INT_MIN, INT_MAX));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(
      s21_sprintf(s21_buffer, "Dec: %.0d", 0),
      sprintf(std_buffer, "Dec: %.0d", 0));  // Precision 0, value 0
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Dec: %05d", 123),
                   sprintf(std_buffer, "Dec: %05d", 123));  // Zero padding
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(
      s21_sprintf(s21_buffer, "Dec: %05d", -123),
      sprintf(std_buffer, "Dec: %05d", -123));  // Zero padding negative
  ck_assert_str_eq(s21_buffer, std_buffer);
}
END_TEST

START_TEST(test_sprintf_float) {
  char s21_buffer[100], std_buffer[100];
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Float: %f", 123.456),
                   sprintf(std_buffer, "Float: %f", 123.456));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Float: %.2f", 123.456),
                   sprintf(std_buffer, "Float: %.2f", 123.456));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Float: %10.2f", 123.456),
                   sprintf(std_buffer, "Float: %10.2f", 123.456));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Float: %-10.2f end", 123.456),
                   sprintf(std_buffer, "Float: %-10.2f end", 123.456));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Float: %+f", 123.456),
                   sprintf(std_buffer, "Float: %+f", 123.456));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Float: % f", 123.456),
                   sprintf(std_buffer, "Float: % f", 123.456));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Float: %f", -123.456),
                   sprintf(std_buffer, "Float: %f", -123.456));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(
      s21_sprintf(s21_buffer, "Float: %.0f", 123.6),
      sprintf(std_buffer, "Float: %.0f", 123.6));  // Precision 0, rounding
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(
      s21_sprintf(s21_buffer, "Float: %.0f", 123.4),
      sprintf(std_buffer, "Float: %.0f", 123.4));  // Precision 0, no rounding
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Float: %f", 0.0),
                   sprintf(std_buffer, "Float: %f", 0.0));  // Zero float
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(
      s21_sprintf(s21_buffer, "Float: %f", -0.0),
      sprintf(std_buffer, "Float: %f", -0.0));  // Negative zero float
  ck_assert_str_eq(s21_buffer, std_buffer);
}
END_TEST

START_TEST(test_sprintf_unsigned) {
  char s21_buffer[100], std_buffer[100];
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Unsigned: %u", 123u),
                   sprintf(std_buffer, "Unsigned: %u", 123u));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Unsigned: %u", UINT_MAX),
                   sprintf(std_buffer, "Unsigned: %u", UINT_MAX));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Unsigned: %15u", 123u),
                   sprintf(std_buffer, "Unsigned: %15u", 123u));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Unsigned: %-15u end", 123u),
                   sprintf(std_buffer, "Unsigned: %-15u end", 123u));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Unsigned: %.8u", 123u),
                   sprintf(std_buffer, "Unsigned: %.8u", 123u));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(
      s21_sprintf(s21_buffer, "Unsigned: %hu %lu", (unsigned short)12,
                  ULONG_MAX),
      sprintf(std_buffer, "Unsigned: %hu %lu", (unsigned short)12, ULONG_MAX));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(
      s21_sprintf(s21_buffer, "Unsigned: %.0u", 0u),
      sprintf(std_buffer, "Unsigned: %.0u", 0u));  // Precision 0, value 0
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(
      s21_sprintf(s21_buffer, "Unsigned: %05u", 123u),
      sprintf(std_buffer, "Unsigned: %05u", 123u));  // Zero padding
  ck_assert_str_eq(s21_buffer, std_buffer);
}
END_TEST

START_TEST(test_sprintf_percent) {
  char s21_buffer[50], std_buffer[50];
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Percent: %%"),
                   sprintf(std_buffer, "Percent: %%"));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Percent: %%%%"),
                   sprintf(std_buffer, "Percent: %%%%"));
  ck_assert_str_eq(s21_buffer, std_buffer);
}
END_TEST

START_TEST(test_sprintf_mixed) {
  char s21_buffer[200], std_buffer[200];
  ck_assert_int_eq(
      s21_sprintf(s21_buffer, "Mix: %c %-10d %.2f %s %%", 'Z', -987, 3.14,
                  "end"),
      sprintf(std_buffer, "Mix: %c %-10d %.2f %s %%", 'Z', -987, 3.14, "end"));
  ck_assert_str_eq(s21_buffer, std_buffer);
  ck_assert_int_eq(s21_sprintf(s21_buffer, "Another mix: %d %u %s", -5, 12345u,
                               "string_example"),
                   sprintf(std_buffer, "Another mix: %d %u %s", -5, 12345u,
                           "string_example"));
  ck_assert_str_eq(s21_buffer, std_buffer);
}
END_TEST

Suite *s21_string_suite(void) {
  Suite *s = suite_create("s21_string");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_memchr_full);
  tcase_add_test(tc_core, test_memcmp_full);
  tcase_add_test(tc_core, test_memcpy_full);
  tcase_add_test(tc_core, test_memset_full);
  tcase_add_test(tc_core, test_strncat_full);
  tcase_add_test(tc_core, test_strchr_full);
  tcase_add_test(tc_core, test_strncmp_full);
  tcase_add_test(tc_core, test_strncpy_full);
  tcase_add_test(tc_core, test_strcspn_full);
  tcase_add_test(tc_core, test_strerror_full);
  tcase_add_test(tc_core, test_strlen_full);
  tcase_add_test(tc_core, test_strpbrk_full);
  tcase_add_test(tc_core, test_strrchr_full);
  tcase_add_test(tc_core, test_strstr_full);
  tcase_add_test(tc_core, test_strtok_full);

  tcase_add_test(tc_core, test_sprintf_char);
  tcase_add_test(tc_core, test_sprintf_string);
  tcase_add_test(tc_core, test_sprintf_decimal);
  tcase_add_test(tc_core, test_sprintf_float);
  tcase_add_test(tc_core, test_sprintf_unsigned);
  tcase_add_test(tc_core, test_sprintf_percent);
  tcase_add_test(tc_core, test_sprintf_mixed);

  suite_add_tcase(s, tc_core);
  return s;
}

int main(void) {
  int number_failed;
  Suite *s = s21_string_suite();
  SRunner *sr = srunner_create(s);

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}