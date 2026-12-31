#pragma once
#include "Piece.h"

class King : public Piece
{
public:
	King(char sign);

	MoveType checkMove(const Position& src, const Position& dst, const Board& board) const override;
};
