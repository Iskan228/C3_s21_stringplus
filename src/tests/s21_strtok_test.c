#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

START_TEST(s21_strtok_basic) {
  char str1[] = "hello,world,test";
  char str2[] = "hello,world,test";
  const char *delim = ",";

  char *tok1 = strtok(str1, delim);
  char *tok2 = s21_strtok(str2, delim);

  while (tok1 != NULL && tok2 != NULL) {
    ck_assert_str_eq(tok1, tok2);
    tok1 = strtok(NULL, delim);
    tok2 = s21_strtok(NULL, delim);
  }

  ck_assert_ptr_eq(tok1, tok2);
}
END_TEST

START_TEST(s21_strtok_multiple_delim) {
  char str1[] = "a,,b,,,c";
  char str2[] = "a,,b,,,c";
  const char *delim = ",";

  char *tok1 = strtok(str1, delim);
  char *tok2 = s21_strtok(str2, delim);

  while (tok1 != NULL && tok2 != NULL) {
    ck_assert_str_eq(tok1, tok2);
    tok1 = strtok(NULL, delim);
    tok2 = s21_strtok(NULL, delim);
  }

  ck_assert_ptr_eq(tok1, tok2);
}
END_TEST

START_TEST(s21_strtok_delim_at_edges) {
  char str1[] = ",start,end,";
  char str2[] = ",start,end,";
  const char *delim = ",";

  char *tok1 = strtok(str1, delim);
  char *tok2 = s21_strtok(str2, delim);

  while (tok1 != NULL && tok2 != NULL) {
    ck_assert_str_eq(tok1, tok2);
    tok1 = strtok(NULL, delim);
    tok2 = s21_strtok(NULL, delim);
  }

  ck_assert_ptr_eq(tok1, tok2);
}
END_TEST

START_TEST(s21_strtok_no_delim) {
  char str1[] = "nodelemiter";
  char str2[] = "nodelemiter";
  const char *delim = ",";

  char *tok1 = strtok(str1, delim);
  char *tok2 = s21_strtok(str2, delim);

  ck_assert_str_eq(tok1, tok2);
  ck_assert_ptr_eq(strtok(NULL, delim), s21_strtok(NULL, delim));
}
END_TEST

START_TEST(s21_strtok_empty_string) {
  char str1[] = "";
  char str2[] = "";
  const char *delim = ",";

  ck_assert_ptr_eq(strtok(str1, delim), s21_strtok(str2, delim));
}
END_TEST

START_TEST(s21_strtok_empty_delim) {
  char str1[] = "abc";
  char str2[] = "abc";
  const char *delim = "";

  char *tok1 = strtok(str1, delim);
  char *tok2 = s21_strtok(str2, delim);

  ck_assert_str_eq(tok1, tok2);
  ck_assert_ptr_eq(strtok(NULL, delim), s21_strtok(NULL, delim));
}
END_TEST

START_TEST(s21_strtok_space_delim) {
  char str1[] = "a b c d";
  char str2[] = "a b c d";
  const char *delim = " ";

  char *tok1 = strtok(str1, delim);
  char *tok2 = s21_strtok(str2, delim);

  while (tok1 != NULL && tok2 != NULL) {
    ck_assert_str_eq(tok1, tok2);
    tok1 = strtok(NULL, delim);
    tok2 = s21_strtok(NULL, delim);
  }

  ck_assert_ptr_eq(tok1, tok2);
}
END_TEST

Suite *s21_strtok_suite(void) {
  Suite *s = suite_create("s21_strtok");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, s21_strtok_basic);
  tcase_add_test(tc, s21_strtok_multiple_delim);
  tcase_add_test(tc, s21_strtok_delim_at_edges);
  tcase_add_test(tc, s21_strtok_no_delim);
  tcase_add_test(tc, s21_strtok_empty_string);
  tcase_add_test(tc, s21_strtok_empty_delim);
  tcase_add_test(tc, s21_strtok_space_delim);

  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_strtok_suite)
