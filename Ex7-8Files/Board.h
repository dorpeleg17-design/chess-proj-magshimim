#pragma once
#include "Piece.h"
#include <iostream>

//Class made by dor amilov and peleg!
class Board {
public:
    Piece* _board[8][8];
    Piece* _copyBoard[8][8];
    char _currTurn; // w - white, b - black

    Board();
    ~Board();

    Piece* getPieceByPoint(const Point& p) const;
    char getCurrTurn() const;
    bool checkSourcePoint(const Point& point) const;
    bool checkDestPoint(const Point& point) const;
    bool isVaildPoint(const Point& dest) const;
    bool checkcheck(const Point& kingP) const;
    bool isPownAtac(const Point& kingP) const;
    bool isKingAtac(const Point& kingP) const;
    bool isKnightAtac(const Point& kingP) const;
    bool isStraightAtac(const Point& kingP) const;
    int  isStraightAtacker(const Piece* p) const;
    int  isDiagonalAttacker(const Piece* p) const;
    bool isDiagonalAttack(const Point& kingP) const;
    const Point getCurrKing() const;
    bool pownCheckOk(const Point pownP, const Point& pointDst) const;
    bool checkDestPath(const Point& point, const Piece* piece) const;
    void printBoard() const;

    void movePieceToPoint(const Point& point, Piece* piece);
    void setCurrTurn(const char newTurn);
    void switchCurrTurn();
    bool checkPin(const Point& source, const Point& dest);
    char checkingAll(const Point& pointDst, Piece* piece);

    Piece* (&getBoard())[8][8];
    Piece* (&getCopyBoard())[8][8];

    static int getDirection(int src, int dest);

    int boardRunner(const Point& kingP, int xDirection, int yDirection, bool isStraight, bool* isBlocked, const Point& maxPoint = Point(-1, -1)) const;
        
        
       
         
        
        
    
};
