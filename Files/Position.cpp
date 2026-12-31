#include "Position.h"

Position::Position(int row, int col) : _row(row), _col(col)
{
}

Position Position::fromString(const std::string& str)
{
	if (str.length() != 2)
	{
		return Position(-1, -1);
	}
	// row 0 of the board is rank 8
	return Position('8' - str[1], str[0] - 'a');
}

bool Position::isOnBoard() const
{
	return _row >= 0 && _row < BOARD_SIZE && _col >= 0 && _col < BOARD_SIZE;
}

int Position::getRow() const
{
	return _row;
}

int Position::getCol() const
{
	return _col;
}

bool Position::operator==(const Position& other) const
{
	return _row == other._row && _col == other._col;
}
