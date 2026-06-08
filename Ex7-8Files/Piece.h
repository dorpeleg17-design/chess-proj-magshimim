#pragma once
#include "Point.h"
#include <iostream>
//class was made by dor peleg and dor amilov
class Piece
{
protected:
	char _name;
	char _team;//w - white, b - black
	Point _point;

public:
	Piece(const char name, const char team);
	Piece(const char name, const int x, const int y, const char team);
	Piece(const char name, const Point p, const char team);
	virtual ~Piece();
	virtual bool checkMove(const Point& p) const = 0;
	
	void setPoint(const Point point);
	
	char getName()const;
	const Point& getPoint() const;
	char getTeam() const;

};
