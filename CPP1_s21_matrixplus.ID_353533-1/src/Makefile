CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -Werror -I.
TEST_FLAGS = -lgtest -lgtest_main -lpthread
GCOV_FLAGS = -fprofile-arcs -ftest-coverage

SRC_DIR = .
TEST_DIR = test
BUILD_DIR = build

SRC = s21_matrix_oop.cpp
OBJ = $(SRC:%.cpp=$(BUILD_DIR)/%.o)
TEST_SRC = $(TEST_DIR)/test_s21_matrix_oop.cpp

TARGET = s21_matrix_oop.a
TEST_TARGET = test_matrix

all: $(TARGET)

$(TARGET): $(OBJ)
	ar rcs $@ $^

$(BUILD_DIR)/%.o: %.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

test: $(TARGET)
	$(CXX) $(CXXFLAGS) $(TEST_SRC) $(TARGET) $(TEST_FLAGS) -o $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET) $(TEST_TARGET) *.gcda *.gcno *.gcov report

style:
	clang-format -n --style=Google $(SRC) s21_matrix_oop.h $(TEST_SRC)

.PHONY: all test clean style