#include "Board.h"

Board::Board()
{
	this->_currTurn = 'w';
	//this->_board[3][0]
	
	for (int i = 0; i < 8; i++)//8 by 8 chessboard
	{
		for(int j = 0; j < 8; j++)
			this->_board[i][j] = nullptr;
	}
}

Board::~Board()
{
	for (int i = 0; i < 8; i++)//8 by 8 chessboard
	{
		for (int j = 0; j < 8; j++)
			this->_board[i][j] = nullptr;
	}
}

Piece* Board::getPieceByPoint(const Point& p) const
{
	if (!(this -> isVaildPoint(p)))
	{
		return nullptr;
	}
	return this->_board[p.getX()][p.getY()];
}

void Board::movePieceToPoint(const Point& point, Piece* piece)
{
	this->_board[piece->getPoint().getX()][piece->getPoint().getY()] = nullptr;
	this->_board[point.getX()][point.getY()] = piece;
	piece->setPoint(point);
}

bool Board::checkSourcePoint(const Point& point) const
{
	if (getPieceByPoint(point) == nullptr)
		return false;
	else if (getPieceByPoint(point)->getTeam() == this->_currTurn)
		return true;
	else
		return false;
}

bool Board::checkDestPoint(const Point& point) const
{
	if (getPieceByPoint(point) == nullptr)
		return true;
	
	if(getPieceByPoint(point)->getTeam() == this->_currTurn)
		return false;
	
	return true;
}

bool Board::checkPin(const Point& source, const Point& dest)
{
	Piece* oldDestPiece = getPieceByPoint(dest);
	Point currKingP = this -> getCurrKing();
	if (!(currKingP == source))
	{
		this->movePieceToPoint(dest, getPieceByPoint(source));
	}	
	else
	{
		this->movePieceToPoint(dest, getPieceByPoint(source));
		currKingP = dest;
	}
	
	this -> switchCurrTurn();
	if (this->checkcheck(currKingP))
	{
		this->movePieceToPoint(source, getPieceByPoint(dest));
		if (oldDestPiece != nullptr)
		{
			this->movePieceToPoint(dest, oldDestPiece);
		}
		this -> switchCurrTurn();
		return true;
	}
	this -> switchCurrTurn();
	return false;
}



bool Board::isVaildPoint(const Point& dest) const
{
	if (dest.getX() > 7 || dest.getY() > 7 || dest.getX() < 0 || dest.getY() < 0)
		return false;
	return true;
}

char Board::checkingAll(const Point& pointDst, Piece* piece)
{
	Point oppositeKingPoint = Point();
	this -> switchCurrTurn();
	oppositeKingPoint = getCurrKing();
	this -> switchCurrTurn();
	if (piece == nullptr || !checkSourcePoint(piece->getPoint()))
	{
		return '2';
	}	
	else if (piece->getPoint() == pointDst)
	{
		return '7';
	}	
	else if (!isVaildPoint(pointDst))
	{
		return '5';
	}
	else if (!checkDestPoint(pointDst))
	{
		return '3';
	}	
	else if (!(piece -> checkMove(pointDst)))
	{
		return '6';
	}
	else if (!checkDestPath(pointDst, piece))
	{
		return '6';
	}
	else if (!this->pownCheckOk(piece->getPoint(), pointDst))
	{
		return '6';
	}
	else if (checkPin(piece->getPoint(), pointDst))
	{
		return '4';
	}
	movePieceToPoint(pointDst, piece);
	
	if (checkcheck(oppositeKingPoint))
	{
		return '1';
	}
	
	return '0';
}
bool Board::checkDestPath(const Point& point, const Piece* piece) const
{
	const int X_DIRECTION = getDirection(piece -> getPoint().getX(), point.getX());
	const int Y_DIRECTION = getDirection(piece -> getPoint().getY(), point.getY());
	const int IS_BLOCKED = 2;
	const int ALSO_IS_BLOCKED = 1;
	bool isBlocked = false;
	if (piece -> getName() == 'k' || piece -> getName() == 'n')
	{
		return true;
	}
	
	this -> boardRunner(piece->getPoint(), X_DIRECTION, Y_DIRECTION, 0, &isBlocked, point);
	
	
	return !isBlocked;
}

bool Board::checkcheck(const Point& kingP) const //Does not check kings and horses.
{
	if (this->isPownAtac(kingP) == true)
		return true;
	else if (this -> isStraightAtac(kingP) == true)
		return true;
	else if (isDiagonalAttack(kingP) == true)
		return true;
	else if(isKnightAtac(kingP) == true)
		return true;
	else if (isKingAtac(kingP) == true)
		return true;
	return false;
}


bool Board::isPownAtac(const Point& kingP) const
{
	char kingColor = getPieceByPoint(kingP) -> getTeam();
	if (this->_currTurn == 'w')
	{
		if(((this->getPieceByPoint(Point(kingP.getX() + 1, kingP.getY() + 1)) != nullptr) && (this->getPieceByPoint(Point(kingP.getX() + 1, kingP.getY() + 1))->getName() == 'p') && (this->getPieceByPoint(Point(kingP.getX() + 1, kingP.getY() + 1)) -> getTeam() != kingColor)|| ((this->getPieceByPoint(Point(kingP.getX() - 1, kingP.getY() + 1)) != nullptr) && (this->getPieceByPoint(Point(kingP.getX() - 1, kingP.getY() + 1))->getName() == 'p')) && (this->getPieceByPoint(Point(kingP.getX() - 1, kingP.getY() + 1)) != nullptr) && (this->getPieceByPoint(Point(kingP.getX() - 1, kingP.getY() + 1)) -> getTeam() != kingColor)))
			return true;
	}
	else
	{
		if(((this->getPieceByPoint(Point(kingP.getX() + 1, kingP.getY() - 1)) != nullptr) && (this->getPieceByPoint(Point(kingP.getX() + 1, kingP.getY() - 1))->getName() == 'p') && (this->getPieceByPoint(Point(kingP.getX() + 1, kingP.getY() - 1))->getTeam() == _currTurn)) && (this->getPieceByPoint(Point(kingP.getX() + 1, kingP.getY() - 1)) -> getTeam() != kingColor)|| ((this->getPieceByPoint(Point(kingP.getX() - 1, kingP.getY() - 1)) != nullptr) && (this->getPieceByPoint(Point(kingP.getX() - 1, kingP.getY() - 1))->getName() == 'p') && (this->getPieceByPoint(Point(kingP.getX() - 1, kingP.getY() - 1))->getTeam() == _currTurn) && (this->getPieceByPoint(Point(kingP.getX() - 1, kingP.getY() - 1)) -> getTeam() != kingColor)))
			return true;
	}
	return false;
}

void Board::printBoard() const
{
	Piece* currPiece = nullptr;
	for (int i = 0; i < 8; i++)
	{
		for (int j = 0; j < 8; j++)
		{
			currPiece = getPieceByPoint(Point(j, i));
			if (currPiece == nullptr)
				std::cout << "# ";
			else
			{	
				if (currPiece  -> getTeam() == 'w')
					std::cout << char(currPiece ->getName() - 32)<< ' ';
				else
					std::cout << currPiece ->getName() << ' ';
				
			}
				
		}
		std::cout << '\n';
	}
}

char Board::getCurrTurn() const
{
	return this -> _currTurn;
}

void Board::setCurrTurn(const char newTurn)
{
	this -> _currTurn = newTurn;
}

bool Board::isKnightAtac(const Point &kingP) const
{
    int kingX = kingP.getX();
    int kingY = kingP.getY();

    if(getPieceByPoint( Point(kingX + 2,kingY + 1)) != nullptr   &&
        getPieceByPoint(Point(kingX + 2, kingY + 1))-> getName() == 'n'  &&
        getPieceByPoint(Point(kingX + 2,kingY + 1))->getTeam() == this->_currTurn )
        return true;

    else if(getPieceByPoint( Point(kingX - 2, kingY + 1)) != nullptr  &&
        getPieceByPoint (Point(kingX- 2, kingY + 1))-> getName() == 'n' &&
        getPieceByPoint(Point(kingX- 2, kingY + 1)) ->  getTeam() == this->_currTurn )
		return true;
    else if(getPieceByPoint(Point(kingX + 2, kingY - 1)) != nullptr &&
        getPieceByPoint(Point(kingX +2, kingY - 1))-> getName() ==  'n' &&
        getPieceByPoint( Point(kingX+ 2, kingY - 1)) -> getTeam() == this->_currTurn )
        return true;

    else if (getPieceByPoint(Point(kingX - 2, kingY - 1)) != nullptr &&
        getPieceByPoint( Point(kingX - 2, kingY - 1))-> getName()  == 'n' &&
        getPieceByPoint( Point(kingX - 2, kingY - 1)) -> getTeam() == this-> _currTurn)
        return true;

    else if (getPieceByPoint(Point(kingX + 1, kingY + 2)) != nullptr &&
        getPieceByPoint( Point(kingX + 1, kingY + 2)) -> getName() == 'n' &&
        getPieceByPoint( Point(kingX + 1, kingY + 2))-> getTeam() == this-> _currTurn )
        return true;

    else if (getPieceByPoint(Point(kingX - 1, kingY + 2)) != nullptr&&
        getPieceByPoint(Point(kingX - 1, kingY + 2)) -> getName() == 'n' &&
        getPieceByPoint(Point(kingX - 1, kingY + 2))-> getTeam() == this-> _currTurn)
        return true;

    else if(getPieceByPoint( Point(kingX + 1, kingY - 2)) != nullptr &&
        getPieceByPoint( Point(kingX + 1, kingY - 2)) -> getName() == 'n' &&
        getPieceByPoint(Point(kingX + 1, kingY - 2))-> getTeam() == this-> _currTurn)
        return true;

    else if(getPieceByPoint( Point(kingX - 1, kingY - 2)) != nullptr &&
        getPieceByPoint( Point(kingX - 1, kingY - 2) )-> getName() == 'n'  &&
        getPieceByPoint(Point(kingX - 1, kingY - 2))-> getTeam() == this-> _currTurn)
        return true;
    else
        return false;
}

bool Board::isStraightAtac(const Point &kingP) const // Returns true if there is a check!!
{
	if (boardRunner(kingP, 1, 0, 1, nullptr))
		return true;
	else if(boardRunner(kingP, -1, 0, 1, nullptr))
		return true;
	else if(boardRunner(kingP, 0, 1, 1, nullptr))
		return true;
	else if(boardRunner(kingP, 0, -1, 1, nullptr))
		return true;
	else
		return false;
}

int Board::isStraightAtacker(const Piece* p) const  //0 - No Piece, 1 - line is blocked, 2 - There is a check
{
	if (p == nullptr)
	{
		return 0;
	}
	else if ((p -> getName() == 'p' || p -> getName() == 'b' || p -> getName() == 'n') || (p -> getTeam() != _currTurn))
	{
		return 1;
	}
	else if ((p -> getName() == 'r' || p -> getName() == 'q') && (p -> getTeam() == _currTurn))
	{
		return 2;
	}
	return 0;
}

int Board::isDiagonalAttacker(const Piece* p) const //0 - No Piece, 1 - line is blocked, 2 - There is a check
{
	if (p == nullptr)
	{
		return 0;
	}
	else if ((p -> getName() == 'p' || p -> getName() == 'r' || p -> getName() == 'n') || (p -> getTeam() != _currTurn))
	{
		return 1;
	}
	else if ((p -> getName() == 'b' || p -> getName() == 'q') && (p -> getTeam() == _currTurn))
	{
		return 2;
	}
	return 0;
}

bool Board::isDiagonalAttack(const Point& kingP) const //Returns true if there is a check!!
{

	if (boardRunner(kingP, 1, 1, 0, nullptr))
		return true;
	else if (boardRunner(kingP, -1, -1, 0, nullptr))
		return true;
	else if (boardRunner(kingP, 1, -1, 0, nullptr))
		return true;
	else if (boardRunner(kingP, -1, 1, 0, nullptr))
		return true;

	return false;
}



const Point Board::getCurrKing() const
{
	for (int i = 0; i <= 8; i++)
	{
		if(i == 7)
		{
			int bulbus = 0;
		}
		for(int j = 0; j< 8; j++)
		{ 
			if ((this->getPieceByPoint(Point(i, j))) && (this->getPieceByPoint(Point(i, j))->getName() == 'k' && this->getPieceByPoint(Point(i, j))->getTeam() == this->_currTurn))
				return Point(i, j);

		}
		
	}
	return Point(-1, -1);
}

bool Board::pownCheckOk(const Point pownP, const Point& pointDst) const//if ok set Pown move false
{
	if (this->getPieceByPoint(pownP)->getName() != 'p')
		return true;
	if(this->_currTurn == 'w')
	{

		if (pownP.getX() == pointDst.getX() && pownP.getY() == pointDst.getY() + 1 && (this->getPieceByPoint(pointDst) == nullptr))
			return true;
		else if (pownP.getX() == pointDst.getX() && pownP.getY() == pointDst.getY() + 2 && this->getPieceByPoint(pointDst) == nullptr)
			return true;
		else if (pownP.getX() != pointDst.getX() && (this->getPieceByPoint(pointDst) != nullptr))
			return true;
	 }
	else
	{
		if (pownP.getX() == pointDst.getX() && pownP.getY() == pointDst.getY() - 1 && (this->getPieceByPoint(pointDst) == nullptr))
			return true;
		else if (pownP.getX() == pointDst.getX() && pownP.getY() == pointDst.getY() - 2 && (this->getPieceByPoint(pointDst) == nullptr))
			return true;
		else if (pownP.getX() != pointDst.getX() && (this->getPieceByPoint(pointDst) != nullptr))
			return true;
	}
	return false;
}




bool Board::isKingAtac(const Point& kingP) const
{
	int kingX = kingP.getX();
    int kingY = kingP.getY();

    if (getPieceByPoint(Point(kingX + 1, kingY)) != nullptr && getPieceByPoint(Point(kingX + 1, kingY)) -> getName() == 'k' && getPieceByPoint(Point(kingX + 1, kingY)) -> getTeam() != _currTurn)
    {
        return true;
    }
    else if (getPieceByPoint(Point(kingX - 1, kingY)) != nullptr && getPieceByPoint(Point(kingX - 1, kingY)) -> getName() == 'k' && getPieceByPoint(Point(kingX + 1, kingY)) -> getTeam() != _currTurn)
    {
        return true;
    }
    else if(getPieceByPoint(Point(kingX + 1, kingY + 1)) != nullptr && getPieceByPoint(Point(kingX + 1, kingY + 1)) -> getName() == 'k' && getPieceByPoint(Point(kingX + 1, kingY)) -> getTeam() != _currTurn)
    {
        return true;
    }
    else if(getPieceByPoint(Point(kingX + 1, kingY - 1)) != nullptr && getPieceByPoint(Point(kingX + 1, kingY - 1)) -> getName() == 'k' && getPieceByPoint(Point(kingX + 1, kingY)) -> getTeam() != _currTurn)
    {
        return true;
    }
	else if (getPieceByPoint(Point(kingX, kingY - 1)) != nullptr && getPieceByPoint(Point(kingX, kingY - 1)) -> getName() == 'k' && getPieceByPoint(Point(kingX + 1, kingY)) -> getTeam() != _currTurn)
	{
		return true;
	}
	else if (getPieceByPoint(Point(kingX, kingY + 1)) != nullptr && getPieceByPoint(Point(kingX, kingY + 1)) -> getName() == 'k' && getPieceByPoint(Point(kingX + 1, kingY)) -> getTeam() != _currTurn)
	{
		return true;
	}
	else if (getPieceByPoint(Point(kingX - 1, kingY - 1)) != nullptr && getPieceByPoint(Point(kingX - 1, kingY - 1)) -> getName() == 'k' && getPieceByPoint(Point(kingX + 1, kingY)) -> getTeam() != _currTurn)
	{
		return true;
	}
	else if (getPieceByPoint(Point(kingX - 1, kingY + 1)) != nullptr && getPieceByPoint(Point(kingX - 1, kingY + 1)) -> getName() == 'k' && getPieceByPoint(Point(kingX + 1, kingY)) -> getTeam() != _currTurn)
	{
		return true;
	}
	else
		return false;
    
}

int Board::getDirection(int src, int dest)
{
	if (src == dest)
	{
		return 0;
	}
	else if (src > dest)
	{
		return -1;
	}
	else
	{
		return 1;
	}
	
}

int Board::boardRunner(const Point& kingP, const int xDirection, const int yDirection, bool isStraight, bool* isBlocked, const Point& maxPoint) const
{
	int x = 0;
	int y = 0;
	const int MAX_BOARD_TILE = 8;
	const int MIN_BOARD_TILE = 0;
	int checkResult = 0;
	const int NO_PIECE = 0;
	const int BREAK_LOOP = 1;
	const int IS_CHECK = 2;
	for (x = kingP.getX() + xDirection, y = kingP.getY() + yDirection;((MIN_BOARD_TILE <= x) && (x < MAX_BOARD_TILE)) && (MIN_BOARD_TILE <= y) && (y < MAX_BOARD_TILE) && !(Point(x, y) == maxPoint);)
	{
		if (isStraight)
		{
			checkResult = isStraightAtacker(this->getPieceByPoint(Point(x, y)));
		}
		else
		{
			checkResult = isDiagonalAttacker(this->getPieceByPoint(Point(x, y)));
		}

		if (isBlocked != nullptr && this->getPieceByPoint(Point(x, y)) != nullptr)
		{
			*isBlocked = true;
		}

		if (checkResult == BREAK_LOOP)
		{
			return false;
		}
		else if (checkResult == IS_CHECK)
		{
			return true;
		}
		x += xDirection;
		y += yDirection;
	}
	return false;
}

 

void Board::switchCurrTurn()
{
	if (this -> _currTurn == 'w')
	{
		this -> _currTurn = 'b';
	}
	else
	{
		this -> _currTurn = 'w';
	}
	
}

Piece* (&Board::getBoard())[8][8] {
    return this -> _board;
}

Piece* (&Board::getCopyBoard())[8][8] {
    return this -> _copyBoard;
}