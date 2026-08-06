install:
# 	apt-get install libsfml-dev
	dnf install SFML-devel


compile:
	g++ -c src/example.cpp -o gomoku