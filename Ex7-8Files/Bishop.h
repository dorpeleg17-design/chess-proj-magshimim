
#pragma once
#include "Piece.h"
//class was made by dor peleg
class Bishop : public Piece
{
    public:
    Bishop(char team);
    Bishop(char team, Point p);
    virtual ~Bishop();
    bool checkMove(const Point& p) const override;
};