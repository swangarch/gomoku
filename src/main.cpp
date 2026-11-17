#include "Gomoku.hpp"

int main(int ac, char** av){
    Gomoku gomoku = Gomoku();
    
    if (ac >= 2 && std::string(av[1]) == "--ai"){
        gomoku.useAI(true);
    }
	//int* x = new int[100];
	//std::cout << x << std::endl;
    gomoku.run();

    return 0;
}
