install:
# 	apt-get install libsfml-dev
	dnf install SFML-devel


compile:
	g++ -std=c++20 src/example.cpp -o gomoku