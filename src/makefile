src_files := omega.cpp groups.cpp shadowGenerators.cpp omegaPoint.cpp
obj_files := omega.o   groups.o   shadowGenerators.o   omegaPoint.o

files := $(src_files)
objs := $(obj_files)

compiler := g++


all: bin build clean
test: bin tests clean
debug: bin debug clean

bin:
	mkdir -p ../bin
build:
	$(compiler) -Wall  -c $(files) main.cpp
	$(compiler) $(objs) main.o -o ../bin/main
debug:
	$(compiler) -Wall -g main.cpp -o main
tests:
	$(compiler) -Wall -c $(files) tests.cpp
	$(compiler) $(objs) tests.o -o ../bin/tests
clean:
	rm -f $(objs) main.o tests.o
