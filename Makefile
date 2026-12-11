CC = gcc
CFLAGS = -Wall -Wextra
TARGET = crashTech
SRCS = main.c Code/Biblio.c Code/year_data.c Code/age_data.c Code/crash_data.c 
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
