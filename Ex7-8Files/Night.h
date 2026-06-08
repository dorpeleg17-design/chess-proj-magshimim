#pragma once
#include "Piece.h"
//class was made by dor amilov
class Night : public Piece
{
	public:
	Night(char team);
	Night(char team, Point startPoint);
	virtual ~Night();
	bool checkMove(const Point& p) const override;
};
