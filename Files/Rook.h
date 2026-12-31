#pragma once
#include "Piece.h"

class Rook : public Piece
{
public:
	Rook(char sign);

	MoveType checkMove(const Position& src, const Position& dst, const Board& board) const override;
};
