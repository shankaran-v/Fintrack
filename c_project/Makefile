CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -Iinclude
TARGET  = finance_tracker
SRC     = src/main.c src/ui.c src/auth.c src/file_io.c \
          src/transaction.c src/budget.c src/report.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)
	@echo ""
	@echo "  ✔  Build successful! Run with: ./$(TARGET)"
	@echo ""

clean:
	rm -f $(TARGET)
	rm -rf data/

run: all
	./$(TARGET)

.PHONY: all clean run
