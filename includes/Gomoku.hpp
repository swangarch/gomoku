#ifndef GOMOKU_HPP
# define GOMOKU_HPP

# include <SFML/Graphics.hpp>
# include <vector>
# include <iostream>
# include <random>
# include "Solver.hpp"
# include "Position.hpp"


class Gomoku {
    public:
        Gomoku();
        ~Gomoku();

        int run();


    private:

        std::vector< std::vector<short> > _board;
        sf::RenderWindow _window;
        Solver _solver;

        int _boardSize;
		unsigned int _windowHeight;
		unsigned int _windowWidth;
	    float _circleSize;
        float _gridSize;

        int _turn;
	    int _winner;
	    bool _ai;

        std::vector< std::vector<short> > _createBorad();
        bool _checkPlayerWinning(int player);
        int _checkWinning();
        int _winningHandler();

        // int _randomGen();

        Position _gomokuSolver();
        std::vector< std::vector<short> > _updateBorad(int x, int y);

        void _drawGridLine(bool vertical, float pos);
        void _drawGrid();
        void _drawBorad();
};

#endif