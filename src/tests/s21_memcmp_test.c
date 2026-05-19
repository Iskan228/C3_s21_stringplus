#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

static int sgn(int x) {
  if (x < 0) {
    return -1;
  } else if (x > 0) {
    return 1;
  } else {
    return 0;
  }
}

static int sgn_eq(int a, int b) { return sgn(a) == sgn(b); }

START_TEST(s21_memcmp_equal) {
  const char *a = "hello";
  const char *b = "hello";

  ck_assert(sgn_eq(s21_memcmp(a, b, 5), memcmp(a, b, 5)));
}
END_TEST

START_TEST(s21_memcmp_diff_middle) {
  const char *a = "hello";
  const char *b = "hezlo";

  ck_assert(sgn_eq(s21_memcmp(a, b, 5), memcmp(a, b, 5)));
}
END_TEST

START_TEST(s21_memcmp_less) {
  const unsigned char a[] = {1, 2, 3};
  const unsigned char b[] = {1, 2, 4};

  ck_assert(sgn_eq(s21_memcmp(a, b, 3), memcmp(a, b, 3)));
}
END_TEST

START_TEST(s21_memcmp_greater) {
  const unsigned char a[] = {1, 5, 3};
  const unsigned char b[] = {1, 2, 3};

  ck_assert(sgn_eq(s21_memcmp(a, b, 3), memcmp(a, b, 3)));
}
END_TEST

START_TEST(s21_memcmp_zero_size) {
  const char a[] = "abc";
  const char b[] = "xyz";

  ck_assert(sgn_eq(s21_memcmp(a, b, 3), memcmp(a, b, 3)));
}
END_TEST

START_TEST(s21_memcmp_negative_bytes) {
  const signed char a[] = {1, 2, 3, 4, 5};
  const signed char b[] = {1, 2, 3, -4, 5};
  ck_assert(sgn_eq(s21_memcmp(a, b, sizeof(a)), memcmp(a, b, sizeof(a))));
  ck_assert(sgn_eq(s21_memcmp(a, b, 0), memcmp(a, b, 0)));
  ck_assert(sgn_eq(s21_memcmp(a, b, 3), memcmp(a, b, 3)));
}
END_TEST

Suite *s21_memcmp_suite(void) {
  Suite *s = suite_create("s21_memcmp");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, s21_memcmp_equal);
  tcase_add_test(tc, s21_memcmp_diff_middle);
  tcase_add_test(tc, s21_memcmp_less);
  tcase_add_test(tc, s21_memcmp_greater);
  tcase_add_test(tc, s21_memcmp_zero_size);
  tcase_add_test(tc, s21_memcmp_negative_bytes);

  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_memcmp_suite)
