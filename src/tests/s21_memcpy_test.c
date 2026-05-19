#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

START_TEST(s21_memcpy_basic) {
  const char *src = "abcdefgh";
  char dest1[10];
  char dest2[10];

  memcpy(dest1, src, 8);
  s21_memcpy(dest2, src, 8);

  ck_assert_mem_eq(dest1, dest2, 8);
}
END_TEST

START_TEST(s21_memcpy_zero) {
  const char *src = "1234";
  char dest1[5] = {1, 2, 3, 4, 5};
  char dest2[5] = {1, 2, 3, 4, 5};

  size_t n = 0;
  memcpy(dest1, src, n);
  s21_memcpy(dest2, src, n);

  ck_assert_mem_eq(dest1, dest2, 5);
}
END_TEST

START_TEST(s21_memcpy_partial) {
  const char *src = "Hello!";
  char dest1[6] = "------";
  char dest2[6] = "------";

  memcpy(dest1, src, 3);
  s21_memcpy(dest2, src, 3);

  ck_assert_mem_eq(dest1, dest2, 6);
}
END_TEST

START_TEST(s21_memcpy_long) {
  char src[50];
  char dest1[50] = {0};
  char dest2[50] = {0};

  for (int i = 0; i < 50; i++) src[i] = (char)(i + 1);

  memcpy(dest1, src, 50);
  s21_memcpy(dest2, src, 50);

  ck_assert_mem_eq(dest1, dest2, 50);
}
END_TEST

Suite *s21_memcpy_suite(void) {
  Suite *s = suite_create("s21_memcpy");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, s21_memcpy_basic);
  tcase_add_test(tc, s21_memcpy_zero);
  tcase_add_test(tc, s21_memcpy_partial);
  tcase_add_test(tc, s21_memcpy_long);

  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_memcpy_suite)
