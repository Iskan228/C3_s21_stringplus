#ifndef TEST_MACROS_H_
#define TEST_MACROS_H_

#include <check.h>
#include <stdlib.h>

#define make_suite_and_main(suite_func)                        \
  Suite *suite_func(void);                                     \
  int main(void) {                                             \
    int number_failed;                                         \
    Suite *s;                                                  \
    SRunner *sr;                                               \
    s = suite_func();                                          \
    sr = srunner_create(s);                                    \
    srunner_run_all(sr, CK_NORMAL);                            \
    number_failed = srunner_ntests_failed(sr);                 \
    srunner_free(sr);                                          \
    return (number_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE); \
  }

#endif /* TEST_MACROS_H_ */
