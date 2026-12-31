#pragma once

enum class MoveCode
{
	VALID = 0,
	VALID_CHECK = 1,
	NOT_YOUR_PIECE = 2,
	OWN_PIECE_AT_DST = 3,
	SELF_CHECK = 4,
	BAD_INDEX = 5,
	ILLEGAL_MOVE = 6,
	SAME_SQUARE = 7,
	CHECKMATE = 8
};
