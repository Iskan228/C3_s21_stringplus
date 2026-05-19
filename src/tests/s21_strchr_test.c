#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

START_TEST(s21_strchr_middle) {
  const char *str = "Hello, world!";
  char c = 'w';

  ck_assert_ptr_eq(strchr(str, c), s21_strchr(str, c));
}
END_TEST

START_TEST(s21_strchr_begin) {
  const char *str = "abcde";
  char c = 'a';

  ck_assert_ptr_eq(strchr(str, c), s21_strchr(str, c));
}
END_TEST

START_TEST(s21_strchr_end) {
  const char *str = "abcde";
  char c = 'e';

  ck_assert_ptr_eq(strchr(str, c), s21_strchr(str, c));
}
END_TEST

START_TEST(s21_strchr_not_found) {
  const char *str = "abcdef";
  char c = 'x';

  ck_assert_ptr_eq(strchr(str, c), s21_strchr(str, c));
}
END_TEST

START_TEST(s21_strchr_null_char) {
  const char *str = "abc\0def";
  char c = '\0';

  ck_assert_ptr_eq(strchr(str, c), s21_strchr(str, c));
}
END_TEST

START_TEST(s21_strchr_empty) {
  const char *str = "";
  char c = 'a';

  ck_assert_ptr_eq(strchr(str, c), s21_strchr(str, c));
}
END_TEST

Suite *s21_strchr_suite(void) {
  Suite *s = suite_create("s21_strchr");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, s21_strchr_middle);
  tcase_add_test(tc, s21_strchr_begin);
  tcase_add_test(tc, s21_strchr_end);
  tcase_add_test(tc, s21_strchr_not_found);
  tcase_add_test(tc, s21_strchr_null_char);
  tcase_add_test(tc, s21_strchr_empty);

  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_strchr_suite)
