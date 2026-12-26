# Настройки компилятора
CC = gcc
CFLAGS = -O2 -Wall -Wextra # Оптимизация и строгие предупреждения

# Основные модули (логика)
LIB_SRCS = core.c branch.c memory.c sha1.c
LIB_OBJS = $(LIB_SRCS:.c=.o)

# Исполняемый файл программы
TARGET = minigit
MAIN_SRC = main.c

# Тестовые файлы
TEST_SRCS = tests.c test_branch.c test_memory.c
TEST_BINS = $(TEST_SRCS:.c=.test)

.PHONY: all test clean

# Правило по умолчанию
all: $(TARGET)

# Сборка основной программы (УБРАЛИ LDFLAGS)
$(TARGET): $(MAIN_SRC) $(LIB_OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(MAIN_SRC) $(LIB_OBJS)

# Универсальное правило для объектных файлов
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Сборка и ЗАПУСК всех тестов одной командой 'make test'
test: $(LIB_OBJS) $(TEST_BINS)
	@echo "\n--- ЗАПУСК ВСЕХ ТЕСТОВ ---"
	@set -e; for test_bin in $(TEST_BINS); do \
		echo "\nЗапуск $$test_bin:"; \
		./$$test_bin; \
	done

# Как собирать каждый .test файл (УБРАЛИ LDFLAGS)
%.test: %.c $(LIB_OBJS)
	$(CC) $(CFLAGS) -o $@ $< $(LIB_OBJS)

# Очистка проекта
clean:
	rm -f $(TARGET) $(LIB_OBJS) *.test
	@echo "Проект очищен."