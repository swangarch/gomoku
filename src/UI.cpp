# include "UI.hpp"

UI::UI(): 
    _font("assets/fonts/ARIALBD.TTF"),
	_texture("assets/images/texture_board.jpg"),
	_sprite(_texture)
{
    _windowHeight = 600;
    _windowWidth = 800;
    _circleSize = 0.85 * 0.5 * _windowHeight / (SIZE + 2);
    _gridSize = _windowHeight / (SIZE + 2);
	_gridThickness = 0.2;

    _window = sf::RenderWindow(sf::VideoMode({_windowWidth, _windowHeight}), "Gomoku");
    _window.setFramerateLimit(10);
}

UI::~UI(){

}

sf::RenderWindow& UI::getWindow(){
    return this->_window;
}

float UI::getGridSize(){
    return this->_gridSize;
}

void UI::_drawGridLine(const sf::Vector2f& a, const sf::Vector2f& b, float thickness, const sf::Color& color){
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

void UI::_drawGrid(){
    for (size_t i = 0; i < SIZE; i++){
		_drawGridLine({_gridSize * (i + 1.5f), _gridSize * 1.5f}, 
					  {_gridSize * (i + 1.5f), _gridSize * (SIZE + 0.5f)}, 2.f, sf::Color(100, 65, 30));
	}
	for (size_t i = 0; i < SIZE; i++){
		_drawGridLine({_gridSize * 1.5f, _gridSize * (i + 1.5f)}, 
					  {_gridSize * (SIZE + 0.5f), _gridSize * (i + 1.5f)}, 2.f, sf::Color(100, 65, 30));
	}
}

void UI::_drawBoard(const  std::vector<std::vector<uint8_t>>& board){
    _drawGrid();

	for (size_t i = 0; i < board.size(); i++) {
		for (size_t j = 0; j < board[i].size(); j++){
			if (board[i][j] == 0){
				continue;
			}
			if (board[i][j] == 1){	
				this->drawCircle(_gridSize * (i + 1) + 1.f, _gridSize * (j + 1) + 1.f, sf::Color(250, 250, 250), sf::Color(20, 20, 20));
			} else if (board[i][j] == 2) {
				this->drawCircle(_gridSize * (i + 1) + 1.f, _gridSize * (j + 1) + 1.f, sf::Color(70, 70, 70), sf::Color(20, 20, 20));
			}
		}
	}
}
		
void UI::_drawUI(std::array<int, 2>& captureStone, std::array<int, 2>& winnerRecord, bool ai, int turn){

	float recMidX = _windowHeight + (_windowWidth - _windowHeight) * 0.4f;

	// Title
	drawText("Gomoku", 40, 0.f, 0.1, sf::Color(0, 0, 0));

	// Capture
	drawText(std::string("Capture stone\nWhite ") + std::to_string(captureStone[0]) + std::string("    Black ") + std::to_string(captureStone[1]), 15, 0.f, 0.5, sf::Color(0, 0, 0));
	
	// Winner
	drawText(std::string("Score\nWhite ") + std::to_string(winnerRecord[0]) + std::string("    Black ") + std::to_string(winnerRecord[1]), 15, 0.f, 0.6, sf::Color(0, 0, 0));
	
	drawCircle(recMidX - 2.f * _gridSize, 0.68f * _windowHeight, sf::Color(250, 250, 250), sf::Color(20, 20, 20));
	drawCircle(recMidX + 0.f * _gridSize, 0.68f * _windowHeight, sf::Color(70, 70, 70), sf::Color(20, 20, 20));

    if (turn == 1) {
        drawCircle(recMidX - 2.f * _gridSize, 0.23f * _windowHeight, sf::Color(250, 250, 250), sf::Color(20, 20, 20));
    } else if (turn == 2) {
        drawCircle(recMidX - 2.f * _gridSize, 0.23f * _windowHeight, sf::Color(70, 70, 70), sf::Color(20, 20, 20));
    }
    
	// Turn
	drawText((turn == 1 ? std::string("White") : std::string("Black")) + std::string("'s turn"), 15, 0.f, 0.3, sf::Color(0, 0, 0));
	
	// AI
	drawText(std::string("AI ") + (ai ? std::string("Enabled") : std::string("Disabled")), 15, 0.f, 0.4, sf::Color(0, 0, 0));

	// Notice
	drawText("Press R to reset game\nPress A to enable AI\nPress S for suggestion", 15, 0.f, 0.8, sf::Color(0, 0, 0));
}


void UI::drawCircle(float x, float y, const sf::Color& color, const sf::Color& edgeColor){
    sf::CircleShape shape(_circleSize);
	shape.setPosition({x, y});
	shape.setOutlineThickness(2.f);
	shape.setOutlineColor(edgeColor);	
	shape.setFillColor(color);
	_window.draw(shape);
}
		
void UI::drawText(const std::string& str, int size, float rel_x, float rel_y, const sf::Color& color){
    sf::Text text = sf::Text(_font, str, size);

	text.setFillColor(color);
	text.move({static_cast<float>(_windowHeight + rel_x * (_windowWidth - _windowHeight)), 
				static_cast<float>(rel_y * _windowHeight)});
	_window.draw(text);
}
		
void UI::draw(const std::vector<std::vector<uint8_t>>& board,
        std::array<int, 2>& captureStone,
		std::array<int, 2>& winnerRecord,
        bool ai, int turn, Position& suggPos){
    // Texture
	_window.draw(_sprite);

    _drawBoard(board);
	_drawUI(captureStone, winnerRecord, ai, turn);

    // Draw suggestion
    if (!ai && suggPos.x >= 0){
        if (turn == 1){
            drawCircle(_gridSize * (suggPos.x + 1) + 1.f, _gridSize * (suggPos.y + 1) + 1.f, sf::Color(230, 230, 230), sf::Color(210, 210, 210));
        } else if (turn == 2){
            drawCircle(_gridSize * (suggPos.x + 1) + 1.f, _gridSize * (suggPos.y + 1) + 1.f, sf::Color(180, 180, 180), sf::Color(210, 210, 210));
        }
    }

	_window.display();
}
