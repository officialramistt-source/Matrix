CC = gcc
CFLAGS = -g -Wall -Werror -Wextra -std=c11 --coverage
LDFLAGS = -lcheck -lm -lpthread -lsubunit

# ==================== ИЗМЕНЕНИЯ ЗДЕСЬ ====================
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj

SRC = $(wildcard *.c)
OBJ = $(patsubst %.c,$(OBJ_DIR)/%.o,$(SRC))
# =======================================================

all: matrix.a test gcov_report


$(OBJ_DIR):
	mkdir -p $@

$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

matrix.a: $(OBJ)
	ar rcs $@ $^
	ranlib $@


test: matrix.a | $(OBJ_DIR)
	$(CC) $(CFLAGS) tests/test.c matrix.a -o test_runner $(LDFLAGS)
	./test_runner

gcov_report: test
	lcov -t "matrix_report" -o coverage.info -c -d . --ignore-errors unused
	lcov --remove coverage.info '/usr/*' '*/tests/*' -o coverage.info --ignore-errors unused
	genhtml -o report coverage.info --ignore-errors unused
	@echo "Отчет готов: report/index.html"


clean:
	rm -rf *.o *.a *.gcno *.gcda *.info report test_runner $(BUILD_DIR) tests/*.o

.PHONY: all test gcov_report clean