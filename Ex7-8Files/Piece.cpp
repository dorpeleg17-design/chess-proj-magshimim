
#include "Piece.h"

/**
 * Constructor
 * Initializes a piece with a given name and team at default position (0,0).
 */
Piece::Piece(const char name, const char team)
{
    this->_team = team;
    this->_name = name;
    this->_point = Point();
}

/**
 * Constructor
 * Initializes a piece with a given name, team, and specific coordinates.
 */
Piece::Piece(const char name, const int x, const int y, const char team)
{
    this->_team = team;
    this->_name = name;
    this->_point = Point(x, y);
}

/**
 * Constructor
 * Initializes a piece with a given name, team, and Point object.
 */
Piece::Piece(const char name, const Point p, const char team)
{
    this->_team = team;
    this->_name = name;
    this->_point = p;
}

/**
 * Set the piece's position on the board.
 *
 * @param point The new position to set.
 */
void Piece::setPoint(const Point point)
{
    this->_point = point;
}

/**
 * Get the piece's name (character representing the type).
 *
 * @return The piece's name.
 */
char Piece::getName() const
{
    return this->_name;
}

/**
 * Get the piece's current position.
 *
 * @return A const reference to the Point representing the piece's position.
 */
const Point& Piece::getPoint() const
{
    return this->_point;
}

/**
 * Get the team of the piece ('w' for white, 'b' for black).
 *
 * @return The team character.
 */
char Piece::getTeam() const
{
    return this->_team;
}

/**
 * Destructor
 * Resets the piece's attributes to default values.
 */
Piece::~Piece()
{
    this->_name = ' ';
    this->_point = Point(0, 0);
    this->_team = ' ';
}
