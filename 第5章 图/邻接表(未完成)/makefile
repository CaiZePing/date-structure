# Makefile for adjacencyList Implementation

TEST ?= 0
Dijkstra ?= 0

CANSHU := -DTEST=$(TEST) -DDijkstra=${Dijkstra}

make: main.cpp adjacencyList.cpp
	g++ -o adjacencyList main.cpp adjacencyList.cpp -I. -std=c++11 ${CANSHU}

clear:
	rm -f adjacencyList