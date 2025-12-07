CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11 -I ./brick_game/tetris -I ./gui/cli -Wpedantic -I .
POSIX = -D_POSIX_C_SOURCE=200809L

TEST_DIR = ./tests
TEST_SRC = $(TEST_DIR)/test.c
TEST_TARGET = test_game
TEST_FLAGS = -lcheck -lm -lpthread -lsubunit

TARGET = game
INSTALL_DIR = ./bin
VERSION = 1.0
DIST_DIR = $(TARGET)-$(VERSION)

SRC_MAIN = game.c
SRC_TETRIS = ./brick_game/tetris/code.c
SRC_CLI = ./gui/cli/interface.c
OBJS = $(SRC_MAIN:.c=.o) $(SRC_TETRIS:.c=.o) $(SRC_CLI:.c=.o)

DIST_SOURCES = ./Makefile ./src ./brick_game ./gui ./gameInfo.h

all: clean $(TARGET)
	@echo "Запуск программы:"
	./$(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(POSIX) $^ -o $@ -lncurses

%.o: %.c
	$(CC) $(CFLAGS) $(POSIX) -c $< -o $@

install: clean $(TARGET)
	mkdir -p $(INSTALL_DIR)
	cp $(TARGET) $(INSTALL_DIR)
	@echo "Установлено в $(INSTALL_DIR)"

uninstall:
	rm -rf $(INSTALL_DIR)
	@echo "Удалено: $(INSTALL_DIR)"

dist: clean
	mkdir -p $(DIST_DIR)
	cp -r $(DIST_SOURCES) $(DIST_DIR)
	tar -czf $(DIST_DIR).tar.gz $(DIST_DIR)
	rm -rf $(DIST_DIR)
	@echo "Архив создан: $(DIST_DIR).tar.gz"

clean:
	rm -rf *.o $(TARGET) $(TEST_TARGET) *.a *.gcno *.gcda *.gcov *.txt report.html report doc $(DIST_DIR) $(DIST_DIR).tar.gz $(INSTALL_DIR)
	@echo "Очистка завершена."

rebuild: clean all

format:
	clang-format -n ./brick_game/tetris/*.c ./brick_game/tetris/*.h \
	./gui/cli/*.c ./gui/cli/*.h *.c *.h

formati:
	clang-format -i ./brick_game/tetris/*.c ./brick_game/tetris/*.h \
 	./gui/cli/*.c ./gui/cli/*.h *.c *.h

cppcheck:
	cppcheck --enable=all --suppress=missingIncludeSystem --std=c11 \
	./brick_game/tetris/*.c ./brick_game/tetris/*.h \
	./gui/cli/*.c ./gui/cli/*.h *.c *.h

test: clean
	$(CC) $(CFLAGS) $(POSIX) --coverage $(SRC_TETRIS) $(TEST_SRC) -o $(TEST_TARGET) $(TEST_FLAGS)
	./$(TEST_TARGET)

gcov_report: clean test
	lcov -t "$(TEST_TARGET)" -o $(TEST_TARGET).info -c -d .
	genhtml -o report $(TEST_TARGET).info
	@echo "Отчет о покрытии сгенерирован в папке report/"
	@echo "Откройте report/index.html в браузере"

dvi:
	@echo "Создание документации..."
	@mkdir -p doc
	@echo "BrickGame v1.0 Documentation" > doc/documentation.txt
	@echo "=============================" >> doc/documentation.txt
	@echo "" >> doc/documentation.txt
	@echo "Диаграмма конечного автомата:" >> doc/documentation.txt
	@echo "[Initial] --(Start)--> [Spawn]" >> doc/documentation.txt
	@echo "[Spawn] --(создание фигуры)--> [Moving]" >> doc/documentation.txt
	@echo "[Moving] --(таймер)--> [Shifting]" >> doc/documentation.txt
	@echo "[Moving] --(Down)--> [Attaching]" >> doc/documentation.txt
	@echo "[Shifting] --(не прикреплен)--> [Moving]" >> doc/documentation.txt
	@echo "[Shifting] --(прикреплен)--> [Attaching]" >> doc/documentation.txt
	@echo "[Attaching] --(игра продолжается)--> [Spawn]" >> doc/documentation.txt
	@echo "[Attaching] --(game over)--> [GameOver]" >> doc/documentation.txt
	@echo "[GameOver] --(Restart)--> [Initial]" >> doc/documentation.txt
	@echo "" >> doc/documentation.txt
	@echo "Управление:" >> doc/documentation.txt
	@echo "s - начать игру" >> doc/documentation.txt
	@echo "p - пауза" >> doc/documentation.txt
	@echo "ESC - выход" >> doc/documentation.txt
	@echo "Стрелки - движение" >> doc/documentation.txt
	@echo "Пробел - вращение" >> doc/documentation.txt
	@echo "Документация создана в doc/documentation.txt"

.PHONY: all clean rebuild install uninstall dist format formati cppcheck test gcov_report dvi