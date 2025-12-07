SHELL:=/bin/bash
CC=gcc
CFLAGS=-Wall -Wextra -Werror -std=c11
LIBS=-lcheck
LINUX=-lsubunit -lrt -lpthread -lm
OS:=$(shell uname -s)
LFLAGS=-fprofile-arcs -ftest-coverage
all: s21_decimal.a test gcov_report

s21_decimal.a: s21_decimal_compare.o s21_decimal_convert.o s21_decimal_math.o s21_decimal_round.o s21_decimal_helpers.o
	ar rcs s21_decimal.a s21_decimal_compare.o s21_decimal_convert.o s21_decimal_math.o s21_decimal_round.o s21_decimal_helpers.o
	cp s21_decimal.a libs21_decimal.a
	cp s21_decimal.a ls21_decimal.a
	ranlib libs21_decimal.a
	ranlib ls21_decimal.a

s21_decimal_compare.o: 
	$(CC) $(CFLAGS) -c c_files/s21_decimal_compare.c -o s21_decimal_compare.o

s21_decimal_convert.o:
	$(CC) $(CFLAGS) -c c_files/s21_decimal_convert.c -o s21_decimal_convert.o

s21_decimal_math.o:
	$(CC) $(CFLAGS) -c c_files/s21_decimal_math.c -o s21_decimal_math.o

s21_decimal_round.o:
	$(CC) $(CFLAGS) -c c_files/s21_decimal_round.c -o s21_decimal_round.o

s21_decimal_helpers.o:
	$(CC) $(CFLAGS) -c c_files/s21_decimal_helpers.c -o s21_decimal_helpers.o

test: s21_decimal.a
ifeq ($(OS), Darwin)
	$(CC) $(CFLAGS) -I/opt/homebrew/include s21_decimal_tests.c c_files/*.c -o test.out -L/opt/homebrew/lib $(LIBS)
	./test.out
else
	$(CC) $(CFLAGS) s21_decimal_tests.c c_files/*.c -o test.out $(LIBS) $(LINUX)
	./test.out
endif

gcov_report: gcov_test.info test
	./test.out
	lcov -t "Tests coverage" -o test.info -c -d .
	genhtml -o report/ gcov_test.info
	open report/index.html 

gcov_test.info: gcov_test gcov_test.gcda
	lcov -t "Report" -o gcov_test.info --no-external -c -d .

gcov_test: s21_decimal.a

ifeq ($(OS), Darwin)
	$(CC) $(CFLAGS) $(LFLAGS) -I/opt/homebrew/include s21_decimal_tests.c c_files/*.c -o gcov_test -L/opt/homebrew/lib $(LIBS)
else
	$(CC) $(CFLAGS) $(LFLAGS) s21_decimal_tests.c c_files/*.c -o gcov_test $(LIBS) $(LINUX)
endif

gcov_test.gcda: gcov_test
	chmod +x *
	./gcov_test

open: gcov_report
	open report/index.html

rebuild: clean all

check:
	cppcheck *.c
	make test
ifeq ($(OS), Darwin)
	CK_FORK=no leaks --atExit -- ./test.out
else
	valgrind ./test.out --leak-check=full
endif
	make clean

clean:
	rm -rf *.o *.a *.info test.out gcov_test
	rm -rf report
	rm *.gcno
	rm *.gcda
	