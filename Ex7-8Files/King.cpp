
#include "King.h"

/**
 * Constructor
 * Initializes a king for the given team at no specific position.
 */
King::King(char team) : Piece('k', team)
{
}

/**
 * Constructor
 * Initializes a king for the given team at a specific position.
 */
King::King(char team, const Point p) : Piece('k', p, team)
{
}

/**
 * Destructor
 * Resets king's attributes to default values.
 */
King::~King()
{
    this->_name = ' ';
    this->_point = Point(-1, -1);
    this->_team = ' ';
}

/**
 * Check if a move is valid for a king
 * King moves one square in any direction (horizontal, vertical, diagonal).
 *
 * @param p The destination point to move to.
 * @return true if the move is valid; false otherwise.
 */
bool King::checkMove(const Point& p) const
{
    int kingX = this->_point.getX();
    int kingY = this->_point.getY();

    if ((p.getX() + 1 == kingX && p.getY() == kingY) || (p.getX() - 1 == kingX && p.getY() == kingY))
        return true;
    else if ((p.getY() + 1 == kingY && p.getX() == kingX) || (p.getY() - 1 == kingY && p.getX() == kingX))
        return true;
    else if ((p.getX() + 1 == kingX && p.getY() + 1 == kingY) || (p.getX() - 1 == kingX && p.getY() - 1 == kingY))
        return true;
    else if ((p.getX() + 1 == kingX && p.getY() - 1 == kingY) || (p.getX() - 1 == kingX && p.getY() + 1 == kingY))
        return true;

    return false;
}
