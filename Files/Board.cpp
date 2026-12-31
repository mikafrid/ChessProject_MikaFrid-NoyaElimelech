#include "Board.h"
#include <algorithm>
#include <stdexcept>
#include "Piece.h"
#include "King.h"
#include "Rook.h"

Board::Board(const std::string& startBoard) : _squares{}
{
	const int size = Position::BOARD_SIZE;

	// validate everything before allocating, so a bad string cannot leak memory
	if (startBoard.length() != size * size)
	{
		throw std::invalid_argument("board string must have 64 characters");
	}
	if (startBoard.find_first_not_of("KkRr#") != std::string::npos)
	{
		throw std::invalid_argument("only kings and rooks are supported in part 1");
	}
	if (std::count(startBoard.begin(), startBoard.end(), 'K') != 1 ||
		std::count(startBoard.begin(), startBoard.end(), 'k') != 1)
	{
		throw std::invalid_argument("each side needs exactly one king");
	}

	for (int row = 0; row < size; row++)
	{
		for (int col = 0; col < size; col++)
		{
			_squares[row][col] = createPiece(startBoard[row * size + col]);
		}
	}
}

Board::~Board()
{
	for (int row = 0; row < Position::BOARD_SIZE; row++)
	{
		for (int col = 0; col < Position::BOARD_SIZE; col++)
		{
			delete _squares[row][col];
		}
	}
}

Piece* Board::createPiece(char sign)
{
	switch (sign)
	{
	case 'K':
	case 'k':
		return new King(sign);
	case 'R':
	case 'r':
		return new Rook(sign);
	default:
		return nullptr;
	}
}

Piece* Board::getPiece(const Position& position) const
{
	return _squares[position.getRow()][position.getCol()];
}

// src and dst must be on the same row, column or diagonal
bool Board::isPathClear(const Position& src, const Position& dst) const
{
	int rowStep = (dst.getRow() > src.getRow()) - (dst.getRow() < src.getRow());
	int colStep = (dst.getCol() > src.getCol()) - (dst.getCol() < src.getCol());
	int row = src.getRow() + rowStep;
	int col = src.getCol() + colStep;

	while (!(Position(row, col) == dst))
	{
		if (_squares[row][col] != nullptr)
		{
			return false;
		}
		row += rowStep;
		col += colStep;
	}
	return true;
}

bool Board::isSquareAttacked(const Position& pos, bool byWhite) const
{
	for (int row = 0; row < Position::BOARD_SIZE; row++)
	{
		for (int col = 0; col < Position::BOARD_SIZE; col++)
		{
			const Piece* piece = _squares[row][col];
			if (piece != nullptr && piece->isWhite() == byWhite &&
				piece->attacks(Position(row, col), pos, *this))
			{
				return true;
			}
		}
	}
	return false;
}

Position Board::findKing(bool isWhite) const
{
	char king = isWhite ? 'K' : 'k';

	for (int row = 0; row < Position::BOARD_SIZE; row++)
	{
		for (int col = 0; col < Position::BOARD_SIZE; col++)
		{
			if (_squares[row][col] != nullptr && _squares[row][col]->getSign() == king)
			{
				return Position(row, col);
			}
		}
	}
	throw std::logic_error("king is missing");
}

bool Board::isInCheck(bool isWhite) const
{
	return isSquareAttacked(findKing(isWhite), !isWhite);
}

bool Board::leavesKingInCheck(const Position& src, const Position& dst, MoveType)
{
	Piece*& from = _squares[src.getRow()][src.getCol()];
	Piece*& to = _squares[dst.getRow()][dst.getCol()];
	Piece* mover = from;
	Piece* captured = to;

	// try the move, check, and undo it
	to = mover;
	from = nullptr;
	bool inCheck = isInCheck(mover->isWhite());
	from = mover;
	to = captured;

	return inCheck;
}

void Board::movePiece(const Position& src, const Position& dst, MoveType)
{
	Piece*& from = _squares[src.getRow()][src.getCol()];
	Piece*& to = _squares[dst.getRow()][dst.getCol()];

	delete to;
	to = from;
	from = nullptr;
	to->setMoved();
}

std::string Board::toString() const
{
	std::string result;

	for (int row = 0; row < Position::BOARD_SIZE; row++)
	{
		for (int col = 0; col < Position::BOARD_SIZE; col++)
		{
			const Piece* piece = _squares[row][col];
			result += piece != nullptr ? piece->getSign() : EMPTY;
		}
	}
	return result;
}
