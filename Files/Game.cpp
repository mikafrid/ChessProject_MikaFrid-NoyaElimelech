#include "Game.h"
#include "Piece.h"

Game::Game(const std::string& startBoard, bool whiteStarts) :
	_board(startBoard), _isWhiteTurn(whiteStarts)
{
}

std::string Game::getStartString() const
{
	return _board.toString() + (_isWhiteTurn ? '0' : '1');
}

MoveCode Game::playTurn(const std::string& move)
{
	if (move.length() != 4)
	{
		return MoveCode::BAD_INDEX;
	}

	Position src = Position::fromString(move.substr(0, 2));
	Position dst = Position::fromString(move.substr(2, 2));

	if (!src.isOnBoard() || !dst.isOnBoard())
	{
		return MoveCode::BAD_INDEX;
	}
	if (src == dst)
	{
		return MoveCode::SAME_SQUARE;
	}

	const Piece* piece = _board.getPiece(src);
	if (piece == nullptr || piece->isWhite() != _isWhiteTurn)
	{
		return MoveCode::NOT_YOUR_PIECE;
	}

	const Piece* target = _board.getPiece(dst);
	if (target != nullptr && target->isWhite() == _isWhiteTurn)
	{
		return MoveCode::OWN_PIECE_AT_DST;
	}

	MoveType type = piece->checkMove(src, dst, _board);
	if (type == MoveType::ILLEGAL)
	{
		return MoveCode::ILLEGAL_MOVE;
	}
	if (_board.leavesKingInCheck(src, dst, type))
	{
		return MoveCode::SELF_CHECK;
	}

	_board.movePiece(src, dst, type);
	_isWhiteTurn = !_isWhiteTurn;

	return _board.isInCheck(_isWhiteTurn) ? MoveCode::VALID_CHECK : MoveCode::VALID;
}
