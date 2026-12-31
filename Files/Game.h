#pragma once
#include <string>
#include "Board.h"
#include "MoveCode.h"

class Game
{
public:
	Game(const std::string& startBoard, bool whiteStarts);

	std::string getStartString() const;
	MoveCode playTurn(const std::string& move);

private:
	Board _board;
	bool _isWhiteTurn;
};
