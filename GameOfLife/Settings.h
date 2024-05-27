#pragma once
#include "wx/wx.h" 

struct  Settings
{

public:

	unsigned int livingCellRed= 128;
	unsigned int livingCellGreen = 128;
	unsigned int livingCellBlue = 128;
	unsigned int livingCellAlpha = 255 ;
	unsigned int deadCellColour[4] = { 255,255, 255, 255 };
	
	int gridSize = 15;
	int miliSeconds = 50;


	wxColor GetLivingColor() const
	{
		wxColor newColor(livingCellRed,livingCellGreen,livingCellBlue,livingCellAlpha);
		return newColor;
	
	}

	void SetLivingColor(wxColor newColor) 
	{
		livingCellRed = newColor.GetRed();
		livingCellGreen = newColor.GetGreen();
		livingCellBlue = newColor.GetBlue();
		livingCellAlpha = newColor.GetAlpha();
	}

	void SetGridSize(int newSize)
	{
		gridSize = newSize;
	}

};


