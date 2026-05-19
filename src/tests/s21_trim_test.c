#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

#define M(bfr, trs, aft)                                     \
  do {                                                       \
    t = (bfr);                                               \
    s = s21_trim(t, (trs));                                  \
    ck_assert(s != NULL && s != t && strcmp(s, (aft)) == 0); \
    free(s);                                                 \
  } while (0)

START_TEST(s21_trim_test) {
  const char *t;
  char *s;
  M("Hello", " ", "Hello");
  M("1Hell", "1", "Hell");
  M("1hello ", " 1", "hello");
  M("123h123e321", "231", "h123e");
  M("", "abcdef", "");
}
END_TEST

Suite *s21_trim_suite(void) {
  Suite *s = suite_create("s21_trim");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, s21_trim_test);
  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_trim_suite)
