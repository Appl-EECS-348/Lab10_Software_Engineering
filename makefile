CC = g++
CFLAGS = -Wall -g -std=c++11

NAME = DakotaAppl_Lab10

all: DakotaAppl_Lab10

DakotaAppl_Lab10: $(NAME).o
	@$(CC) $(CFLAGS) -o $(NAME) $(NAME).o

DakotaAppl_Lab10.o: $(NAME).cpp
	@$(CC) $(CFLAGS) -c $(NAME).cpp

clean:
	@rm -f *.o $(NAME)

run: clean all
	@./$(NAME)

.PHONY: all clean