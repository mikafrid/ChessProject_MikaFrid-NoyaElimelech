#pragma once
#include "MoveType.h"
#include "Position.h"

class Board;

class Piece
{
public:
	Piece(char sign);
	virtual ~Piece() = default;

	bool isWhite() const;
	char getSign() const;
	bool hasMoved() const;
	void setMoved();

	virtual MoveType checkMove(const Position& src, const Position& dst, const Board& board) const = 0;
	virtual bool attacks(const Position& src, const Position& dst, const Board& board) const;

private:
	bool _isWhite;
	char _sign;
	bool _hasMoved;
};
