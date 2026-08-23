# include "Gomoku.hpp"
# include "Solver.hpp"

// void print_board(std::vector<std::vector<uint8_t>>& _board){
//     for (auto line: _board) {
//         for (auto element: line)
//             std::cout << element << " ";
//         std::cout << std::endl;
//     }
//     std::cout << std::endl;
// }

Gomoku::Gomoku() : _board(SIZE, std::vector<uint8_t>(SIZE)),
	_font("assets/fonts/ARIALBD.TTF"),
	_texture("assets/images/texture_board.jpg"),
	_sprite(_texture)
{
    _windowHeight = 600;
    _windowWidth = 800;
    _circleSize = 0.85 * 0.5 * _windowHeight / (SIZE + 2);
    _gridSize = _windowHeight / (SIZE + 2);
	_gridThickness = 0.2;

    _turn = 1;
    _winner = 0;
    _ai = false;

    _window = sf::RenderWindow(sf::VideoMode({_windowWidth, _windowHeight}), "Gomoku");
    _window.setFramerateLimit(10);

	_solver = Solver();

	_captureStone = {0, 0};
	_winnerRecord = {0, 0};
}


Gomoku::~Gomoku(){

}

void Gomoku::_reset(){
    _turn = 1;
    _winner = 0;

	_board = std::vector<std::vector<uint8_t>>(SIZE, std::vector<uint8_t>(SIZE));

	_captureStone = {0, 0};
}

void Gomoku::useAI(bool ai){
	_ai = ai;
}

int Gomoku::_checkWinning(int player, unsigned int x, unsigned int y){
	if (_captureStone[0] >= 10) {return 1;} 
	else if (_captureStone[1] >= 10) {return 2;}
    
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
			if (y >= static_cast<int>(SIZE) || y < 0){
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
		if (checkDoubleFreeThree(x, y))
		{
			std::cout << "Forbidden move: double three is illegal" << std::endl;
			return _board;
		}
		_board[x][y] = _turn;
		capture(x, y);
		std::cout << "Updated: " << x << " " << y << " to " << _turn << std::endl;
		_winner = _checkWinning(_turn, x, y);
		if (_winner != 0){
			return _board;
		}

		_turn = _turn == 1 ? 2 : 1;
		if (_turn == 2 && _ai) {
			Position pos1 = _gomokuSolver();
			x = pos1.x;
			y = pos1.y;
			_board[x][y] = _turn;
			capture(x, y);
			_winner = _checkWinning(_turn, x, y);
			_turn = 1;
		}
	}
	return _board;
}

void Gomoku::_drawGridLine(const sf::Vector2f& a, const sf::Vector2f& b, float thickness, const sf::Color& color){
	sf::Vector2f d = b - a;
	float len = std::sqrt(d.x * d.x + d.y * d.y);
	float ang = std::atan2(d.y, d.x) * 180.f / 3.14159265f;

	sf::RectangleShape r({len, thickness});
	r.setOrigin({0.0f, thickness / 2.f});
	r.setPosition(a);
	r.setRotation(sf::degrees(ang));
	r.setFillColor(color);
	_window.draw(r);
}

void Gomoku::_drawGrid(){

    for (size_t i = 0; i < SIZE; i++){
		_drawGridLine({_gridSize * (i + 1.5f), _gridSize * 1.5f}, 
					  {_gridSize * (i + 1.5f), _gridSize * (SIZE + 0.5f)}, 2.f, sf::Color(100, 65, 30));
	}
	for (size_t i = 0; i < SIZE; i++){
		_drawGridLine({_gridSize * 1.5f, _gridSize * (i + 1.5f)}, 
					  {_gridSize * (SIZE + 0.5f), _gridSize * (i + 1.5f)}, 2.f, sf::Color(100, 65, 30));
	}
}



void Gomoku::_drawBoard(){
    _drawGrid();

	for (size_t i = 0; i < _board.size(); i++) {
		for (size_t j = 0; j < _board[i].size(); j++){
			if (_board[i][j] == 0){
				continue;
			}
			if (_board[i][j] == 1){	
				this->_drawCircle(_gridSize * (i + 1) + 1.f, _gridSize * (j + 1) + 1.f, sf::Color(250, 250, 250));
			} else if (_board[i][j] == 2) {
				this->_drawCircle(_gridSize * (i + 1) + 1.f, _gridSize * (j + 1) + 1.f, sf::Color(70, 70, 70));
			}
		}
	}
}


void Gomoku::_drawText(const std::string& str, int size, float rel_x, float rel_y, const sf::Color& color){
	sf::Text text = sf::Text(_font, str, size);

	text.setFillColor(color);
	text.move({static_cast<float>(_windowHeight + rel_x * (_windowWidth - _windowHeight)), 
				static_cast<float>(rel_y * _windowHeight)});
	_window.draw(text);
}

void Gomoku::_drawCircle(float x, float y, const sf::Color& color){
	sf::CircleShape shape(_circleSize);
	shape.setPosition({x, y});
	shape.setOutlineThickness(2.f);
	shape.setOutlineColor(sf::Color(20, 20, 20));	
	shape.setFillColor(color);
	_window.draw(shape);
}

void Gomoku::_drawUI(){

	float recMidX = _windowHeight + (_windowWidth - _windowHeight) * 0.4f;
	// _drawGridLine({recMidX, 0.25f * _windowHeight}, 
	// 			  {recMidX, 0.75f * _windowHeight}, (_windowWidth - _windowHeight) * 1.f, sf::Color(213, 157, 94));

	// Title
	_drawText("Gomoku", 40, 0.f, 0.1, sf::Color(0, 0, 0));

	// Capture
	_drawText(std::string("Capture stone\nWhite ") + std::to_string(_captureStone[0]) + std::string("    Black ") + std::to_string(_captureStone[1]), 15, 0.f, 0.5, sf::Color(0, 0, 0));
	
	// Winner
	_drawText(std::string("Score\nWhite ") + std::to_string(_winnerRecord[0]) + std::string("    Black ") + std::to_string(_winnerRecord[1]), 15, 0.f, 0.6, sf::Color(0, 0, 0));
	
	_drawCircle(recMidX - 2.f * _gridSize, 0.68f * _windowHeight, sf::Color(250, 250, 250));
	_drawCircle(recMidX + 0.f * _gridSize, 0.68f * _windowHeight, sf::Color(70, 70, 70));

	// Turn
	_drawText((_turn == 1 ? std::string("White") : std::string("Black")) + std::string("'s turn"), 15, 0.f, 0.3, sf::Color(0, 0, 0));
	
	// AI
	_drawText(std::string("AI ") + (_ai ? std::string("Enabled") : std::string("Disabled")), 15, 0.f, 0.4, sf::Color(0, 0, 0));

	// Notice
	_drawText("Press R to reset game\nPress A to enable AI", 15, 0.f, 0.8, sf::Color(0, 0, 0));
}


void Gomoku::_draw(){
	// Texture
	_window.draw(_sprite);

    _drawBoard();
	_drawUI();

	_window.display();
}

int Gomoku::_winningHandler(){
	if (_winner == 0){ return false; }
	
	_draw();
	std::string winningMessage = _winner == 1? std::string("White win!") : std::string("Black win!");
	_drawText(winningMessage, 20, 0.5, 0.5, sf::Color(0, 0, 0));
	std::cout << winningMessage << std::endl;
	_winnerRecord[_winner - 1] += 1;
	sf::sleep(sf::seconds(3));
	this->_reset();
	return true;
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

					if (px.x < _gridSize || px.y < _gridSize){
						continue;
					}
					
					unsigned int x = round((px.x - _gridSize * 1.5) / _gridSize);
					unsigned int y = round((px.y - _gridSize * 1.5) / _gridSize);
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
				}
			}
			if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()){
				if (keyPressed->scancode == sf::Keyboard::Scan::A){
					if (_ai) {_ai = false;}
					else {_ai = true;}
					std::cout << "AI is " << _ai << std::endl;
				}
			}
		}
		_window.clear(sf::Color(255, 229, 204));
		_draw();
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
