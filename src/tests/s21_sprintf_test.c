#include <check.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "../s21_string.h"
// #include "test_macros.h"

char s1[200], s2[200];

#define TEST_SPRTF0(fmt)                                     \
  {                                                          \
    ck_assert(sprintf(s1, (fmt)) == s21_sprintf(s2, (fmt))); \
    ck_assert(strcmp(s1, s2) == 0);                          \
  }

#define TEST_SPRTF1(fmt, arg)                                              \
  {                                                                        \
    ck_assert(sprintf(s1, (fmt), (arg)) == s21_sprintf(s2, (fmt), (arg))); \
    ck_assert(strcmp(s1, s2) == 0);                                        \
  }

#define TEST_SPRTF2(fmt, arg1, arg2)                   \
  {                                                    \
    ck_assert(sprintf(s1, (fmt), (arg1), (arg2)) ==    \
              s21_sprintf(s2, (fmt), (arg1), (arg2))); \
    ck_assert(strcmp(s1, s2) == 0);                    \
  }

#define TEST_SPRTF3(fmt, arg1, arg2, arg3)                     \
  {                                                            \
    ck_assert(sprintf(s1, (fmt), (arg1), (arg2), (arg3)) ==    \
              s21_sprintf(s2, (fmt), (arg1), (arg2), (arg3))); \
    ck_assert(strcmp(s1, s2) == 0);                            \
  }

START_TEST(s21_sprintf_percent) {
  TEST_SPRTF0("Hello, world!");
  TEST_SPRTF0("%%");
  TEST_SPRTF0("%%d");
}
END_TEST

START_TEST(s21_sprintf_char) {
  TEST_SPRTF1("%c", 'h');
  TEST_SPRTF1("This is the end: %cOr no?", '\0');
  TEST_SPRTF1("%5c", 'e');
  TEST_SPRTF1(", %corld!\n", 'w');
}
END_TEST

START_TEST(s21_sprintf_decimal) {
  TEST_SPRTF3("%d + %d = %d\n", 1, 2, 3);
  TEST_SPRTF1("%d", 12);
  TEST_SPRTF1("|%10d|\n", 12);
  TEST_SPRTF1("|%10.4d|\n", 12);
  TEST_SPRTF1("|%.0d|", 0);
  TEST_SPRTF1("%d", 0);
  TEST_SPRTF1("%d", -12);
  TEST_SPRTF1("%.5d", -12);
  TEST_SPRTF1("%+.5d", -12);
  /* should add "%i" instead of only "%d", but my code doesn't distinguish them
   * */
}
END_TEST

START_TEST(s21_sprintf_unsigned) {
  TEST_SPRTF3("%u + %u = %u", 1, 1, 2);
  TEST_SPRTF3("%*.*u", 10, 5, 13);
  TEST_SPRTF3("%-*.*u", 10, 5, 13);
  TEST_SPRTF1("%10.0u", 3);
  TEST_SPRTF1("%10.0u", 0);
}
END_TEST

START_TEST(s21_sprintf_octal) {
  TEST_SPRTF1("%o", 100);
  TEST_SPRTF1("%#o", 100);
  TEST_SPRTF1("%-10o", 100);
  TEST_SPRTF1("%#-10o", 100);
  TEST_SPRTF1("%-10.5o", 100);
  TEST_SPRTF1("%10.5o", 100);
  TEST_SPRTF1("%.0o", 0);
  TEST_SPRTF1("%#.0o", 0);
  TEST_SPRTF1("%#10.0o", 0);
}
END_TEST

START_TEST(s21_sprintf_hexadecimal) {
  TEST_SPRTF1("%x", 100);
  TEST_SPRTF1("%#x", 100);
  TEST_SPRTF1("%-10x", 100);
  TEST_SPRTF1("%#-10x", 100);
  TEST_SPRTF1("%-10.5x", 100);
  TEST_SPRTF1("%10.5x", 100);
  TEST_SPRTF1("%.0x", 0);
  TEST_SPRTF1("%#.0x", 0);
  TEST_SPRTF1("%#10.0x", 0);
}
END_TEST

START_TEST(s21_sprintf_pointer) {
  int a;
  TEST_SPRTF1("%p", NULL);
  TEST_SPRTF1("%p", (void *)&a);
  /* "%p" is implementation-dependent and I'm too lazy to test more */
}
END_TEST

START_TEST(s21_sprintf_string) {
  TEST_SPRTF1("%s", "Hello, world!");
  TEST_SPRTF1("%10s", "HEllo");
  TEST_SPRTF1("%10.5s", "");
  TEST_SPRTF2("%s, %s!", "Hello", "world");
  TEST_SPRTF3("%s, %s%c", "Hello", "world", '!');
}
END_TEST

START_TEST(s21_sprintf_float) {
  TEST_SPRTF1("%f", sqrt(2));
  TEST_SPRTF1("%.10f", sqrt(5));
  TEST_SPRTF1("%-10.5f", 4.0);
}

Suite *s21_sprintf_suite(void) {
  Suite *s = suite_create("s21_sprintf");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, s21_sprintf_percent);
  tcase_add_test(tc, s21_sprintf_char);
  tcase_add_test(tc, s21_sprintf_decimal);
  tcase_add_test(tc, s21_sprintf_unsigned);
  tcase_add_test(tc, s21_sprintf_octal);
  tcase_add_test(tc, s21_sprintf_hexadecimal);
  tcase_add_test(tc, s21_sprintf_pointer);
  tcase_add_test(tc, s21_sprintf_string);
  tcase_add_test(tc, s21_sprintf_float);
  suite_add_tcase(s, tc);
  return s;
}

// make_suite_and_main(s21_sprintf_suite)
