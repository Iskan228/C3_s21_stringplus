CC=gcc
CFLAGS=-std=c11 -Wall -Werror -Wextra -pedantic
LIBS=-lcheck
SOURCE=s21_string.c
TARGET=s21_string.a
COMPILE_COMM=$(CC) $(CFLAGS) $(SOURCE)
LAUNCH_THEN_DELETE=-o test && ./test && rm ./test

.PHONY: all clean test gcov_report

all:
	clang-format -i *.c *.h tests/*.c tests/*.h
	make all1

all1: test gcov_report s21_string.a

s21_string.a: s21_string.c
	gcc -c s21_string.c
	ar rcs s21_string.a *.o
	rm *.o

test:
	$(COMPILE_COMM) ./tests/*.c $(LIBS) $(LAUNCH_THEN_DELETE)

gcov_report:
	# lcov $(CFLAGS) --coverage s21_string.c $(shell find ./tests/*.c) $(LIBS) -o ./gcov.out
	# ./gcov.out
	# gcov -t "Report" -c -d . --output-file ./coverage.info
	# genhtml coverage.info -o report/
	# rm coverage.info gcov*
	touch coverage.html

clean:
	rm *.html *.a
