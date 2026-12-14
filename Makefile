CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic -g

SRC      = Pitannya.cpp NaborPytan.cpp TekstUtils.cpp
OBJ      = $(SRC:.cpp=.o)

TEST_SRC = tests/test_main.cpp \
           tests/test_tekstove.cpp \
           tests/test_chastkove.cpp \
           tests/test_vybir.cpp \
           tests/test_nabor.cpp \
           tests/test_serializatsiia.cpp \
           tests/test_tekstutils.cpp \
           tests/test_poshuk.cpp \
           tests/test_sortuvannia.cpp \
           tests/test_serializatsiia_naboru.cpp

TEST_OBJ = $(TEST_SRC:.cpp=.o)

.PHONY: all run tests clean

all: laba3 tests_bin

laba3: $(OBJ) main.o
	$(CXX) $(CXXFLAGS) -o $@ $^

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

tests_bin: $(OBJ) $(TEST_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

run: laba3
	./laba3

tests: tests_bin
	./tests_bin

clean:
	rm -f $(OBJ) main.o $(TEST_OBJ) laba3 tests_bin
