

all: bin build clean
debug: bin debug clean

bin:
	mkdir -p ../bin
build:
	clang++ -Wall main.cpp -o main
debug:
	clang++ -Wall -g main.cpp -o main
test:
	clang++ -Wall tests.cpp -o ../bin/main
clean:
