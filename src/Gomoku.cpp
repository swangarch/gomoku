# include "Gomoku.hpp"
# include "Solver.hpp"

Gomoku::Gomoku() : _board(SIZE, std::vector<uint8_t>(SIZE)), _ui(UI()), _turn(1), _winner(0), _ai(false), _sugg(false), _suggPos(Position({-1, -1})), _captureStone({0, 0}), _winnerRecord({0, 0})
{
	_solver = Solver();
	_solver.setTimeLimit(0.5);
}

Gomoku::~Gomoku(){

}

void Gomoku::_reset(){
    _turn = 1;
    _winner = 0;
	_suggPos = Position({-1, -1});
	_board = std::vector<std::vector<uint8_t>>(SIZE, std::vector<uint8_t>(SIZE));
	_captureStone = {0, 0};
}

void Gomoku::useAI(bool ai){
	_ai = ai;
}

int Gomoku::_checkWinning(int player, unsigned int x, unsigned int y){
	if (_captureStone[0] >= Solver::CAPTURE_TO_WIN) {return 1;} 
	else if (_captureStone[1] >= Solver::CAPTURE_TO_WIN) {return 2;}
    
	return (_checkAlignmentWinning(player, x, y));
}

int Gomoku::_checkAlignmentWinning(int player, unsigned int lastX, unsigned int lastY){

	int minX = std::max(0, static_cast<int>(lastX) - 4);
	int maxX = std::min(static_cast<int>(SIZE) - 4, static_cast<int>(lastX) + 1);

	int minY = std::max(0, static_cast<int>(lastY) - 4);
	int maxY = std::min(static_cast<int>(SIZE) - 4, static_cast<int>(lastY) + 1);

	// Check row
	for (int i = minX; i < maxX; i++){
		bool win = true;
		for (int j = i; j < i + 5; j++){
			if (_board[j][lastY] != player){
				win = false;
				break;
			}
		}
		if (win) { return player; }
	}
	// Check col
	for (int i = minY; i < maxY; i++){
		bool win = true;
		for (int j = i; j < 5 + i ; j++){
			if (_board[lastX][j] != player){
				win = false;
				break;
			}
		}
		if (win) { return player; }
	}
	// Check diagonal 1
	for (int i = minX; i < maxX; i++){
		bool win = true;
		for (int j = i; j < i + 5 ; j++){
			int x = j;
			int y = lastY - lastX + j;
			if (y >= static_cast<int>(SIZE) || y < 0){
				win = false;
				break;
			}
			if (_board[x][y] != player){
				win = false;
				break;
			}
		}
		if (win) { return player; }
	}
	// Check diagonal 2
	for (int i = minX; i < maxX; i++){
		bool win = true;
		for (int j = i; j < i + 5 ; j++){
			int x = j;
			int y = lastY + lastX - j;
			if (y >= static_cast<int>(SIZE) || y < 0){
				win = false;
				break;
			}
			if (_board[x][y] != player){
				win = false;
				break;
			}
		}
		if (win) { return player; }
	}
	return 0;
}

Position Gomoku::_gomokuSolver(){
    Position pos = _solver.solve(_board, _turn, _captureStone);
    std::cout << "Solver: depth " << _solver.getLastDepth()
        << ", nodes " << _solver.getLastNodes()
        << ", score " << _solver.getLastScore()
        << ", line " << _solver.getLastPV() << std::endl;
    return pos;
}

bool Gomoku::capture(int x, int y){

	bool captured = false;

	// Horizontal
	if ((x + 3 < static_cast<int>(SIZE) && _board[x + 3][y] == _turn)
		&& (_board[x + 1][y] != 0 && _board[x + 1][y] != _turn && _board[x + 2][y] != 0 && _board[x + 2][y] != _turn)){
			_board[x + 1][y] = 0;
			_board[x + 2][y] = 0;
			captured = true;
	}
	else if ((x - 3 > 0 && _board[x - 3][y] == _turn)
		&& (_board[x - 1][y] != 0 && _board[x - 1][y] != _turn && _board[x - 2][y] != 0 && _board[x - 2][y] != _turn)){
			_board[x - 1][y] = 0;
			_board[x - 2][y] = 0;
			captured = true;
	}

	// Vertical
	else if ((y + 3 < static_cast<int>(SIZE) && _board[x][y + 3] == _turn)
		&& (_board[x][y + 1] != 0 && _board[x][y + 1] != _turn && _board[x][y + 2] != 0 && _board[x][y + 2] != _turn)){
			_board[x][y + 1] = 0;
			_board[x][y + 2] = 0;
			captured = true;
	}
	else if ((y - 3 > 0 && _board[x][y - 3] == _turn)
		&& (_board[x][y - 1] != 0 && _board[x][y - 1] != _turn && _board[x][y - 2] != 0 && _board[x][y - 2] != _turn)){
			_board[x][y - 1] = 0;
			_board[x][y - 2] = 0;
			captured = true;
	}

	// Diagonal
	else if ((x + 3 < static_cast<int>(SIZE) && y + 3 < static_cast<int>(SIZE) && _board[x + 3][y + 3] == _turn)
		&& 
		(_board[x + 1][y + 1] != 0 && _board[x + 1][y + 1] != _turn && _board[x + 2][y + 2] != 0 && _board[x + 2][y + 2] != _turn)){
			_board[x + 1][y + 1] = 0;
			_board[x + 2][y + 2] = 0;
			captured = true;
	}
	else if ((x - 3 >= 0 && y - 3 >= 0 && _board[x - 3][y - 3] == _turn) 
		&& 
		(_board[x - 1][y - 1] != 0 && _board[x - 1][y - 1] != _turn && _board[x - 2][y - 2] != 0 && _board[x - 2][y - 2] != _turn)) {
			_board[x - 1][y - 1] = 0;
			_board[x - 2][y - 2] = 0;
			captured = true;
	}
	else if ((x + 3 < static_cast<int>(SIZE) && y - 3 >= 0 && _board[x + 3][y - 3] == _turn)
		&& 
		(_board[x + 1][y - 1] != 0 && _board[x + 1][y - 1] != _turn && _board[x + 2][y - 2] != 0 && _board[x + 2][y - 2] != _turn)){
			_board[x + 1][y - 1] = 0;
			_board[x + 2][y - 2] = 0;
			captured = true;
	}
	else if ((x - 3 >= 0 && y + 3 < static_cast<int>(SIZE) && _board[x - 3][y + 3] == _turn)
		&&
		(_board[x - 1][y + 1] != 0 && _board[x - 1][y + 1] != _turn && _board[x - 2][y + 2] != 0 && _board[x - 2][y + 2] != _turn)){
			_board[x - 1][y + 1] = 0;
			_board[x - 2][y + 2] = 0;
			captured = true;
	}
	else {
		captured = false;
	}
	if (captured) {
		_captureStone[_turn - 1] += 2;
		std::cout << _turn << " has captured stone "
				<< " White " <<  _captureStone[0]
				<< " Black " <<  _captureStone[1]
				<< std::endl;
	}
	return captured;
}

bool Gomoku::isOnBoard(int x, int y) const {
	return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

std::vector<std::vector<uint8_t>> Gomoku::_updateBorad(int x, int y){
    if (_board[x][y] == 0){
		_board[x][y] = _turn;
		_winner = _checkWinning(_turn, x, y);
		if (_winner != 0){
			return _board;
		}
		_board[x][y] = 0;
		if (checkDoubleFreeThree(x, y))
		{
			std::cout << "Forbidden move: double three is illegal" << std::endl;
			return _board;
		}
		_board[x][y] = _turn;
		capture(x, y);
		//std::cout << "Updated: " << x << " " << y << " to " << _turn << std::endl;

		_turn = _turn == 1 ? 2 : 1;
		if (_turn == 2 && _ai) {
			Position pos1 = _gomokuSolver();
			if (pos1.x < 0 || pos1.y < 0 || !isOnBoard(pos1.x, pos1.y)){
				std::cout << "AI found no move." << std::endl;
				_suggPos = Position({-1, -1});
				return _board;
			}
			x = pos1.x;
			y = pos1.y;
			_board[x][y] = _turn;
			capture(x, y);
			_winner = _checkWinning(_turn, x, y);
			_turn = 1;
		} else if (_sugg){
			_suggPos = _gomokuSolver();
		} else {
			_suggPos.x = -1;
			_suggPos.y = -1;
		}
	}
	return _board;
}

int Gomoku::_winningHandler(){
	if (_winner == 0){ return false; }
	
	_ui.draw(_board, _captureStone, _winnerRecord, _ai, _turn, _suggPos);
	std::string winningMessage = _winner == 1? std::string("White win!") : std::string("Black win!");
	_ui.drawText(winningMessage, 20, 0.5, 0.5, sf::Color(0, 0, 0));
	std::cout << winningMessage << std::endl;
	_winnerRecord[_winner - 1] += 1;
	sf::sleep(sf::seconds(3));
	this->_reset();
	return true;
}

int Gomoku::run(){

	float gridSize = _ui.getGridSize();

	while (_ui.getWindow().isOpen()){
		while (const std::optional event = _ui.getWindow().pollEvent()){
			if (event->is<sf::Event::Closed>())
				_ui.getWindow().close();
			if (const auto* mb = event->getIf<sf::Event::MouseButtonPressed>())
			{
				if (mb->button == sf::Mouse::Button::Left){
					sf::Vector2i px = mb->position;

					if (px.x < gridSize || px.y < gridSize){
						continue;
					}
					
					unsigned int x = round((px.x - gridSize * 1.5) / gridSize);
					unsigned int y = round((px.y - gridSize * 1.5) / gridSize);
					if (x > SIZE - 1 || y > SIZE - 1){
						continue;
					}
					_board = _updateBorad(x, y);
					if (_winningHandler()){}
				}
			}
			if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()){
				if (keyPressed->scancode == sf::Keyboard::Scan::R){
					std::cout << "Game is reset." << std::endl;
					this->_reset();
				} else if (keyPressed->scancode == sf::Keyboard::Scan::A){
					if (_ai) {_ai = false;}
					else {_ai = true;}
					std::cout << "AI is " << _ai << std::endl;
				} else if (keyPressed->scancode == sf::Keyboard::Scan::S){
					if (_sugg) {
						_sugg = false;
						std::cout << "AI suggestion is activated." << std::endl;
					} else {
						_sugg = true;
						std::cout << "AI suggestion is deactivated." << std::endl;
					}
				}
			}
		}
		_ui.getWindow().clear(sf::Color(255, 229, 204));
		_ui.draw(_board, _captureStone, _winnerRecord, _ai, _turn, _suggPos);
	}
	return 0;
}

bool Gomoku::checkDoubleFreeThree(int lastX, int lastY) const
{
	int dirs[8][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}, {-1, -1}, {1, 1}, {1, -1}, {-1, 1}};

	uint8_t threeCount = 0;
	uint8_t opponentColor = _turn == 1 ? 2 : 1;

	for (int i = 0; i < 4; i++)
	{
		uint8_t curCount = 0;
		int dx1 = dirs[i * 2][0], dy1 = dirs[i * 2][1], dx2 = dirs[i * 2 + 1][0], dy2 = dirs[i * 2 + 1][1];
		int x1 = lastX + dx1, y1 = lastY + dy1, x2 = lastX + dx2, y2 = lastY + dy2;
		if (isOnBoard(x1, y1) && _board[x1][y1] != opponentColor && isOnBoard(x2, y2) && _board[x2][y2] != opponentColor) curCount = 1;
		else continue;
		int distance = 0;
		while (isOnBoard(x1 + dx1, y1 + dy1) && _board[x1 + dx1][y1 + dy1] != opponentColor && distance++ < 3)
		{
			if (_board[x1][y1] == _turn) curCount++;
			x1 += dx1;
			y1 += dy1;
		}
		distance = 0;
		while (isOnBoard(x2 + dx2, y2 + dy2) && _board[x2 + dx2][y2 + dy2] != opponentColor && distance++ < 3)
		{
			if (_board[x2][y2] == _turn) curCount++;
			x2 += dx2;
			y2 += dy2;
		}
		if (curCount >= 3) threeCount++;
		if (threeCount >= 2) return true;
	}
	return false;
}
