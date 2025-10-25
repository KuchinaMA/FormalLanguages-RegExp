CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -O2
COVERAGE_FLAGS = -fprofile-arcs -ftest-coverage
GTEST_FLAGS = -lgtest -lgtest_main -pthread

COVERAGE_SOURCES = regex_solver.cpp
MAIN_SOURCE = main.cpp
TEST_SOURCE = test.cpp

all: build test

build: $(MAIN_SOURCE) $(COVERAGE_SOURCES) regex_solver.hpp
	$(CXX) $(CXXFLAGS) -o regex_solver $(MAIN_SOURCE) $(COVERAGE_SOURCES)

build_test: $(TEST_SOURCE) $(COVERAGE_SOURCES) regex_solver.hpp
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) -o test_runner $(TEST_SOURCE) $(COVERAGE_SOURCES) $(GTEST_FLAGS)

test: build_test
	./test_runner

coverage: clean build_test
	./test_runner
	@echo "====== Coverage ======"
	@gcov -b -c test_runner-regex_solver.gcda > gcov_output.txt 2>&1
	@echo "File 'regex_solver.cpp':"
	@grep -A 4 "File 'regex_solver.cpp'" gcov_output.txt
	@rm -f gcov_output.txt
	@rm -f *.h.gcov *.tcc.gcov 2>/dev/null || true

clean:
	rm -f *.gcno *.gcda *.gcov
	rm -f *.info
	rm -rf coverage_report
	rm -f regex_solver test_runner
	rm -f gcov_output.txt

install-deps:
	sudo apt-get update
	sudo apt-get install -y g++ lcov libgtest-dev

run: build
	./regex_solver

.PHONY: all build test coverage clean install-deps run