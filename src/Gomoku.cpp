# include "Gomoku.hpp"
# include "Solver.hpp"


void print_board(std::vector< std::vector<short> >& _board){
    for (auto line: _board) {
        for (auto element: line){
            std::cout << element << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}


Gomoku::Gomoku(){
    _boardSize = 19;
    _windowHeight = 600;
    _windowWidth = 800;
    _circleSize = 0.85 * 0.5 * _windowHeight / _boardSize;
    _gridSize = _windowHeight / _boardSize;

    _turn = 1;
    _winner = 0;
    _ai = false;

    _board = this->_createBorad();
    _window = sf::RenderWindow(sf::VideoMode({_windowWidth, _windowHeight}), "Gomoku");
    _solver = Solver();

	_captureStone = {0, 0};
}


Gomoku::~Gomoku(){

}


void Gomoku::useAI(bool ai){
	_ai = ai;
}


std::vector< std::vector<short> > Gomoku::_createBorad(){
    std::vector< std::vector<short> > board;

	for (size_t i = 0; i < _boardSize; i++){
		std::vector<short> line;
		for (size_t j = 0; j < _boardSize; j++){
			line.push_back(0);
		}
		board.push_back(line);
	}
	return board;
}


int Gomoku::_checkWinning(int player, unsigned int x, unsigned int y){
	if (_captureStone[0] >= 10) {return 1;} 
	else if (_captureStone[1] >= 10) {return 2;}
    
	return (_checkPlayerWinning(player, x, y));
}


int Gomoku::_checkPlayerWinning(int player, unsigned int lastX, unsigned int lastY){

	int minX = std::max(0, static_cast<int>(lastX) - 4);
	int maxX = std::min(static_cast<int>(_boardSize) - 4, static_cast<int>(lastX) + 1);

	int minY = std::max(0, static_cast<int>(lastY) - 4);
	int maxY = std::min(static_cast<int>(_boardSize) - 4, static_cast<int>(lastY) + 1);

	// Check row
	for (int i = minX; i < maxX; i++){
		bool win = true;
		for (int j = i; j < 5 + i ; j++){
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
			if (y >= static_cast<int>(_boardSize) || y < 0){
				// Out of bound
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
			if (y >= static_cast<int>(_boardSize) || y < 0){
				// Out of bound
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
    return _solver.solve(_board);
}



bool Gomoku::capture(int x, int y){

	// Horizontal
	if ((x + 3 < static_cast<int>(_boardSize) && _board[x + 3][y] == _turn)
		&& (_board[x + 1][y] != 0 && _board[x + 1][y] != _turn && _board[x + 2][y] != 0 && _board[x + 2][y] != _turn)){
			_board[x + 1][y] = 0;
			_board[x + 2][y] = 0;
			return true;
	}
	if ((x - 3 > 0 && _board[x - 3][y] == _turn)
		&& (_board[x - 1][y] != 0 && _board[x - 1][y] != _turn && _board[x - 2][y] != 0 && _board[x - 2][y] != _turn)){
			_board[x - 1][y] = 0;
			_board[x - 2][y] = 0;
			return true;
	}

	// Vertical
	if ((y + 3 < static_cast<int>(_boardSize) && _board[x][y + 3] == _turn)
		&& (_board[x][y + 1] != 0 && _board[x][y + 1] != _turn && _board[x][y + 2] != 0 && _board[x][y + 2] != _turn)){
			_board[x][y + 1] = 0;
			_board[x][y + 2] = 0;
			return true;
	}
	if ((y - 3 > 0 && _board[x][y - 3] == _turn)
		&& (_board[x][y - 1] != 0 && _board[x][y - 1] != _turn && _board[x][y - 2] != 0 && _board[x][y - 2] != _turn)){
			_board[x][y - 1] = 0;
			_board[x][y - 2] = 0;
			return true;
	}

	// Diagonal
	if ((x + 3 < static_cast<int>(_boardSize) && y + 3 < static_cast<int>(_boardSize) && _board[x + 3][y + 3] == _turn)
		&& 
		(_board[x + 1][y + 1] != 0 && _board[x + 1][y + 1] != _turn && _board[x + 2][y + 2] != 0 && _board[x + 2][y + 2] != _turn)){
			_board[x + 1][y + 1] = 0;
			_board[x + 2][y + 2] = 0;
			return true;
	}
	if ((x - 3 >= 0 && y - 3 >= 0 && _board[x - 3][y - 3] == _turn) 
		&& 
		(_board[x - 1][y - 1] != 0 && _board[x - 1][y - 1] != _turn && _board[x - 2][y - 2] != 0 && _board[x - 2][y - 2] != _turn)) {
			_board[x - 1][y - 1] = 0;
			_board[x - 2][y - 2] = 0;
			return true;
	}
	if ((x + 3 < static_cast<int>(_boardSize) && y - 3 >= 0 && _board[x + 3][y - 3] == _turn)
		&& 
		(_board[x + 1][y - 1] != 0 && _board[x + 1][y - 1] != _turn && _board[x + 2][y - 2] != 0 && _board[x + 2][y - 2] != _turn)){
			_board[x + 1][y - 1] = 0;
			_board[x + 2][y - 2] = 0;
			return true;
	}
	if ((x - 3 >= 0 && y + 3 < static_cast<int>(_boardSize) && _board[x - 3][y + 3] == _turn)
		&&
		(_board[x - 1][y + 1] != 0 && _board[x - 1][y + 1] != _turn && _board[x - 2][y + 2] != 0 && _board[x - 2][y + 2] != _turn)){
			_board[x - 1][y + 1] = 0;
			_board[x - 2][y + 2] = 0;
			return true;
	}
	return false;
}



// bool Gomoku::beCaptured(int x, int y){

// 	int opponent = 0;

// 	if (_turn == 1) { opponent = 0;}
// 	else if (_turn == 0){opponent = 1;}

// 	// Horizontal
// 	if ((x + 3 < static_cast<int>(_boardSize) && _board[x + 3][y] == _turn)
// 		&& (_board[x + 1][y] != 0 && _board[x + 1][y] != _turn && _board[x + 2][y] != 0 && _board[x + 2][y] != _turn)){
// 			_board[x + 1][y] = 0;
// 			_board[x + 2][y] = 0;
// 			return true;
// 	}
// 	if ((x - 3 > 0 && _board[x - 3][y] == _turn)
// 		&& (_board[x - 1][y] != 0 && _board[x - 1][y] != _turn && _board[x - 2][y] != 0 && _board[x - 2][y] != _turn)){
// 			_board[x - 1][y] = 0;
// 			_board[x - 2][y] = 0;
// 			return true;
// 	}

// 	// Vertical
// 	if ((y + 3 < static_cast<int>(_boardSize) && _board[x][y + 3] == _turn)
// 		&& (_board[x][y + 1] != 0 && _board[x][y + 1] != _turn && _board[x][y + 2] != 0 && _board[x][y + 2] != _turn)){
// 			_board[x][y + 1] = 0;
// 			_board[x][y + 2] = 0;
// 			return true;
// 	}
// 	if ((y - 3 > 0 && _board[x][y - 3] == _turn)
// 		&& (_board[x][y - 1] != 0 && _board[x][y - 1] != _turn && _board[x][y - 2] != 0 && _board[x][y - 2] != _turn)){
// 			_board[x][y - 1] = 0;
// 			_board[x][y - 2] = 0;
// 			return true;
// 	}

// 	// Diagonal
// 	if ((x + 3 < static_cast<int>(_boardSize) && y + 3 < static_cast<int>(_boardSize) && _board[x + 3][y + 3] == _turn)
// 		&& 
// 		(_board[x + 1][y + 1] != 0 && _board[x + 1][y + 1] != _turn && _board[x + 2][y + 2] != 0 && _board[x + 2][y + 2] != _turn)){
// 			_board[x + 1][y + 1] = 0;
// 			_board[x + 2][y + 2] = 0;
// 			return true;
// 	}
// 	if ((x - 3 >= 0 && y - 3 >= 0 && _board[x - 3][y - 3] == _turn) 
// 		&& 
// 		(_board[x - 1][y - 1] != 0 && _board[x - 1][y - 1] != _turn && _board[x - 2][y - 2] != 0 && _board[x - 2][y - 2] != _turn)) {
// 			_board[x - 1][y - 1] = 0;
// 			_board[x - 2][y - 2] = 0;
// 			return true;
// 	}
// 	if ((x + 3 < static_cast<int>(_boardSize) && y - 3 >= 0 && _board[x + 3][y - 3] == _turn)
// 		&& 
// 		(_board[x + 1][y - 1] != 0 && _board[x + 1][y - 1] != _turn && _board[x + 2][y - 2] != 0 && _board[x + 2][y - 2] != _turn)){
// 			_board[x + 1][y - 1] = 0;
// 			_board[x + 2][y - 2] = 0;
// 			return true;
// 	}
// 	if ((x - 3 >= 0 && y + 3 < static_cast<int>(_boardSize) && _board[x - 3][y + 3] == _turn)
// 		&&
// 		(_board[x - 1][y + 1] != 0 && _board[x - 1][y + 1] != _turn && _board[x - 2][y + 2] != 0 && _board[x - 2][y + 2] != _turn)){
// 			_board[x - 1][y + 1] = 0;
// 			_board[x - 2][y + 2] = 0;
// 			return true;
// 	}
// 	return false;
// }


std::vector< std::vector<short> > Gomoku::_updateBorad(int x, int y){
    if (_board[x][y] == 0){
		_board[x][y] = _turn;

		if (capture(x, y)) {
			_captureStone[_turn - 1] += 2;
			std::cout << _turn << " has captured stone "
					<< " White " <<  _captureStone[0]
					<< " Black " <<  _captureStone[1]
					<< std::endl;
			_winner = _checkWinning(_turn, x, y);
			return _board;
		}
		
		std::cout << "Updated: " << x << " " << y << " to " << _turn << std::endl;
		_winner = _checkWinning(_turn, x, y);
		if (_winner != 0){
			return _board;
		}
		if (_turn == 1) {
			_turn = 2;
			if (_ai) {
				Position pos1 = _gomokuSolver();
				x = pos1.x;
				y = pos1.y;
				_board[x][y] = _turn;
				_winner = _checkWinning(_turn, x, y);
				_turn = 1;
			}
		} else if (_turn == 2){
			_turn = 1;
		}
	}
	return _board;
}


void Gomoku::_drawGridLine(bool vertical, float pos){
    sf::RectangleShape line({static_cast<float>(_windowHeight), 2.f});
	if (vertical){
		line.setPosition({pos, 0});
	} else {
		line.setPosition({0, pos});
	}
	line.setFillColor(sf::Color::Black);
	line.setOrigin({0.f, 0.f});
	if (vertical){
		line.rotate(sf::degrees(90));
	}
	_window.draw(line);
}


void Gomoku::_drawGrid(){
    for (size_t i = 0; i < _boardSize; i++){
		_drawGridLine(true, _gridSize * (i + 0.5));
	}
	for (size_t i = 0; i < _boardSize; i++){
		_drawGridLine(false, _gridSize * (i + 0.5));
	}
	_drawGridLine(true, _windowHeight);
}


void Gomoku::_drawBorad(){
    _drawGrid();

	for (size_t i = 0; i < _board.size(); i++) {
		for (size_t j = 0; j < _board[i].size(); j++){
			if (_board[i][j] == 0){
				continue;
			}
			sf::CircleShape shape(_circleSize);
			shape.setPosition({_gridSize * i, _gridSize * j});
			shape.setOutlineThickness(2.f);
			shape.setOutlineColor(sf::Color(20, 20, 20));
			if (_board[i][j] == 1){	
				shape.setFillColor(sf::Color(250, 250, 250));
			} else if (_board[i][j] == 2) {
				shape.setFillColor(sf::Color(70, 70, 70));
			}
			_window.draw(shape);
		}
	}
	_window.display();
}


int Gomoku::_winningHandler(){
    if (_winner == 1){
		std::cout << "White win!" << std::endl;
		sf::sleep(sf::seconds(1));
		_window.close();
		return true;
	} else if (_winner == 2){
		std::cout << "Black win!" << std::endl;
		sf::sleep(sf::seconds(1));
		_window.close();
		return true;
	} else {
		return false;
	} 
}


int Gomoku::run(){
	while (_window.isOpen()){
		while (const std::optional event = _window.pollEvent()){
			if (event->is<sf::Event::Closed>())
				_window.close();
			if (const auto* mb = event->getIf<sf::Event::MouseButtonPressed>())
			{
				if (mb->button == sf::Mouse::Button::Left){
					sf::Vector2i px = mb->position;
					
					unsigned int x = round((px.x - _gridSize * 0.5) / _gridSize);
					unsigned int y = round((px.y - _gridSize * 0.5) / _gridSize);
                    // std::cout << x << " " << y << std::endl;
					if (x > _boardSize - 1 || y > _boardSize - 1){
						continue;
					}
					_board = _updateBorad(x, y);
					_drawBorad();
					
					if (_winningHandler()){
						return 0;
					}
				}
			}
		}
		_window.clear(sf::Color(255, 229, 204));
		_drawBorad();
	}
	return 0;
}