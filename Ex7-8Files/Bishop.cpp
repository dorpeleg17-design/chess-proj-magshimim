
#include "Bishop.h"

/**
 * Constructor
 * Initializes a bishop for the given team at no specific position.
 */
Bishop::Bishop(char team) : Piece('b', team)
{
}

/**
 * Constructor
 * Initializes a bishop for the given team at a specific position.
 */
Bishop::Bishop(char team, Point p) : Piece('b', p, team)
{
}

/**
 * Destructor
 * Resets bishop's attributes to default values.
 */
Bishop::~Bishop()
{
    this->_name = ' ';
    this->_point = Point(-1, -1);
    this->_team = ' ';
}

/**
 * Check if a move is valid for a bishop
 * A bishop moves diagonally: absolute x difference equals absolute y difference.
 *
 * @param p The destination point to move to.
 * @return true if the move is a valid diagonal move; false otherwise.
 */
bool Bishop::checkMove(const Point& p) const
{
    int xDifference = p.getX() - this->getPoint().getX();
    int yDifference = p.getY() - this->getPoint().getY();

    if (xDifference < 0)
        xDifference = -xDifference;
    if (yDifference < 0)
        yDifference = -yDifference;

    return yDifference == xDifference;
}
