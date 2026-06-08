
#include "Night.h"

/**
 * Constructor
 * Initializes a knight for the given team at no specific position.
 */
Night::Night(char team) : Piece('n', team)
{
}

/**
 * Constructor
 * Initializes a knight for the given team at a specific position.
 */
Night::Night(char team, Point startPoint) : Piece('n', startPoint, team)
{
}

/**
 * Destructor
 * Resets knight's attributes to default values.
 */
Night::~Night()
{
    this->_name = ' ';
    this->_point = Point(-1, -1);
    this->_team = ' ';
}

/**
 * Check if a move is valid for a knight
 * Knight moves in an L-shape: 2 squares in one direction and 1 square perpendicular.
 *
 * @param p The destination point to move to.
 * @return true if the move is valid; false otherwise.
 */
bool Night::checkMove(const Point& p) const
{
    int nightX = this->_point.getX();
    int nightY = this->_point.getY();
    int pX = p.getX();
    int pY = p.getY();

    if (nightX == pX + 1 && nightY == pY + 2) return true;
    if (nightX == pX - 1 && nightY == pY + 2) return true;
    if (nightX == pX + 1 && nightY == pY - 2) return true;
    if (nightX == pX - 1 && nightY == pY - 2) return true;
    if (nightX == pX + 2 && nightY == pY + 1) return true;
    if (nightX == pX - 2 && nightY == pY + 1) return true;
    if (nightX == pX + 2 && nightY == pY - 1) return true;
    if (nightX == pX - 2 && nightY == pY - 1) return true;

    return false;
}
