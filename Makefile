main: main.cpp Matrix.cpp Matrix.h
	g++ -std=c++11 main.cpp Matrix.cpp -o main

clean:
	rm -f main
	
