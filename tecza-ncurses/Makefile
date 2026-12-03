CC = g++

# Flagi kompilacji (ostrzeżenia, standard języka)
CFLAGS = -Wall -Wextra -std=c11

# Zmień na -lncursesw jeśli używasz polskich znaków UTF-8
LDFLAGS = -lncurses

TARGET = tecza

# Automatyczne wykrywanie wszystkich plików .c w bieżącym katalogu
SRCS = $(wildcard *.C)
OBJS = $(SRCS:.C=.o)

# Domyślna reguła uruchamiana po wpisaniu "make"
all: $(TARGET)

# Linkowanie plików obiektowych w plik wykonywalny
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Kompilacja plików źródłowych do plików obiektowych
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Czyszczenie skompilowanych plików
clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
