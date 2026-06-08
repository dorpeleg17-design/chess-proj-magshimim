#include "BackHand.h"

/*
Input: Piece* copyArry[8][8]
Output: none
This function deletes all pieces in the given board array and frees the memory.
It should be called when the board is no longer needed.
*/
void freeBoard(Piece* copyArry[8][8])
{
    int i = 0;
    int j = 1;
    for (i = 0; i < 8; i++)
    {
        for (j = 0; j < 8; j++)
            delete copyArry[i][j];
    }
}

/*
Input: Piece* copyArry[8][8], Piece* arry[8][8]
Output: none
This function creates a new chess board.
It allocates all pieces in their starting positions and copies them
into both the main board and the copy board.
*/
void createNewBoard(Piece* copyArry[8][8], Piece* arry[8][8])
{
    int i = 0;
    int j = 1;

    for ( i = 0; i < 8; i++)
    for ( j = 0; j < 8; j++)
    {
        arry[i][j] = nullptr;
        copyArry[i][j] = nullptr;
    }


    for (i = 0, j = 1; i < 8; i++)
    {
        arry[i][j] = new Pown('b', Point(i, j));
        arry[i][j]->setPoint(Point(i, j));
        copyArry[i][j] = arry[i][j];
    }
    j = 6;
    for (i = 0; i < 8; i++)
    {
        arry[i][j] = new Pown('w', Point(i, j));
        arry[i][j]->setPoint(Point(i, j));
        copyArry[i][j] = arry[i][j];
    }

    arry[0][0] = new Rook('b', Point(0, 0));
    copyArry[0][0] = arry[0][0];
    arry[0][0]->setPoint(Point(0, 0));

    arry[7][0] = new Rook('b', Point(7, 0));
    copyArry[7][0] = arry[7][0];
    arry[7][0]->setPoint(Point(7, 0));

    arry[0][7] = new Rook('w', Point(0, 7));
    copyArry[0][7] = arry[0][7];
    arry[0][7]->setPoint(Point(0, 7));

    arry[7][7] = new Rook('w', Point(7, 7));
    copyArry[7][7] = arry[7][7];
    arry[7][7]->setPoint(Point(7, 7));

    arry[1][0] = new Night('b', Point(1, 0));
    copyArry[1][0] = arry[1][0];
    arry[1][0]->setPoint(Point(1, 0));

    arry[6][0] = new Night('b', Point(6, 0));
    copyArry[6][0] = arry[6][0];
    arry[6][0]->setPoint(Point(6, 0));

    arry[1][7] = new Night('w', Point(1, 7));
    copyArry[1][7] = arry[1][7];
    arry[1][7]->setPoint(Point(1, 7));

    arry[6][7] = new Night('w', Point(6, 7));
    copyArry[6][7] = arry[6][7];
    arry[6][7]->setPoint(Point(6, 7));

    arry[2][0] = new Bishop('b', Point(2, 0));
    copyArry[2][0] = arry[2][0];
    arry[2][0]->setPoint(Point(2, 0));

    arry[5][0] = new Bishop('b', Point(5, 0));
    copyArry[5][0] = arry[5][0];
    arry[5][0]->setPoint(Point(5, 0));

    arry[2][7] = new Bishop('w', Point(2, 7));
    copyArry[2][7] = arry[2][7];
    arry[2][7]->setPoint(Point(2, 7));

    arry[5][7] = new Bishop('w', Point(5, 7));
    copyArry[5][7] = arry[5][7];
    arry[5][7]->setPoint(Point(5, 7));

    arry[3][0] = new Queen('b', Point(3, 0));
    copyArry[3][0] = arry[3][0];
    arry[3][0]->setPoint(Point(3, 0));

    arry[3][7] = new Queen('w', Point(3, 7));
    copyArry[3][7] = arry[3][7];
    arry[3][7]->setPoint(Point(3, 7));

    arry[4][0] = new King('b', Point(4, 0));
    copyArry[4][0] = arry[4][0];
    arry[4][0]->setPoint(Point(4, 0));

    arry[4][7] = new King('w', Point(4, 7));
    copyArry[4][7] = arry[4][7];
    arry[4][7]->setPoint(Point(4, 7));
}

/*
Input: std::string point
Output: Point
This function converts a chess position string (like "e2")
into board coordinates (x, y).
*/

Point translatePoint(std::string point)
{
    int x = 0;
    int y = 0;
    switch (point[0])
    {
        case 'a':
            x = 0;
            break;
        case 'b':
            x = 1;
            break;
        case 'c':
            x = 2;
            break;
        case 'd':
            x = 3;
            break;
        case 'e':
            x = 4;
            break;
        case 'f':
            x = 5;
            break;
        case 'g':
            x = 6;
            break;
        case 'h':
            x = 7;
            break;
        default:
            break;
    }
    
    switch (point[1])
    {
        case '1':
            y = 7;
            break;
        case '2':
            y = 6;
            break;
        case '3':
            y = 5;
            break;
        case '4':
            y = 4;
            break;
        case '5':
            y = 3;
            break;
        case '6':
            y = 2;
            break;
        case '7':
            y = 1;
            break;
        case '8':
            y = 0;
            break;
        default:
            break;
    }

    return Point(x, y);
}