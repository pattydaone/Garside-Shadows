src_files := omega.cpp groups.cpp shadowGenerators.cpp omegaPoint.cpp
obj_files := omega.o   groups.o   shadowGenerators.o   omegaPoint.o

files := $(src_files)
objs := $(obj_files)


all: bin build clean
test: bin tests clean
debug: bin debug clean

bin:
	mkdir -p ../bin
build:
	clang++ -Wall  -c $(files) main.cpp
	clang++ $(objs) main.o -o ../bin/main
debug:
	clang++ -Wall -g main.cpp -o main
tests:
	clang++ -Wall -c $(files) tests.cpp
	clang++ $(objs) tests.o -o ../bin/main
clean:
	rm -f $(objs) main.o tests.o
