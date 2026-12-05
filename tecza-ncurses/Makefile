CC = gcc

CFLAGS = -Wall -Wextra
LDFLAGS1 = -lncurses -lm
LDFLAGS2 = -lm

TARGET1 = tecza-sqrt
TARGET2 = tecza-sin
TARGET3 = tecza-sin-ppm
TARGET4 = tecza-sin-ppm-hue

SRCS1 = tecza-sqrt.c
OBJS1 = $(SRCS1:.c=.o)

SRCS2 = tecza-sin.c
OBJS2 = $(SRCS2:.c=.o)

SRCS3 = tecza-sin-ppm.c
OBJS3 = $(SRCS3:.c=.o)

SRCS4 = tecza-sin-ppm-hue.c
OBJS4 = $(SRCS4:.c=.o)

all: $(TARGET1) $(TARGET2) $(TARGET3) $(TARGET4)

$(TARGET1): $(OBJS1)
	$(CC) $(OBJS1) -o $(TARGET1) $(LDFLAGS1)

$(TARGET2): $(OBJS2)
	$(CC) $(OBJS2) -o $(TARGET2) $(LDFLAGS1)

$(TARGET3): $(OBJS3)
	$(CC) $(OBJS3) -o $(TARGET3) $(LDFLAGS2)

$(TARGET4): $(OBJS4)
	$(CC) $(OBJS4) -o $(TARGET4) $(LDFLAGS2)


%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS1) $(OBJS2) $(OBJS3) $(OBJS4) $(TARGET1) $(TARGET2) $(TARGET3) $(TARGET4)

.PHONY: all clean
