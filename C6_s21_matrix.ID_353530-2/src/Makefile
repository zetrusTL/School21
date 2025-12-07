
CC          = gcc
AR          = ar
ARFLAGS     = rcs

CFLAGS      = -std=c11 -Wall -Wextra -Werror -pedantic
GCOV_FLAGS  = -fprofile-arcs -ftest-coverage

SRC_DIR     = .
TEST_DIRS   = tests src/tests
TARGET      = s21_matrix.a
TEST_BIN    = run_tests

SRC         := $(SRC_DIR)/s21_matrix.c
TEST_SRC    := $(foreach d,$(TEST_DIRS),$(wildcard $(d)/*.c))

OBJ         := $(SRC:.c=.o)
TEST_OBJ    := $(TEST_SRC:.c=.o)

.DEFAULT_GOAL := all
.PHONY: all clean test gcov_report

all: $(TARGET)

$(TARGET): $(OBJ)
	$(AR) $(ARFLAGS) $@ $^

%.o: %.c s21_matrix.h
	$(CC) $(CFLAGS) -c $< -o $@

test: clean cov_build $(TEST_BIN)
	./$(TEST_BIN)

cov_build: CFLAGS += $(GCOV_FLAGS)

cov_build: $(OBJ) $(TEST_OBJ)

$(TEST_BIN): $(TEST_OBJ) $(TARGET)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $(TEST_OBJ) $(TARGET) -o $@ $(CHECK_LIBS)\
		$(shell pkg-config --libs check 2>/dev/null || echo "-lcheck -lm -lpthread -lrt -lsubunit")

tests/%.o: tests/%.c s21_matrix.h
	$(CC) $(CFLAGS) -I$(SRC_DIR) -c $< -o $@

src/tests/%.o: src/tests/%.c s21_matrix.h
	$(CC) $(CFLAGS) -I$(SRC_DIR) -c $< -o $@

gcov_report: clean cov_build $(TEST_BIN)
	./$(TEST_BIN) || true
	lcov --capture --directory . --output-file coverage.info --no-external
	genhtml coverage.info --output-directory coverage
	@echo "Report: coverage/index.html"

clean:
	rm -f $(OBJ) $(TEST_OBJ) $(TEST_BIN) $(TARGET) *.gcda *.gcno *.gcov coverage.info
	rm -f tests/test_s21_matrix.gcda 
	rm -f tests/test_s21_matrix.gcno 
	rm -f tests/test_s21_matrix.o
	rm -rf coverage

clang:
	clang-format -n *.c *.h
	clang-format -n tests/test_s21_matrix.c

clang_do:
	clang-format -i *.c *.h
	clang-format -i tests/test_s21_matrix.c
