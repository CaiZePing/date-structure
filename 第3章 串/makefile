# Makefile for mystring Implementation

NEXT ?= 0
TEST ?= 0

make: main.cpp mystring.cpp
	g++ -o mystring main.cpp mystring.cpp -I. -std=c++11 -DNEXT=$(NEXT) -DTEST=$(TEST)

clear:
	rm -f mystring