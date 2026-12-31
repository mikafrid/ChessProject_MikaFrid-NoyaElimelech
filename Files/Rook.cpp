#include "Rook.h"
#include "Board.h"

Rook::Rook(char sign) : Piece(sign)
{
}

MoveType Rook::checkMove(const Position& src, const Position& dst, const Board& board) const
{
	bool sameRow = src.getRow() == dst.getRow();
	bool sameCol = src.getCol() == dst.getCol();

	// exactly one of them must be true
	if (sameRow == sameCol || !board.isPathClear(src, dst))
	{
		return MoveType::ILLEGAL;
	}
	return MoveType::NORMAL;
}
