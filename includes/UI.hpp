#ifndef UI_HPP
# define UI_HPP

# include <SFML/Graphics.hpp>
# include <vector>
# include <iostream>
# include <random>
# include <algorithm>
# include "Solver.hpp"
# include "Position.hpp"


class UI {
    private:
        sf::RenderWindow _window;

        unsigned int _windowHeight;
		unsigned int _windowWidth;
		float _circleSize;
		float _gridSize;
		float _gridThickness;

        sf::Font _font;
		sf::Texture _texture;
		sf::Sprite _sprite;

        void _drawGridLine(const sf::Vector2f& a, const sf::Vector2f& b, float thickness, const sf::Color& color);
		void _drawGrid();
		void _drawBoard(const std::vector<std::vector<uint8_t>>& board);
		void _drawUI(std::array<int, 2>& captureStone, std::array<int, 2>& winnerRecord, bool ai, int turn);
		
		

    public:
        static const uint8_t SIZE = 19;
        enum Cell
		{
			EMPTY = 0,
			BLACK = 1,
			WHITE = 2
		};
        UI();
        ~UI();

        sf::RenderWindow& getWindow();
        float getGridSize();
		void drawCircle(float x, float y, const sf::Color& color, const sf::Color& edgeColor);
        void drawText(const std::string& str, int size, float rel_x, float rel_y, const sf::Color& color);
		void draw(const std::vector<std::vector<uint8_t>>& board, std::array<int, 2>& captureStone, std::array<int, 2>& winnerRecord, bool ai, int turn, Position& suggPos);
};

#endif