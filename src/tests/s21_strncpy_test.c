#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

START_TEST(s21_strncpy_basic) {
  char src[] = "hello";
  char dest1[10] = {0};
  char dest2[10] = {0};

  strncpy(dest1, src, 5);
  s21_strncpy(dest2, src, 5);

  ck_assert_mem_eq(dest1, dest2, 5);
}
END_TEST

START_TEST(s21_strncpy_zero) {
  char src[] = "abc";
  char dest1[5] = {1, 2, 3, 4, 5};
  char dest2[5] = {1, 2, 3, 4, 5};

  // strncpy in string.h throw error: ‘strncpy’ destination unchanged after
  // copying no bytes check out only our function
  s21_strncpy(dest2, src, 0);

  ck_assert_int_eq(memcmp(dest2, dest1, 5), 0);
}
END_TEST

START_TEST(s21_strncpy_partial) {
  char src[] = "abcdef";
  char dest1[10] = "----------";
  char dest2[10] = "----------";

  strncpy(dest1, src, 3);
  s21_strncpy(dest2, src, 3);

  ck_assert_mem_eq(dest1, dest2, 10);
}
END_TEST

START_TEST(s21_strncpy_empty_dest) {
  char src[] = "abc";
  char dest1[5] = "";
  char dest2[5] = "";

  strncpy(dest1, src, 3);
  s21_strncpy(dest2, src, 3);

  ck_assert_mem_eq(dest1, dest2, 5);
}
END_TEST

START_TEST(s21_strncpy_empty_src) {
  char src[] = "";
  char dest1[5] = "1234";
  char dest2[5] = "1234";

  strncpy(dest1, src, 4);
  s21_strncpy(dest2, src, 4);

  ck_assert_mem_eq(dest1, dest2, 5);
}
END_TEST

START_TEST(s21_strncpy_n_greater) {
  char src[] = "abc";
  char dest1[6] = "xxxxx";
  char dest2[6] = "xxxxx";

  strncpy(dest1, src, 5);
  s21_strncpy(dest2, src, 5);

  ck_assert_mem_eq(dest1, dest2, 6);
}
END_TEST

START_TEST(s21_strncpy_long) {
  char src[50];
  char dest1[50] = {0};
  char dest2[50] = {0};

  for (int i = 0; i < 50; i++) src[i] = (char)(i + 1);

  strncpy(dest1, src, 50);
  s21_strncpy(dest2, src, 50);

  ck_assert_mem_eq(dest1, dest2, 50);
}
END_TEST

Suite *s21_strncpy_suite(void) {
  Suite *s = suite_create("s21_strncpy");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, s21_strncpy_basic);
  tcase_add_test(tc, s21_strncpy_zero);
  tcase_add_test(tc, s21_strncpy_partial);
  tcase_add_test(tc, s21_strncpy_empty_dest);
  tcase_add_test(tc, s21_strncpy_empty_src);
  tcase_add_test(tc, s21_strncpy_n_greater);
  tcase_add_test(tc, s21_strncpy_long);

  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_strncpy_suite)
