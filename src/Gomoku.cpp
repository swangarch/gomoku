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
    _ai = true;

    _board = this->_createBorad();
    _window = sf::RenderWindow(sf::VideoMode({_windowWidth, _windowHeight}), "Gomoku");
    _solver = Solver();
}


Gomoku::~Gomoku(){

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


bool Gomoku::_checkPlayerWinning(int player){
    for (size_t i = 0; i < _board.size() - 4; i++) {
		for (size_t j = 0; j < _board.size(); j++){
			if (_board[i][j] == player && 
				_board[i + 1][j] == player &&
				_board[i + 2][j] == player &&
				_board[i + 3][j] == player &&
				_board[i + 4][j] == player
			) {
				return true;
			}
		}
	}
	for (size_t i = 0; i < _board.size(); i++) {
		for (size_t j = 0; j < _board.size() - 4; j++){
			if (_board[i][j] == player && 
				_board[i][j + 1] == player &&
				_board[i][j + 2] == player &&
				_board[i][j + 3] == player &&
				_board[i][j + 4] == player
			) {
				return true;
			}
		}
	}
	for (size_t i = 0; i < _board.size() - 4; i++) {
		for (size_t j = 0; j < _board.size() - 4; j++){
			if (_board[i][j] == player && 
				_board[i + 1][j + 1] == player &&
				_board[i + 2][j + 2] == player &&
				_board[i + 3][j + 3] == player &&
				_board[i + 4][j + 4] == player
			) {
				return true;
			}
		}
	}
	for (size_t i = 5; i < _board.size(); i++) {
		for (size_t j = 0; j < _board.size() - 4; j++){
			if (_board[i][j] == player && 
				_board[i - 1][j + 1] == player &&
				_board[i - 2][j + 2] == player &&
				_board[i - 3][j + 3] == player &&
				_board[i - 4][j + 4] == player
			) {
				return true;
			}
		}
	}
	return false;
}


int Gomoku::_checkWinning(){
    if (_checkPlayerWinning(1)){
		return 1;
	} else if (_checkPlayerWinning(2)){
		return 2;
	} else {
		return 0;
	}
}


Position Gomoku::_gomokuSolver(){
    return _solver.solve(_board);
}


std::vector< std::vector<short> > Gomoku::_updateBorad(int x, int y){
    if (_board[x][y] == 0){
		_board[x][y] = _turn;
		std::cout << "Updated: " << x << " " << y << " to " << _turn << std::endl;
		_winner = _checkWinning();
		if (_winner != 0){
			return _board;
		}
		if (_turn == 1) {
			_turn = 2;
			if (_ai) {
				Position pos1 = _gomokuSolver();
				_board[pos1.x][pos1.y] = _turn;
				_turn = 1;
			}
		} else if (_turn == 2){
			_turn = 1;
		}
	}
	_winner = _checkWinning();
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
                    std::cout << x << " " << y << std::endl;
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