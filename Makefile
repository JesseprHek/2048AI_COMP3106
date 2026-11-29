all: game2048.o board.o
	g++ -o game2048 game2048.o board.o

game2048.o: game2048.cpp agents/agent.h agents/RandomAgent.h
	g++ -c game2048.cpp

board.o: game/board.cpp game/board.h
	g++ -c game/board.cpp

clean:
	-del /Q *.o game2048.exe