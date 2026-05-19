#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

#define LONG_SIZE 1000

START_TEST(s21_memset_basic) {
  char buf1[10];
  char buf2[10];
  memset(buf1, 'A', 10);
  s21_memset(buf2, 'A', 10);
  for (int i = 0; i < 10; i++) {
    ck_assert(buf1[i] == buf2[i]);
  }
}
END_TEST

START_TEST(s21_memset_zero) {
  char buf1[5] = {1, 2, 3, 4, 5};
  char buf2[5] = {1, 2, 3, 4, 5};
  memset(buf1, 0, 5);
  s21_memset(buf2, 0, 5);
  for (int i = 0; i < 5; i++) {
    ck_assert(buf1[i] == buf2[i]);
  }
}
END_TEST

START_TEST(s21_memset_negative) {
  char buf1[4];
  char buf2[4];
  memset(buf1, -1, 4);
  s21_memset(buf2, -1, 4);
  for (int i = 0; i < 4; i++) {
    ck_assert(buf1[i] == buf2[i]);
  }
}
END_TEST

START_TEST(s21_memset_zero_size) {
  char buf1[3] = {1, 2, 3};
  char buf2[3] = {1, 2, 3};
  size_t n = 0;
  memset(buf1, 'A', n);
  s21_memset(buf2, 'A', n);
  for (int i = 0; i < 3; i++) {
    ck_assert(buf1[i] == buf2[i]);
  }
}
END_TEST

START_TEST(s21_memset_long) {
  char buf1[LONG_SIZE];
  char buf2[LONG_SIZE];
  memset(buf1, 'A', LONG_SIZE);
  s21_memset(buf2, 'A', LONG_SIZE);
  for (int i = 0; i < LONG_SIZE; i++) {
    ck_assert(buf1[i] == buf2[i]);
  }
}
END_TEST

Suite *s21_memset_suite(void) {
  Suite *s = suite_create("s21_memset");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, s21_memset_basic);
  tcase_add_test(tc, s21_memset_zero);
  tcase_add_test(tc, s21_memset_negative);
  tcase_add_test(tc, s21_memset_zero_size);
  tcase_add_test(tc, s21_memset_long);

  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(memset_suit)
