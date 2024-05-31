#pragma once
#include "wx/wx.h" 
#include <fstream>

struct  Settings
{

public:

	unsigned int livingCellRed= 128;
	unsigned int livingCellGreen = 128;
	unsigned int livingCellBlue = 128;
	unsigned int livingCellAlpha = 255 ;
	unsigned int deadCellColourRed = 255;
	unsigned int deadCellColourGreen = 255;
	unsigned int deadCellColourBlue = 255;
	unsigned int deadCellColourAlpha = 255;
	
	int gridSize = 15;
	int miliSeconds = 50;
	bool Neighborcount = false;
	bool _finite = true;
	bool showGrid = false;
	bool showTenGrid = false;

	bool ShowGrid() const
	{
		return showGrid;
	}

	bool ShowTenGrid() const
	{
		return showTenGrid;
	}
	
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

	void SetTime(int newTime)
	{
		miliSeconds = newTime;
	}

	void SetdeadCellcolour(wxColor newColor)
	{
		deadCellColourRed = newColor.GetRed();
		deadCellColourGreen = newColor.GetGreen();
		deadCellColourBlue = newColor.GetBlue();
		deadCellColourAlpha = newColor.GetAlpha();
	}

    wxColor GetDeadColor() const
	{
		wxColor newColor(deadCellColourRed, deadCellColourGreen, deadCellColourBlue, deadCellColourAlpha);
		return newColor;
	}

	void LoadData()
	{
		std::ifstream file("settings.bin", std::ios::binary | std::ios::in);
		file.read((char*)this, sizeof(Settings));
		file.close();
	}

	void SaveData()
	{
		std::ofstream file("settings.bin", std::ios::out | std::ios::binary);
		file.write((char*)this, sizeof(Settings));
		file.close();
	}

};


