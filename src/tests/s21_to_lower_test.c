#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

#define M(uc, lc)                                           \
  do {                                                      \
    t = (lc);                                               \
    s = s21_to_lower(t);                                    \
    ck_assert(s != NULL && s != t && strcmp(s, (lc)) == 0); \
    free(s);                                                \
  } while (0)

START_TEST(s21_to_lower_test) {
  const char *t;
  char *s;
  M("HELLO", "hello");
  M("HeLlO, hOw ArE yOu?!!!1!", "hello, how are you?!!!1!");
  M("", "");
  M("hello", "hello");
}
END_TEST

Suite *s21_to_lower_suite(void) {
  Suite *s = suite_create("s21_to_lower");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, s21_to_lower_test);
  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_to_lower_suite)
