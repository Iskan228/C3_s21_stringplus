#include <check.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

START_TEST(s21_strerror_zero) {
  ck_assert_str_eq(strerror(0), s21_strerror(0));
}
END_TEST

START_TEST(s21_strerror_known) {
  int errors[] = {EINVAL, ENOENT, EACCES, EPERM};

  size_t count = sizeof(errors) / sizeof(errors[0]);

  for (size_t i = 0; i < count; i++) {
    ck_assert_str_eq(strerror(errors[i]), s21_strerror(errors[i]));
  }
}
END_TEST

START_TEST(s21_strerror_random_range) {
  for (int err = 1; err < 50; err++) {
    ck_assert_str_eq(strerror(err), s21_strerror(err));
  }
}
END_TEST

START_TEST(s21_strerror_negative) {
  ck_assert_str_eq(strerror(-1), s21_strerror(-1));
}
END_TEST

START_TEST(s21_strerror_large) {
  ck_assert_str_eq(strerror(999), s21_strerror(999));
}
END_TEST

START_TEST(s21_strerror_not_null) {
  char *msg = s21_strerror(EINVAL);
  ck_assert_ptr_nonnull(msg);
}
END_TEST

Suite *s21_strerror_suite(void) {
  Suite *s = suite_create("s21_strerror");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, s21_strerror_zero);
  tcase_add_test(tc, s21_strerror_known);
  tcase_add_test(tc, s21_strerror_random_range);
  tcase_add_test(tc, s21_strerror_negative);
  tcase_add_test(tc, s21_strerror_large);
  tcase_add_test(tc, s21_strerror_not_null);

  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_strerror_suite)
