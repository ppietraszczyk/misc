CXX = gcc

CXXFLAGS = -Wall -Wextra
LDFLAGS = -lncurses -lm

TARGET1 = tecza-sqrt
TARGET2 = tecza-sin

SRCS1 = tecza-sqrt.c
OBJS1 = $(SRCS1:.c=.o)

SRCS2 = tecza-sin.c
OBJS2 = $(SRCS2:.c=.o)

all: $(TARGET1) $(TARGET2)

$(TARGET1): $(OBJS1)
	$(CXX) $(OBJS1) -o $(TARGET1) $(LDFLAGS)

$(TARGET2): $(OBJS2)
	$(CXX) $(OBJS2) -o $(TARGET2) $(LDFLAGS)

%.o: %.C
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS1) $(OBJS2) $(TARGET1) $(TARGET2)

.PHONY: all clean
