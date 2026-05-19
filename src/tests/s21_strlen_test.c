#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

#define ARR_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

START_TEST(s21_strlen_empty_string) {
  const char *test_string = "";
  ck_assert(strlen(test_string) == s21_strlen(test_string));
}
END_TEST

START_TEST(s21_strlen_simple_string) {
  const char *test_string = "Hello!";
  ck_assert(strlen(test_string) == s21_strlen(test_string));
}
END_TEST

START_TEST(s21_strlen_difficult_string) {
  const char *test_string = "Hello, world!";
  ck_assert(strlen(test_string) == s21_strlen(test_string));
}
END_TEST

START_TEST(s21_strlen_truncated_string) {
  const char *test_string = "Hi!\0this should be ignored";
  ck_assert(strlen(test_string) == s21_strlen(test_string));
}
END_TEST

START_TEST(s21_strlen_end_string) {
  const char *test_string = "\0";
  ck_assert(strlen(test_string) == s21_strlen(test_string));
}
END_TEST

Suite *s21_strlen_suite(void) {
  Suite *s = suite_create("s21_strlen");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, s21_strlen_empty_string);
  tcase_add_test(tc, s21_strlen_simple_string);
  tcase_add_test(tc, s21_strlen_difficult_string);
  tcase_add_test(tc, s21_strlen_truncated_string);
  tcase_add_test(tc, s21_strlen_end_string);

  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(strlen_suit)
