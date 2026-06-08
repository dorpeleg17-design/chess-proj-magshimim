#pragma once
#include "Piece.h"
//class made by dor amilov
class Queen : public Piece
{
	public:
	Queen(char team);
	Queen(char team, const Point& p);
	virtual ~Queen();;
	bool checkMove(const Point& p) const override;
};