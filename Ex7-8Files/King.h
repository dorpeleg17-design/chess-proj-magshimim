
#include "Piece.h"
//class was made by dor peleg
class King : public Piece
{
    public:
    King(char team);
    ~King();
    King(char team, const Point p);
    bool checkMove(const Point& p) const override;
};