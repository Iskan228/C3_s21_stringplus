#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

START_TEST(s21_strpbrk_middle) {
  const char *s = "hello world";
  const char *accept = "w";

  ck_assert_ptr_eq(strpbrk(s, accept), s21_strpbrk(s, accept));
}
END_TEST

START_TEST(s21_strpbrk_begin) {
  const char *s = "hello";
  const char *accept = "h";

  ck_assert_ptr_eq(strpbrk(s, accept), s21_strpbrk(s, accept));
}
END_TEST

START_TEST(s21_strpbrk_end) {
  const char *s = "hello!";
  const char *accept = "!";

  ck_assert_ptr_eq(strpbrk(s, accept), s21_strpbrk(s, accept));
}
END_TEST

START_TEST(s21_strpbrk_multiple_accept) {
  const char *s = "abcdef";
  const char *accept = "xzde";

  ck_assert_ptr_eq(strpbrk(s, accept), s21_strpbrk(s, accept));
}
END_TEST

START_TEST(s21_strpbrk_not_found) {
  const char *s = "abcdef";
  const char *accept = "xyz";

  ck_assert_ptr_eq(strpbrk(s, accept), s21_strpbrk(s, accept));
}
END_TEST

START_TEST(s21_strpbrk_empty_s) {
  const char *s = "";
  const char *accept = "abc";

  ck_assert_ptr_eq(strpbrk(s, accept), s21_strpbrk(s, accept));
}
END_TEST

START_TEST(s21_strpbrk_empty_accept) {
  const char *s = "abcdef";
  const char *accept = "";

  ck_assert_ptr_eq(strpbrk(s, accept), s21_strpbrk(s, accept));
}
END_TEST

START_TEST(s21_strpbrk_null_char_inside) {
  const char s[] = "abc\0def";
  const char accept[] = "d";

  ck_assert_ptr_eq(strpbrk(s, accept), s21_strpbrk(s, accept));
}
END_TEST

START_TEST(s21_strpbrk_negative_bytes) {
  unsigned char s[] = {1, 2, 255, 3, 0};
  unsigned char accept[] = {255, 0};

  ck_assert_ptr_eq(strpbrk((char *)s, (char *)accept),
                   s21_strpbrk((char *)s, (char *)accept));
}
END_TEST

Suite *s21_strpbrk_suite(void) {
  Suite *s = suite_create("s21_strpbrk");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, s21_strpbrk_middle);
  tcase_add_test(tc, s21_strpbrk_begin);
  tcase_add_test(tc, s21_strpbrk_end);
  tcase_add_test(tc, s21_strpbrk_multiple_accept);
  tcase_add_test(tc, s21_strpbrk_not_found);
  tcase_add_test(tc, s21_strpbrk_empty_s);
  tcase_add_test(tc, s21_strpbrk_empty_accept);
  tcase_add_test(tc, s21_strpbrk_null_char_inside);
  tcase_add_test(tc, s21_strpbrk_negative_bytes);

  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_strpbrk_suite)
