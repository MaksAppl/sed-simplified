CC = gcc
CFLAGS = -std=c11
TARGET = sed_simplified
SOURCES = main.c operations.c
OBJECTS = $(SOURCES:.c=.o)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.c operations.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

test: $(TARGET)
	@echo "--- Getting tested file ready ---"
	@printf "hello word\nsecond line\ntext to delete\nlast line\n" > test1.txt
	@cat test1.txt
	@echo "--- Test -r ---"
	./$(TARGET) test1.txt -r "word" "drow"
	@cat test1.txt
	@echo "--- Test -p ---"
	./$(TARGET) test1.txt -p ">> "
	@cat test1.txt
	@echo "--- Test -s ---"
	./$(TARGET) test1.txt -s " <<"
	@cat test1.txt
	@echo "--- Test -d ---"
	./$(TARGET) test1.txt -d "delete"
	@cat test1.txt
	@rm -f test1.txt
