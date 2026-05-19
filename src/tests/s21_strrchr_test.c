#include <check.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

#define T(s, c) ck_assert(strrchr((s), (c)) == s21_strrchr((s), (c)));

START_TEST(s21_strrchr_test) {
  const char *s1 = "Hello";
  T(s1, 'H');
  T("", 'H');
  T(s1, 'l');
  T(s1, '\0');
}
END_TEST

Suite *s21_strrchr_suite(void) {
  Suite *s = suite_create("s21_strrchr");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, s21_strrchr_test);
  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_strrchr_suite)
