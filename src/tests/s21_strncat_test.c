#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

START_TEST(s21_strncat_basic) {
  char dest1[20] = "Hello, ";
  char dest2[20] = "Hello, ";
  const char *src = "world!";

  strncat(dest1, src, 6);
  s21_strncat(dest2, src, 6);

  ck_assert_str_eq(dest1, dest2);
}
END_TEST

START_TEST(s21_strncat_zero) {
  char dest1[10] = "Hello";
  char dest2[10] = "Hello";
  const char *src = "world";

  strncat(dest1, src, 0);
  s21_strncat(dest2, src, 0);

  ck_assert_str_eq(dest1, dest2);
}
END_TEST

START_TEST(s21_strncat_partial) {
  char dest1[20] = "Hi, ";
  char dest2[20] = "Hi, ";
  const char *src = "there!";

  strncat(dest1, src, 3);
  s21_strncat(dest2, src, 3);

  ck_assert_str_eq(dest1, dest2);
}
END_TEST

START_TEST(s21_strncat_empty_dest) {
  char dest1[10] = "";
  char dest2[10] = "";
  const char *src = "test";

  strncat(dest1, src, 4);
  s21_strncat(dest2, src, 4);

  ck_assert_str_eq(dest1, dest2);
}
END_TEST

START_TEST(s21_strncat_empty_src) {
  char dest1[10] = "abc";
  char dest2[10] = "abc";
  const char *src = "";

  strncat(dest1, src, 5);
  s21_strncat(dest2, src, 5);

  ck_assert_str_eq(dest1, dest2);
}
END_TEST

START_TEST(s21_strncat_long) {
  char dest1[50] = "Start-";
  char dest2[50] = "Start-";
  const char *src = "abcdefghijklmnopqrstuvwxyz";

  strncat(dest1, src, 26);
  s21_strncat(dest2, src, 26);

  ck_assert_str_eq(dest1, dest2);
}
END_TEST

Suite *s21_strncat_suite(void) {
  Suite *s = suite_create("s21_strncat");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, s21_strncat_basic);
  tcase_add_test(tc, s21_strncat_zero);
  tcase_add_test(tc, s21_strncat_partial);
  tcase_add_test(tc, s21_strncat_empty_dest);
  tcase_add_test(tc, s21_strncat_empty_src);
  tcase_add_test(tc, s21_strncat_long);

  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_strncat_suite)
