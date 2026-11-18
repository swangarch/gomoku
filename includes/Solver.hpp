#ifndef SOLVER_HPP
#define SOLVER_HPP

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
#include "Position.hpp"
#include "Rules.hpp"

struct Pattern {
	int score = 0;
	int fours = 0;
	bool three = false;
	bool five = false;
};

class Solver {
	public:
		enum Cell { EMPTY = 0, BLACK = 1, WHITE = 2 };
		static constexpr int directions[4][2] = {{1, 0}, {0, 1}, {1, 1}, {1, -1}};
		static constexpr int power3[8] = {1, 3, 9, 27, 81, 243, 729, 2187};
		static constexpr unsigned int SIZE = Rules::SIZE;
		static constexpr unsigned int CELLS = SIZE * SIZE;
		static constexpr int CAPTURE_TO_WIN = Rules::CAPTURE_TO_WIN;
		static constexpr unsigned int MIN_DEPTH = 1;
		static constexpr unsigned int MAX_DEPTH = 10;
		static constexpr int WIN = 100000000;
		static constexpr int INF = 2000000000;
		static constexpr int FIVE = 1000000;
		static constexpr int FOURS = 120000;
		static constexpr int FOUR = 18000;
		static constexpr int THREE = 4000;
		static constexpr int FORCE = 1000000;
		static constexpr int CAPTURE = 500000;
		int _rootPlayer = 1;

		Solver();
		Position		solve(const Rules::Board& board, int turn, const std::array<int, 2>& captures);
		static uint64_t	mix(uint64_t x);
		static const std::array<Pattern, 6561>& patterns();
		void setTimeLimit(int milliseconds);
		void setNodeLimit(uint64_t nodes);
		unsigned int getLastDepth() const;
		unsigned long long getLastNodes() const;
		int getLastScore() const;
		std::string getLastPV() const;
		int _evaluate() const;
		Rules::Board _board;

	private:
		struct Features {
			int score = 0;
			int fours = 0;
			int threes = 0;
			int captured = 0;
			bool five = false;
			bool captureSetup = false;
			bool legal = false;
		};
		struct Move {
			int index;
			int score;
			bool forcing;
			bool capture = false;
		};
		struct MoveList {
			std::vector<Move> moves;
			bool forced = false;
			bool lost = false;
			bool won = false;
		};
		struct Undo {
			int index;
			int player;
			std::array<int, 16> captured{};
			int count = 0;
			std::array<int, 2> capturesBefore;
		};
		enum Bound : uint8_t { EXACT, LOWER, UPPER };
		struct TableEntry {
			uint64_t key = 0;
			int score = 0;
			int16_t move = -1;
			int8_t depth = -1;
			Bound bound = EXACT;
		};
		struct Line {
			std::vector<int> cells;
			std::array<int, 2> scores{};
			std::array<int, 2> fives{};
		};

		static constexpr int MAX_PLY = 64;
		static constexpr int MATE_THRESHOLD = WIN - MAX_PLY;
		static constexpr int TABLE_SIZE = 1 << 18;
		static constexpr int STEP = 10;
		mutable std::array<std::array<Features, CELLS>, 2> _featureCache{};
		mutable std::array<std::array<bool, CELLS>, 2> _featureDirty{};
		std::array<int, 2> _captures{};
		std::array<int, CELLS> _neighbors{};
		std::array<std::array<int, 4>, CELLS> _cellLines{};
		std::vector<Line> _lines;
		std::array<int, 2> _positionScore{};
		std::array<int, 2> _fives{};
		std::vector<Undo> _undo;
		std::vector<TableEntry> _table;
		std::array<std::array<int, CELLS>, 2> _history{};
		std::array<std::array<int, 2>, MAX_PLY> _killers{};
		std::chrono::steady_clock::time_point _start;
		uint64_t	_boardHash = 0;
		int			_stoneCount = 0;
		int			_timeLimitMs = 500;
		uint64_t	_nodeLimit = 0;
		bool		_aborted = false;
		uint64_t	_nodes = 0;
		unsigned int _lastDepth = 0;
		unsigned long long _lastNodes = 0;
		int			_lastScore = 0;
		std::string _lastPV;
		int			_iterationMove = -1;

		void	_load(const Rules::Board& board, int turn, const std::array<int, 2>& captures);
		void	_setCell(int index, int value);
		void	_refreshLines(const Undo& undo);
		void	_scoreLine(int line);
		bool	_play(int index, int player);
		void	_unplay();
		bool	_wins(int index, int player, const Features& features);
		bool	_hasImmediateWin(int player);
		int		_winner(int lastPlayer) const;
		int		_staticEval(int player) const;
		uint64_t _hash(int player) const;
		Features _features(int index, int player) const;
		MoveList _generateMoves(int player, int ply);
		int		_minmax(int depth, int ply, int alpha, int beta, int player);
		bool	_timeUp();
		void	_buildPV(int player, unsigned int depth);
};
#endif
