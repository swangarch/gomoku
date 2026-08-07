# include <SFML/Graphics.hpp>
# include <vector>
# include <iostream>


class Game {
	public:
		int getBoardSize(){
			return _boardSize;
		}

		int getWindowHeight(){
			return _windowHeight;
		}

		int getWindowWidth(){
			return _windowHeight;
		}

		int getCircleSize(){
			return _circleSize;
		}
	
	private:
		int _boardSize = 15;
		int _windowHeight = 600;
		int _windowWidth = 800;
		int _circleSize = 20;
};


std::vector< std::vector<short> > createBorad() {
	std::vector< std::vector<short> > board;

	for (size_t i = 0; i < 15; i++){
		std::vector<short> line;
		for (size_t j = 0; j < 15; j++){
			line.push_back(0);
		}
		board.push_back(line);
	}
	return board;
}

bool checkPlayerWinning(std::vector< std::vector<short> >& board, int player){

	for (size_t i = 0; i < board.size() - 5; i++) {
		for (size_t j = 0; j < board.size(); j++){
			if (board[i][j] == player && 
				board[i + 1][j] == player &&
				board[i + 2][j] == player &&
				board[i + 3][j] == player &&
				board[i + 4][j] == player
			) {
				return true;
			}
		}
	}
	for (size_t i = 0; i < board.size(); i++) {
		for (size_t j = 0; j < board.size() - 5; j++){
			if (board[i][j] == player && 
				board[i][j + 1] == player &&
				board[i][j + 2] == player &&
				board[i][j + 3] == player &&
				board[i][j + 4] == player
			) {
				return true;
			}
		}
	}
	for (size_t i = 0; i < board.size() - 5; i++) {
		for (size_t j = 0; j < board.size() - 5; j++){
			if (board[i][j] == player && 
				board[i + 1][j + 1] == player &&
				board[i + 2][j + 2] == player &&
				board[i + 3][j + 3] == player &&
				board[i + 4][j + 4] == player
			) {
				return true;
			}
		}
	}
	for (size_t i = 5; i < board.size(); i++) {
		for (size_t j = 0; j < board.size() - 5; j++){
			if (board[i][j] == player && 
				board[i - 1][j + 1] == player &&
				board[i - 2][j + 2] == player &&
				board[i - 3][j + 3] == player &&
				board[i - 4][j + 4] == player
			) {
				return true;
			}
		}
	}
	return false;
}


int checkWinning(std::vector< std::vector<short> >& board) {
	if (checkPlayerWinning(board, 1)){
		return 1;
	} else if (checkPlayerWinning(board, 2)){
		return 2;
	} else {
		return 0;
	}
}


std::vector< std::vector<short> > updateBorad(std::vector< std::vector<short> >& board, sf::Vector2i& px, int& turn, int& winner) {
	
	int x = round((px.x - 20.f) / 40.0f);
	int y = round((px.y - 20.f) / 40.0f);

	if (board[x][y] == 0){
		board[x][y] = turn;
		std::cout << "Updated: " << x << " " << y << " to " << turn << std::endl;
		if (turn == 1) {
			turn = 2;
		} else if (turn == 2){
			turn = 1;
		}
	}
	winner = checkWinning(board);

	return board;
}


void drawGrid(sf::RenderWindow& window) {

	for (size_t i = 0; i < 15; i++){
		sf::RectangleShape line({600.f, 2.f});
		line.setPosition({20.f * (i * 2 + 1), 0});
		line.setFillColor(sf::Color::Black);
		line.setOrigin({0.f, 0.f});
		line.rotate(sf::degrees(90));
		window.draw(line);
	}

	for (size_t i = 0; i < 15; i++){
		sf::RectangleShape line({600.f, 2.f});
		line.setFillColor(sf::Color::Black);
		line.setPosition({0, 20.f * (i * 2 + 1)});
		window.draw(line);
	}
}


void drawBorad(std::vector< std::vector<short> >& board, sf::RenderWindow& window) {

	drawGrid(window);

	float size = 16.f;
	float gridSize = 20.f;

	for (size_t i = 0; i < board.size(); i++) {
		for (size_t j = 0; j < board[i].size(); j++){
			if (board[i][j] == 0){
				continue;
			}
			sf::CircleShape shape(size);
			shape.setPosition({gridSize * 2 * i, gridSize * 2 * j});
			shape.setOutlineThickness(2.f);
			shape.setOutlineColor(sf::Color(20, 20, 20));
			if (board[i][j] == 1){	
				shape.setFillColor(sf::Color(250, 250, 250));
			} else if (board[i][j] == 2) {
				shape.setFillColor(sf::Color(70, 70, 70));
			}
			window.draw(shape);
		}
	}
}


int launchGame(){
	sf::RenderWindow window(sf::VideoMode({800, 600}), "Gomoku");

	std::vector< std::vector<short> > board = createBorad();

	int turn = 1;
	int winner = 0;

	while (window.isOpen()){
		while (const std::optional event = window.pollEvent()){
			if (event->is<sf::Event::Closed>())
				window.close();
			if (const auto* mb = event->getIf<sf::Event::MouseButtonPressed>())
			{
				if (mb->button == sf::Mouse::Button::Left){
					sf::Vector2i px = mb->position;
					board = updateBorad(board, px, turn, winner);
					drawBorad(board, window);
					if (winner == 1){
						std::cout << "White win!" << std::endl;
						sf::sleep(sf::seconds(1));
						window.close();
						return 0;
					} else if (winner == 2){
						std::cout << "Black win!" << std::endl;
						sf::sleep(sf::seconds(1));
						window.close();
						return 0;
					} 
				}
			}
		}
		window.clear(sf::Color(255, 229, 204));
		drawBorad(board, window);
		sf::sleep(sf::milliseconds(50)); // Hide
		window.display();
	}
	return 0;
}


int main(){
	return launchGame();
}