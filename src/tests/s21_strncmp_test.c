#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

START_TEST(s21_strncmp_equal) {
  const char *s1 = "hello";
  const char *s2 = "hello";

  ck_assert_int_eq(strncmp(s1, s2, 5), s21_strncmp(s1, s2, 5));
}
END_TEST

START_TEST(s21_strncmp_diff_middle) {
  const char *s1 = "hello";
  const char *s2 = "hezlo";

  ck_assert_int_eq(strncmp(s1, s2, 5), s21_strncmp(s1, s2, 5));
}
END_TEST

START_TEST(s21_strncmp_diff_begin) {
  const char *s1 = "abcde";
  const char *s2 = "xbcde";

  ck_assert_int_eq(strncmp(s1, s2, 5), s21_strncmp(s1, s2, 5));
}
END_TEST

START_TEST(s21_strncmp_diff_end) {
  const char *s1 = "abcde";
  const char *s2 = "abcdx";

  ck_assert_int_eq(strncmp(s1, s2, 5), s21_strncmp(s1, s2, 5));
}
END_TEST

START_TEST(s21_strncmp_empty) {
  const char *s1 = "";
  const char *s2 = "abc";

  ck_assert_int_eq(strncmp(s1, s2, 3), s21_strncmp(s1, s2, 3));
}
END_TEST

START_TEST(s21_strncmp_zero_n) {
  const char *s1 = "abc";
  const char *s2 = "xyz";

  ck_assert_int_eq(strncmp(s1, s2, 0), s21_strncmp(s1, s2, 0));
}
END_TEST

START_TEST(s21_strncmp_partial) {
  const char *s1 = "abcdef";
  const char *s2 = "abcxyz";

  ck_assert_int_eq(strncmp(s1, s2, 3), s21_strncmp(s1, s2, 3));
}
END_TEST

Suite *s21_strncmp_suite(void) {
  Suite *s = suite_create("s21_strncmp");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, s21_strncmp_equal);
  tcase_add_test(tc, s21_strncmp_diff_middle);
  tcase_add_test(tc, s21_strncmp_diff_begin);
  tcase_add_test(tc, s21_strncmp_diff_end);
  tcase_add_test(tc, s21_strncmp_empty);
  tcase_add_test(tc, s21_strncmp_zero_n);
  tcase_add_test(tc, s21_strncmp_partial);

  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_strncmp_suite)
