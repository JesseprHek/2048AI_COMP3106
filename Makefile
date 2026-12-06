all: game2048.o board.o expectimax.o heuristic.o
	g++ -o game2048 game2048.o board.o ExpectimaxAgent.o Heuristic.o

run: all
	./game2048

game2048.o: game2048.cpp agents/agent.h agents/RandomAgent.h agents/minimax/ExpectimaxAgent.h
	g++ -c game2048.cpp

board.o: game/board.cpp game/board.h
	g++ -c game/board.cpp

expectimax.o: agents/minimax/ExpectimaxAgent.cpp agents/minimax/ExpectimaxAgent.h agents/minimax/Heuristic.h
	g++ -c agents/minimax/ExpectimaxAgent.cpp -o ExpectimaxAgent.o

heuristic.o: agents/minimax/Heuristic.cpp agents/minimax/Heuristic.h
	g++ -c agents/minimax/Heuristic.cpp -o Heuristic.o

clean:
	-del /Q *.o game2048.exe
