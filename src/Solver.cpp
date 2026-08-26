# include "Solver.hpp"


Solver::Solver(){}


Solver::~Solver(){}


int Solver::_randomGen(unsigned int boardSize){
    std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dis(0, boardSize - 1);

	return dis(gen);
}


Position Solver::solve(std::vector<std::vector<uint8_t>>& board, int turn){
    Position pos;
	int x;
	int y;
	(void)turn;

	while (true) {
		x = _randomGen(board.size());
		y = _randomGen(board.size());
		if (board[x][y] == 0){
			break;
		}
	}
	pos.x = x;
	pos.y = y;
	return pos;
}
