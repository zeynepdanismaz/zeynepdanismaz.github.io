.PHONY: all test test-q1 test-q2 test-q3 test-q4 grade run benchmark clean distclean

CXX      = g++
CXXFLAGS = -Wall --std=c++17

all: clean test

lab3Test: test_lab3.o MainProgram.o catch_amalgamated.o
	$(CXX) $(CXXFLAGS) test_lab3.o MainProgram.o catch_amalgamated.o -o lab3Test

test_lab3.o: test_lab3.cpp functions.hpp
	$(CXX) $(CXXFLAGS) -c test_lab3.cpp -o test_lab3.o

# For the TESTS, your main() is renamed to student_main so it does not clash
# with Catch2's main — your main() is never executed while grading.
# Your code is compiled with -O2 so measured timings are realistic.
MainProgram.o: MainProgram.cpp functions.hpp
	$(CXX) $(CXXFLAGS) -O2 -Dmain=student_main -c MainProgram.cpp -o MainProgram.o

# Compile Catch2 implementation (this TU provides Catch's symbols AND its main).
# Slowest step (~10 s); it only runs once — later builds reuse the .o
catch_amalgamated.o: catch_amalgamated.cpp catch_amalgamated.hpp
	$(CXX) $(CXXFLAGS) -c catch_amalgamated.cpp -o catch_amalgamated.o

test: lab3Test
	./lab3Test

# Run a single question's test case in isolation, e.g. `make test-q1`.
test-q1: lab3Test
	./lab3Test "[q1]"

test-q2: lab3Test
	./lab3Test "[q2]"

test-q3: lab3Test
	./lab3Test "[q3]"

test-q4: lab3Test
	./lab3Test "[q4]"

# Per-question PASS/FAIL summary (25 points each).
grade: lab3Test
	@bash grade.sh

# Build YOUR program with YOUR main() and run it (results + runtime comparison).
lab3Main: MainProgram.cpp functions.hpp
	$(CXX) $(CXXFLAGS) -O2 MainProgram.cpp -o lab3Main

run: lab3Main
	./lab3Main

benchmark: run

# Keeps catch_amalgamated.o so rebuilding is fast; `make distclean` removes it too.
clean:
	rm -f lab3Test lab3Main test_lab3.o MainProgram.o

distclean: clean
	rm -f catch_amalgamated.o
