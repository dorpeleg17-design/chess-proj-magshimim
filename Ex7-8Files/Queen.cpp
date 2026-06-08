
#include "Queen.h"

/**
 * Constructor
 * Initializes a white or black queen at default position (0,0).
 *
 * @param team The team of the queen ('w' or 'b').
 */
Queen::Queen(char team) : Piece('q', team)
{
}

/**
 * Validate a queen move.
 *
 * Queen moves horizontally, vertically, or diagonally.
 *
 * @param p Destination point.
 * @return True if the move is valid, false otherwise.
 */
bool Queen::checkMove(const Point& p) const
{
    // Horizontal or vertical movement
    if (p.getX() == this->_point.getX() || p.getY() == this->_point.getY())
    {
        return true;
    }

    // Diagonal movement
    int xDiffrence = p.getX() - this->getPoint().getX();
    int yDiffrence = p.getY() - this->getPoint().getY();

    if (xDiffrence < 0)
        xDiffrence = -xDiffrence;

    if (yDiffrence < 0)
        yDiffrence = -yDiffrence;

    return yDiffrence == xDiffrence;
}

/**
 * Constructor
 * Initializes a queen at a specific position.
 *
 * @param team The team of the queen ('w' or 'b').
 * @param p The starting point of the queen.
 */
Queen::Queen(char team, const Point& p) : Piece('q', p, team)
{
}

/**
 * Destructor
 * Resets queen data.
 */
Queen::~Queen()
{
    this->_name = ' ';
    this->_point = Point(-1, -1);
    this->_team = ' ';
}
