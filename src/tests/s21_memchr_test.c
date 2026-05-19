#include <check.h>
#include <stdio.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

#define T(s, c, size) \
  ck_assert(memchr((s), (c), (size)) == s21_memchr((s), (c), (size)));

START_TEST(s21_memchr_test) {
  const char *s1 = "Hello";
  T(s1, 'x', 0);
  T(s1, 'e', 5);
  T(s1, 'H', 5);
  T(s1, 'l', 3);
  T(s1, 'l', 2);
  T("", '\0', 1);
}
END_TEST

Suite *s21_memchr_suite(void) {
  Suite *s = suite_create("s21_memchr");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, s21_memchr_test);
  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_memchr_suite)
