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
        Gomoku();
        ~Gomoku();

        int run();
        void useAI(bool ai);


    private:
        std::vector< std::vector<short> > _board;
        sf::RenderWindow _window;
        Solver _solver;

        unsigned int _boardSize;
		unsigned int _windowHeight;
		unsigned int _windowWidth;
	    float _circleSize;
        float _gridSize;

        int _turn;
	    int _winner;
	    bool _ai;

        std::array<int, 2> _captureStone = {0, 0};

        std::vector< std::vector<short> > _createBorad();
        int _checkPlayerWinning(int player, unsigned int lastX, unsigned int lastY);
        int _checkWinning(int player, unsigned int lastX, unsigned int lastY);
        int _winningHandler();

        bool capture(int x, int y);

        Position _gomokuSolver();
        std::vector< std::vector<short> > _updateBorad(int x, int y);

        void _drawGridLine(bool vertical, float pos);
        void _drawGrid();
        void _drawBorad();
};

#endif