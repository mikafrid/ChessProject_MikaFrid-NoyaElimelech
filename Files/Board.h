#pragma once
#include <string>
#include "MoveType.h"
#include "Position.h"

class Piece;

class Board
{
public:
	Board(const std::string& startBoard);
	~Board();
	Board(const Board& other) = delete;
	Board& operator=(const Board& other) = delete;

	Piece* getPiece(const Position& position) const;
	bool isPathClear(const Position& src, const Position& dst) const;
	bool isSquareAttacked(const Position& pos, bool byWhite) const;
	bool isInCheck(bool isWhite) const;
	bool leavesKingInCheck(const Position& src, const Position& dst, MoveType type);
	void movePiece(const Position& src, const Position& dst, MoveType type);
	std::string toString() const;

private:
	static const char EMPTY = '#';

	Piece* _squares[Position::BOARD_SIZE][Position::BOARD_SIZE];

	Position findKing(bool isWhite) const;
	static Piece* createPiece(char sign);
};
