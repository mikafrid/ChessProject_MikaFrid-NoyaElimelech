#pragma once
#include <string>

class Position
{
public:
	static const int BOARD_SIZE = 8;

	Position(int row, int col);

	static Position fromString(const std::string& str);
	bool isOnBoard() const;
	int getRow() const;
	int getCol() const;
	bool operator==(const Position& other) const;

private:
	int _row;
	int _col;
};
