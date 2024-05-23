#pragma once
#include "wx/wx.h" 

struct  Settings
{

public:

	unsigned int livingCellColour[4] = { 128, 128, 128, 255 };
	unsigned int deadCellColour[4] = { 255,255, 255, 255 };
	int gridSize = 15;
	int miliSeconds = 50;


	wxColor GetColourL() const
	{
		return(livingCellColour[0], livingCellColour[1], livingCellColour[2], livingCellColour[3]);
	}

	wxColor GetColourD() const
	{
		return(deadCellColour[0], deadCellColour[1], deadCellColour[2], deadCellColour[3]);
	}

};


