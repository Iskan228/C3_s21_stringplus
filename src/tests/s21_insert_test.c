#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

#define M(bfr, ins, idx, aft)                                \
  do {                                                       \
    t = (bfr);                                               \
    s = s21_insert(t, (ins), (idx));                         \
    ck_assert(s != NULL && s != t && strcmp(s, (aft)) == 0); \
    free(s);                                                 \
  } while (0)

#define N(bfr, ins, idx) ck_assert(s21_insert((bfr), (ins), (idx)) == NULL)

START_TEST(s21_insert_test) {
  const char *t;
  char *s;
  M("abcghi", "def", 3, "abcdefghi");
  M("abcghi", "", 3, "abcghi");
  N("", "", 6);
}
END_TEST

Suite *s21_insert_suite(void) {
  Suite *s = suite_create("s21_insert");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, s21_insert_test);
  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_insert_suite)