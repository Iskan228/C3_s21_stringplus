#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

#define M(lc, uc)                                           \
  do {                                                      \
    t = (lc);                                               \
    s = s21_to_upper(t);                                    \
    ck_assert(s != NULL && s != t && strcmp(s, (uc)) == 0); \
    free(s);                                                \
  } while (0)

START_TEST(s21_to_upper_test) {
  const char *t;
  char *s;
  M("hello", "HELLO");
  M("HeLlO, hOw ArE yOu?!!!1!", "HELLO, HOW ARE YOU?!!!1!");
  M("", "");
  M("HELLO", "HELLO");
}
END_TEST

Suite *s21_to_upper_suite(void) {
  Suite *s = suite_create("s21_to_upper");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, s21_to_upper_test);
  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_to_upper_suite)
