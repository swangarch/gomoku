#ifndef SOLVER_HPP
# define SOLVER_HPP

# include <vector>
# include <random>
# include "Position.hpp"


class Solver{
    private:
        int _randomGen(unsigned int boardSize);

    public:
        Solver();
        ~Solver();
        Position solve(std::vector< std::vector<short> >& board);
};

#endif