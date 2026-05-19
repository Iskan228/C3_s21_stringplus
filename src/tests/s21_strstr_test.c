#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

START_TEST(s21_strstr_middle) {
  const char *haystack = "hello world";
  const char *needle = "lo wo";

  ck_assert_ptr_eq(strstr(haystack, needle), s21_strstr(haystack, needle));
}
END_TEST

START_TEST(s21_strstr_begin) {
  const char *haystack = "hello";
  const char *needle = "he";

  ck_assert_ptr_eq(strstr(haystack, needle), s21_strstr(haystack, needle));
}
END_TEST

START_TEST(s21_strstr_end) {
  const char *haystack = "hello";
  const char *needle = "lo";

  ck_assert_ptr_eq(strstr(haystack, needle), s21_strstr(haystack, needle));
}
END_TEST

START_TEST(s21_strstr_not_found) {
  const char *haystack = "abcdef";
  const char *needle = "xyz";

  ck_assert_ptr_eq(strstr(haystack, needle), s21_strstr(haystack, needle));
}
END_TEST

START_TEST(s21_strstr_empty_needle) {
  const char *haystack = "abcdef";
  const char *needle = "";

  ck_assert_ptr_eq(strstr(haystack, needle), s21_strstr(haystack, needle));
}
END_TEST

START_TEST(s21_strstr_empty_haystack) {
  const char *haystack = "";
  const char *needle = "abc";

  ck_assert_ptr_eq(strstr(haystack, needle), s21_strstr(haystack, needle));
}
END_TEST

START_TEST(s21_strstr_both_empty) {
  const char *haystack = "";
  const char *needle = "";

  ck_assert_ptr_eq(strstr(haystack, needle), s21_strstr(haystack, needle));
}
END_TEST

START_TEST(s21_strstr_partial_match) {
  const char *haystack = "abcabcabc";
  const char *needle = "cab";

  ck_assert_ptr_eq(strstr(haystack, needle), s21_strstr(haystack, needle));
}
END_TEST

START_TEST(s21_strstr_negative_bytes) {
  unsigned char haystack[] = {1, 2, 255, 3, 0};
  unsigned char needle[] = {255, 3};

  ck_assert_ptr_eq(strstr((char *)haystack, (char *)needle),
                   s21_strstr((char *)haystack, (char *)needle));
}
END_TEST

Suite *s21_strstr_suite(void) {
  Suite *s = suite_create("s21_strstr");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, s21_strstr_middle);
  tcase_add_test(tc, s21_strstr_begin);
  tcase_add_test(tc, s21_strstr_end);
  tcase_add_test(tc, s21_strstr_not_found);
  tcase_add_test(tc, s21_strstr_empty_needle);
  tcase_add_test(tc, s21_strstr_empty_haystack);
  tcase_add_test(tc, s21_strstr_both_empty);
  tcase_add_test(tc, s21_strstr_partial_match);
  tcase_add_test(tc, s21_strstr_negative_bytes);

  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_strstr_suite)
