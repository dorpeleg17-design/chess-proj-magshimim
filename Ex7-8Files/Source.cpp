/*
This file servers as an example of how to use Pipe.h file.
It is recommended to use the following code in your project, 
in order to read and write information from and to the Backend
*/
//Backhand and frontend communication created by dor peleg!
#include "Pipe.h"
#include "BackHand.h"
#include <iostream>
#include <thread>
#include <stdlib.h>
#include <string.h>
#include <thread>
#include <chrono>

using std::cout;
using std::endl;
using std::string;


int main()
{
	srand(time_t(NULL));

	
	Pipe p;
	bool isConnect = p.connect();
	
	string ans;
	while (!isConnect)
	{
		cout << "cant connect to graphics" << endl;
		cout << "Do you try to connect again or exit? (0-try again, 1-exit)" << endl;
		std::cin >> ans;

		if (ans == "0")
		{
			cout << "trying connect again.." << endl;
			std::this_thread::sleep_for(std::chrono::milliseconds(5000));
			isConnect = p.connect();
		}
		else 
		{
			p.close();
			return 0;
		}
	}
	

	char msgToGraphics[1024];
	char code;
	// msgToGraphics should contain the board string accord the protocol
	// YOUR CODE

	Board b = Board();
	std::string sourcePoint = "";
	std::string destPoint = "";

	string msgFromGraphics = p.getMessageFromGraphics();

	createNewBoard(b.getCopyBoard(), b.getBoard());
	
	while (msgFromGraphics != "quit")
	{
		sourcePoint = msgFromGraphics.substr(0, 2);
		destPoint = msgFromGraphics.substr(2, 2);
		code = b.checkingAll(translatePoint(destPoint), b.getPieceByPoint(translatePoint(sourcePoint)));
		msgToGraphics[0] = code;
		msgToGraphics[1] = '\0';



		// return result to graphics		
		p.sendMessageToGraphics(msgToGraphics); 
		if (code == '0' || code == '1')
			b.switchCurrTurn();
		
		
		// get message from graphics
		msgFromGraphics = p.getMessageFromGraphics();
	}
	p.close();
	freeBoard(b.getCopyBoard());
	
}