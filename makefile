CC=g++
CFLAGS=-g -Wall -std=c++17
EXENAME=ChaosGame
LIBS=-lsfml-graphics -lsfml-window -lsfml-system

default:
	$(CC) $(CFLAGS) main.cpp -o $(EXENAME) $(LIBS)

clean:
	rm -f $(EXENAME)

run:
	./$(EXENAME)
