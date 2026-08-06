# include <SFML/Graphics.hpp>
# include <vector>
# include <iostream>


std::vector< std::vector<short> > createBorad() {
	std::vector< std::vector<short> > board;

	for (size_t i = 0; i < 15; i++){
		std::vector<short> line;
		for (size_t j = 0; j < 15; j++){
			short value;
			if (i * j % 3 == 1){
				value = 1;
			} else if (i * j % 3 == 2){
				value = 2;
			} else {
				value = 0;
			}
			std::cout << value << " ";
			line.push_back(value);
		}
		board.push_back(line);
		std::cout << std::endl;
	}
	return board;
}


void showBorad(std::vector< std::vector<short> >& board, sf::RenderWindow& window) {
	for (auto& line : board) {
		for (auto cell : line){
			if (cell == 1){
				sf::CircleShape shape(5.f);
				shape.setFillColor(sf::Color::White);
			} else if (cell == 2) {
				sf::CircleShape shape(5.f);
				shape.setFillColor(sf::Color::Black);
			}
			window.draw(shape);
		}
	}
}


// int main(){
// 	std::vector< std::vector<short> > board = createBorad();


// 	return 0;
// }

// std::vector< std::vector<sf::CircleShape> > createBorad() {
// 	std::vector< std::vector<sf::CircleShape> > board;

// 	for (size_t i = 0; i < 15; i++){
// 		std::vector<sf::CircleShape> line;
// 		for (size_t j = 0; j < 15; j++){

// 			sf::CircleShape shape(5.f);
// 			shape.setFillColor(sf::Color::Green);

// 			line.push_back(shape);
// 		}
// 		board.push_back(line);
// 	}
// 	return board
// }


int main(){
	sf::RenderWindow window(sf::VideoMode({800, 600}), "My window");


	while (window.isOpen()){
		while (const std::optional event = window.pollEvent()){
			if (event->is<sf::Event::Closed>())
				window.close();
		}

		window.clear(sf::Color::Yellow);

		std::vector< std::vector<short> > board = createBorad();
		showBorad(board, window);

		sf::sleep(sf::seconds(1));
		window.display();
	}
}