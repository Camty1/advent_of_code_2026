FLAGS=-std=c++17 -Wall -Wextra -Werror
UTILS=-I../

PART ?= 1
FILE ?= input.txt

sol: utils.o helpers.o sol.o
	g++ ${FLAGS} ${UTILS} sol.o utils.o helpers.o -o sol

sol.o: sol.cc
	g++ ${FLAGS} ${UTILS} -c sol.cc

utils.o: ../utils.cc
	g++ ${FLAGS} ${UTILS} -c ../utils.cc

helpers.o: ../helpers.cc
	g++ ${FLAGS} ${UTILS} -c ../helpers.cc

run: sol
	./sol ${PART} ${FILE}

debug: utils.g helpers.g sol.g
	g++ ${FLAGS} ${UTILS} -g sol.o utils.o helpers.o -o sol

sol.g: sol.cc
	g++ ${FLAGS} ${UTILS} -g -c sol.cc

utils.g: ../utils.cc
	g++ ${FLAGS} ${UTILS} -g -c ../utils.cc

helpers.g: ../helpers.cc
	g++ ${FLAGS} ${UTILS} -g -c ../helpers.cc

compdb:
	compiledb -n make 

clean:
	rm *.o sol
	rm -rf *.dSYM
