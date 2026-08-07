compile:
	g++ -std=c++20 src/example.cpp -o gomoku \
		-I$$(brew --prefix sfml)/include \
		-L$$(brew --prefix sfml)/lib \
		-lsfml-graphics -lsfml-window -lsfml-system

install:
# 	apt-get install libsfml-dev
	dnf install SFML-devel


install-mac:
# 	apt-get install libsfml-dev
	brew install sfml -y
