
#include "Point.h"

/**
 * Default constructor
 * Initializes the point to (0, 0).
 */
Point::Point() 
{
    this->_x = 0;
    this->_y = 0;
}

/**
 * Constructor
 * Initializes the point with given x and y coordinates.
 *
 * @param x The x-coordinate.
 * @param y The y-coordinate.
 */
Point::Point(const int x, const int y)
{
    this->_x = x;
    this->_y = y;
}

/**
 * Assignment operator
 * Copies the coordinates from another point.
 *
 * @param other The point to copy from.
 * @return Reference to this point after assignment.
 */
Point Point::operator=(const Point& other)
{
    this->setX(other.getX());
    this->setY(other.getY());
    return *this;
}

/**
 * Equality operator
 * Checks if two points have the same coordinates.
 *
 * @param other The point to compare with.
 * @return True if coordinates are equal, false otherwise.
 */
bool Point::operator==(const Point& other) const
{
    return (this->_x == other.getX() && this->_y == other.getY());
}

/**
 * Get the x-coordinate.
 *
 * @return The x-coordinate of the point.
 */
int Point::getX() const
{
    return this->_x;
}

/**
 * Get the y-coordinate.
 *
 * @return The y-coordinate of the point.
 */
int Point::getY() const
{
    return this->_y;
}

/**
 * Set the x-coordinate.
 *
 * @param x The new x-coordinate.
 */
void Point::setX(const int x)
{
    this->_x = x;
}

/**
 * Set the y-coordinate.
 *
 * @param y The new y-coordinate.
 */
void Point::setY(const int y)
{
    this->_y = y;
}

/**
 * Destructor
 * Resets the point to (0, 0).
 */
Point::~Point()
{
    this->_x = 0;
    this->_y = 0;
}
