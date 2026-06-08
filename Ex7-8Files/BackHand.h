#pragma once
#include "Board.h"
#include "Piece.h"
#include "Pown.h"
#include "Rook.h"
#include "Night.h"
#include "Bishop.h"
#include "King.h"
#include "Queen.h"
//functions were made by dor amilov
void freeBoard(Piece* copyArry[8][8]);
void createNewBoard(Piece* copyArry[8][8], Piece* arry[8][8]);
void resetBoard(Piece* copyArry[8][8], Piece* arry[8][8]);

Point translatePoint(std::string point);