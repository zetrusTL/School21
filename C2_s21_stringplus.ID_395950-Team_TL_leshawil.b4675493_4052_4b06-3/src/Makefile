CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
TESTFLAGS = -lcheck -lm
GCOVFLAGS = -fprofile-arcs -ftest-coverage

SOURCES = s21_strerror.c searchfuncs.c s21_strcspn.c s21_strtok.c stringfunc.c s21_string.c s21_sprintf.c
OBJECTS = $(SOURCES:.c=.o)
GCOV_OBJECTS = $(SOURCES:.c=_gcov.o)

TEST_SOURCES = tests/test_s21_string.c
TEST_OBJECTS = $(TEST_SOURCES:.c=.o)
TEST_EXEC = test_s21_string

all: s21_string.a

s21_string.a: $(OBJECTS)
	ar rcs s21_string.a $(OBJECTS)
	ranlib s21_string.a

%.o: %.c s21_string.h
	$(CC) $(CFLAGS) -c $< -o $@

%_gcov.o: %.c s21_string.h
	$(CC) $(CFLAGS) $(GCOVFLAGS) -c $< -o $@

test: s21_string.a $(TEST_OBJECTS)
	$(CC) $(CFLAGS) $(TEST_OBJECTS) s21_string.a -L/opt/homebrew/lib -lcheck -o $(TEST_EXEC) -lm
	./$(TEST_EXEC)

test_with_check: s21_string.a
	$(CC) $(CFLAGS) tests/test_*.c s21_string.a $(TESTFLAGS) -o $(TEST_EXEC)_check
	./$(TEST_EXEC)_check

gcov_report: clean_gcov
	$(CC) $(CFLAGS) $(GCOVFLAGS) $(SOURCES) $(TEST_SOURCES) -o $(TEST_EXEC)_gcov -L/opt/homebrew/lib -lm -lcheck
	-./$(TEST_EXEC)_gcov
	lcov -t "s21_string" -o s21_string.info -c -d .
	genhtml -o report s21_string.info
	@echo "Отчет gcov создан в папке report/"
	@echo "Откройте report/index.html в браузере"

clean:
	rm -f *.o *.a $(TEST_EXEC) $(TEST_EXEC)_gcov $(TEST_EXEC)_check
	rm -f *.gcno *.gcda *.info
	rm -f tests/*.o
	rm -rf report

clean_gcov:
	rm -f *.gcno *.gcda *.info *_gcov.o
	rm -rf report

format:
	@if command -v clang-format >/dev/null 2>&1; then \
		clang-format -i *.c *.h tests/*.c; \
		echo "Код отформатирован"; \
	else \
		echo "clang-format не установлен"; \
	fi

check:
	@if command -v cppcheck >/dev/null 2>&1; then \
		cppcheck --enable=all --suppress=missingIncludeSystem *.c; \
	else \
		echo "cppcheck не установлен"; \
	fi

valgrind: test
	@if command -v valgrind >/dev/null 2>&1; then \
		valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TEST_EXEC); \
	else \
		echo "valgrind не установлен"; \
	fi

install_deps:
	@echo "Установка зависимостей для Ubuntu/Debian..."
	sudo apt-get update
	sudo apt-get install -y build-essential check libcheck-dev lcov

install_deps_mac:
	@echo "Установка зависимостей для macOS..."
	@if command -v brew >/dev/null 2>&1; then \
		brew install check lcov; \
	else \
		echo "Homebrew не установлен. Установите его с https://brew.sh/"; \
	fi

rebuild: clean all

help:
	@echo "Доступные цели:"
	@echo "  all           - Собрать библиотеку s21_string.a и запустить тесты"
	@echo "  test          - Запустить тесты без check"
	@echo "  gcov_report   - Создать отчет покрытия кода в HTML"
	@echo "  clean         - Удалить все сгенерированные файлы"
	@echo "  clean_gcov    - Удалить только gcov файлы"
	@echo "  format        - Форматировать код (требует clang-format)"
	@echo "  check         - Статический анализ кода (требует cppcheck)"
	@echo "  valgrind      - Проверка утечек памяти (требует valgrind)"
	@echo "  rebuild       - Пересобрать весь проект"
	@echo "  install_deps  - Установить зависимости (Ubuntu/Debian)"
	@echo "  install_deps_mac - Установить зависимости (macOS)"
	@echo "  help          - Показать эту справку"

.PHONY: all test test_with_check gcov_report clean clean_gcov format check valgrind install_deps install_deps_mac rebuild help
