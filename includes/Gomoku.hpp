#ifndef GOMOKU_HPP
# define GOMOKU_HPP

# include <SFML/Graphics.hpp>
# include <vector>
# include <iostream>
# include <random>
# include <algorithm>
# include "Solver.hpp"
# include "Position.hpp"


class Gomoku {
	public:
		static const uint8_t SIZE = 19;
		enum Cell
		{
			EMPTY = 0,
			BLACK = 1,
			WHITE = 2
		};

		Gomoku();
		~Gomoku();

		int run();
		void useAI(bool ai);


	private:
		std::vector<std::vector<uint8_t>> _board;
		sf::RenderWindow _window;
		Solver _solver;

		unsigned int _windowHeight;
		unsigned int _windowWidth;
		float _circleSize;
		float _gridSize;
		float _gridThickness; 

		int _turn;
		int _winner;
		bool _ai;

		sf::Font _font;
		sf::Texture _texture;
		sf::Sprite _sprite;

		std::array<int, 2> _captureStone = {0, 0};
		std::array<int, 2> _winnerRecord = {0, 0};

		int _checkWinning(int player, unsigned int lastX, unsigned int lastY);
		int _checkAlignmentWinning(int player, unsigned int lastX, unsigned int lastY);
		int _winningHandler();

		bool capture(int x, int y);
		bool isOnBoard(int x, int y) const;

		Position _gomokuSolver();
		std::vector< std::vector<uint8_t> > _updateBorad(int x, int y);
		bool checkDoubleFreeThree(int lastX, int lastY) const;

		void _reset();

		// void _drawGridLine(bool vertical, float pos);
		void _drawGridLine(const sf::Vector2f& a, const sf::Vector2f& b, float thickness, const sf::Color& color);
		void _drawGrid();
		void _drawBoard();
		void _drawUI();
		void _drawCircle(float x, float y, const sf::Color& color);
		void _drawText(const std::string& str, int size, float rel_x, float rel_y, const sf::Color& color);
		void _draw();
};

#endif
