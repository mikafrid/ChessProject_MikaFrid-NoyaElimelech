#include "Piece.h"
#include <cctype>

Piece::Piece(char sign) :
	_isWhite(std::isupper(static_cast<unsigned char>(sign)) != 0), _sign(sign), _hasMoved(false)
{
}

bool Piece::isWhite() const
{
	return _isWhite;
}

char Piece::getSign() const
{
	return _sign;
}

bool Piece::hasMoved() const
{
	return _hasMoved;
}

void Piece::setMoved()
{
	_hasMoved = true;
}

bool Piece::attacks(const Position& src, const Position& dst, const Board& board) const
{
	return checkMove(src, dst, board) != MoveType::ILLEGAL;
}
