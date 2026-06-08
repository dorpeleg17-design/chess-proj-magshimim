#pragma once
#include "Piece.h"

class Rook : public Piece
{
    public:
    Rook(char team);
    Rook(char team, Point p);
    virtual ~Rook();
    bool checkMove(const Point& p) const override;
};