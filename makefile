.DEFAULT_GOAL := all
MAKEFLAGS     += --no-builtin-rules
SHELL         := bash

ASTYLE        := astyle
CHECKTESTDATA := checktestdata
CPPCHECK      := cppcheck
DOXYGEN       := doxygen
VALGRIND      := valgrind

ifeq ($(shell uname -s), Darwin)
    BOOST    := /usr/local/include/boost
    CXX      := g++-10
    CXXFLAGS := --coverage -pedantic -std=c++17 -O3 -I/usr/local/include -Wall -Wextra
    GCOV     := gcov-10
    GTEST    := /usr/local/include/gtest
    LDFLAGS  := -lgtest -lgtest_main
else ifeq ($(shell uname -p), unknown)
    BOOST    := /usr/include/boost
    CXX      := g++
    CXXFLAGS := --coverage -pedantic -std=c++17 -O3 -Wall -Wextra
    GCOV     := gcov
    GTEST    := /usr/include/gtest
    LDFLAGS  := -lgtest -lgtest_main -pthread
else
    BOOST    := /usr/include/boost
    CXX      := g++-9
    CXXFLAGS := --coverage -pedantic -std=c++17 -O3 -Wall -Wextra
    GCOV     := gcov-9
    GTEST    := /usr/local/include/gtest
    LDFLAGS  := -lgtest -lgtest_main -pthread
endif

# upload files to the Disease Propagation Modeling code repo
add:
	make clean
	@echo
	git add .gitignore
	git add .gitlab-ci.yml
	git add Person.cpp
	git add Person.hpp
	git add Population.cpp
	git add Population.hpp
	git add makefile
	git add README.md

# remove executables and temporary files
clean:
	rm -f *.gcda
	rm -f *.gcno
	rm -f *.gcov
	rm -f *.plist
	rm -f *.tmp
	rm -f RunDPM
	rm -f TestDPM

# auto format the code
format:
	$(ASTYLE) Person.cpp
	$(ASTYLE) Person.hpp
	$(ASTYLE) Population.cpp
	$(ASTYLE) Population.hpp

# compile test harness
TestDPM: Population.hpp Population.cpp Person.hpp Person.cpp TestDPM.cpp
	-$(CPPCHECK) Population.cpp
	-$(CPPCHECK) Person.cpp
	-$(CPPCHECK) TestDPM.cpp
	$(CXX) $(CXXFLAGS) Population.hpp Population.cpp Person.hpp Person.cpp TestDPM.cpp -o TestDPM $(LDFLAGS)

# execute test harness
test: TestDPM
	$(VALGRIND) ./TestDPM
	$(GCOV) Population.cpp | grep -B 2 "cpp.gcov"

RunDPM: RunDPM.cpp Population.hpp Population.cpp Person.hpp Person.cpp
	-$(CPPCHECK) Population.cpp
	-$(CPPCHECK) Person.cpp
	-$(CPPCHECK) RunDPM.cpp
		$(CXX) $(CXXFLAGS) Population.cpp Person.cpp RunDPM.cpp -o RunDPM $(LDFLAGS)
run: RunDPM
	./RunDPM