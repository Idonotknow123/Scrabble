WFlags = -Wall -Wextra -pedantic

scrabble_test: scrabble_test.o scrabble.o
	g++ $(WFlags) -g scrabble_test.o scrabble.o -o scrabble_test

scrabble_test.o: scrabble_test.cpp scrabble.h
	g++ $(WFlags) -g -c scrabble_test.cpp -o scrabble_test.o

scrabble.o: scrabble.cpp scrabble.h
	g++ $(WFlags) -g -c scrabble.cpp -o scrabble.o

clean:
	rm scrabble_test *.o
