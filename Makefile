# src= src/Gomoku.cpp \
# 	src/main.cpp

compile:
	g++ -std=c++20 src/Gomoku.cpp src/Solver.cpp src/main.cpp -o gomoku \
		-I$$(brew --prefix sfml)/include -Iincludes\
		-L$$(brew --prefix sfml)/lib \
		-lsfml-graphics -lsfml-window -lsfml-system

install-fedora:
	sudo dnf install SFML-devel

install-debian:
	sudo apt-get install libsfml-dev

install-mac:
	brew install sfml -y
