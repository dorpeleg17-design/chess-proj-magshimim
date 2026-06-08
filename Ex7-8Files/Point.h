#pragma once
//class was made by dor amilov
class Point
{
private:
	int _x;
	int _y;

public:
	Point();
	Point(const int x, const int y);
	~Point();
	Point operator=(const Point& other);
	bool operator==(const Point& other) const;
	int getX() const;
	int getY() const;
	void setX(const int x);
	void setY(const int y);
};