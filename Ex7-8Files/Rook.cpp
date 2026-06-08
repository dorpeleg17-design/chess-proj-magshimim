

#include "Rook.h"

// Class made by Dor Peleg

/**
 * Validate a rook move.
 *
 * Rooks move horizontally or vertically any number of squares.
 *
 * @param p Destination point.
 * @return True if the move is valid, false otherwise.
 */
bool Rook::checkMove(const Point& p) const
{
    if (p.getX() == this->_point.getX() || p.getY() == this->_point.getY())
    {
        return true;
    }
    return false;
}

/**
 * Constructor
 * Initializes a rook at default position (0,0) for the given team.
 *
 * @param team The team of the rook ('w' or 'b').
 */
Rook::Rook(char team) : Piece('r', team)
{
}

/**
 * Constructor
 * Initializes a rook at a specific position.
 *
 * @param team The team of the rook ('w' or 'b').
 * @param p The starting point of the rook.
 */
Rook::Rook(char team, Point p) : Piece('r', p, team)
{
}

/**
 * Destructor
 * Resets rook data.
 */
Rook::~Rook()
{
    this->_name = ' ';
    this->_point = Point(-1, -1);
    this->_team = ' ';
}
