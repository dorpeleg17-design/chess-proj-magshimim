#pragma once
#include "Piece.h"
//class made by dor amilov
class Pown : public Piece
{
	public:
	bool _firstMove = true;

	Pown(char team);
	Pown(char team, const Point p);
	void setFirstMove(bool whatMove);
	virtual ~Pown();
	bool checkMove(const Point& p) const override;
};