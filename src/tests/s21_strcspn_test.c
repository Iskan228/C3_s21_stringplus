#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

START_TEST(s21_strcspn_middle) {
  const char *s = "hello, world";
  const char *reject = ",";

  ck_assert_uint_eq(strcspn(s, reject), s21_strcspn(s, reject));
}
END_TEST

START_TEST(s21_strcspn_begin) {
  const char *s = "hello";
  const char *reject = "h";

  ck_assert_uint_eq(strcspn(s, reject), s21_strcspn(s, reject));
}
END_TEST

START_TEST(s21_strcspn_end) {
  const char *s = "hello!";
  const char *reject = "!";

  ck_assert_uint_eq(strcspn(s, reject), s21_strcspn(s, reject));
}
END_TEST

START_TEST(s21_strcspn_not_found) {
  const char *s = "abcdef";
  const char *reject = "xyz";

  ck_assert_uint_eq(strcspn(s, reject), s21_strcspn(s, reject));
}
END_TEST

START_TEST(s21_strcspn_empty_s) {
  const char *s = "";
  const char *reject = "abc";

  ck_assert_uint_eq(strcspn(s, reject), s21_strcspn(s, reject));
}
END_TEST

START_TEST(s21_strcspn_empty_reject) {
  const char *s = "abcdef";
  const char *reject = "";

  ck_assert_uint_eq(strcspn(s, reject), s21_strcspn(s, reject));
}
END_TEST

START_TEST(s21_strcspn_multiple_reject) {
  const char *s = "hello world";
  const char *reject = " od";

  ck_assert_uint_eq(strcspn(s, reject), s21_strcspn(s, reject));
}
END_TEST

START_TEST(s21_strcspn_negative_bytes) {
  unsigned char s[] = {1, 2, 255, 3, 0};
  unsigned char reject[] = {255, 0};

  ck_assert_uint_eq(strcspn((char *)s, (char *)reject),
                    s21_strcspn((char *)s, (char *)reject));
}
END_TEST

Suite *s21_strcspn_suite(void) {
  Suite *s = suite_create("s21_strcspn");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, s21_strcspn_middle);
  tcase_add_test(tc, s21_strcspn_begin);
  tcase_add_test(tc, s21_strcspn_end);
  tcase_add_test(tc, s21_strcspn_not_found);
  tcase_add_test(tc, s21_strcspn_empty_s);
  tcase_add_test(tc, s21_strcspn_empty_reject);
  tcase_add_test(tc, s21_strcspn_multiple_reject);
  tcase_add_test(tc, s21_strcspn_negative_bytes);

  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_strcspn_suite)
