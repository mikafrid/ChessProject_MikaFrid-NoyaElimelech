#include "King.h"
#include <cstdlib>

King::King(char sign) : Piece(sign)
{
}

MoveType King::checkMove(const Position& src, const Position& dst, const Board&) const
{
	int rowDistance = std::abs(dst.getRow() - src.getRow());
	int colDistance = std::abs(dst.getCol() - src.getCol());

	if (rowDistance > 1 || colDistance > 1 || src == dst)
	{
		return MoveType::ILLEGAL;
	}
	return MoveType::NORMAL;
}
