
#include "Pown.h"

/**
 * Constructor
 * Initializes a white or black pawn at default position (0,0).
 *
 * @param team The team of the pawn ('w' or 'b').
 */
Pown::Pown(char team) : Piece('p', team)
{
}

/**
 * Constructor
 * Initializes a pawn at a specific position.
 *
 * @param team The team of the pawn ('w' or 'b').
 * @param p The starting point of the pawn.
 */
Pown::Pown(char team, const Point p) : Piece('p', p, team)
{
}

/**
 * Set whether this is the pawn's first move.
 *
 * @param whatMove True if this is the first move, false otherwise.
 */
void Pown::setFirstMove(bool whatMove)
{
    this->_firstMove = whatMove;
}

/**
 * Validate a pawn move.
 *
 * White pawns move upward (decreasing Y), black pawns move downward (increasing Y).
 * Supports single-step forward, double-step on first move, and diagonal captures.
 *
 * @param p Destination point.
 * @return True if the move is valid, false otherwise.
 */
bool Pown::checkMove(const Point& p) const
{
    if (this->_team == 'w')
    {
        if (p.getX() == this->_point.getX() && ((p.getY() == this->_point.getY() - 1) || (p.getY() == this->_point.getY() - 2 && this->_firstMove == true)))
            return true;
        else if ((p.getX() == this->_point.getX() + 1 && p.getY() == this->_point.getY() - 1) || (p.getX() == this->_point.getX() - 1 && p.getY() == this->_point.getY() - 1))
            return true;
    }
    else
    {
        if (p.getX() == this->_point.getX() && (p.getY() == this->_point.getY() + 1 || (p.getY() == this->_point.getY() + 2 && this->_firstMove == true)))
            return true;
        else if ((p.getX() == this->_point.getX() + 1 && p.getY() == this->_point.getY() + 1) || (p.getX() == this->_point.getX() - 1 && p.getY() == this->_point.getY() + 1))
            return true;
    }
    return false;
}

/**
 * Destructor
 * Resets pawn data.
 */
Pown::~Pown()
{
    this->_name = ' ';
    this->_point = Point(-1, -1);
    this->_team = ' ';
}
