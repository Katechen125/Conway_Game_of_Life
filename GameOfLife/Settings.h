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
	unsigned int GridColorRed =0;
	unsigned int GridColorGreen = 0;
	unsigned int GridColorBlue = 0;
	unsigned int GridColorAlpha = 64;
	unsigned int TenGridColorRed = 0;
	unsigned int TenGridColorGreen = 0;
	unsigned int TenGridColorBlue = 0;
	unsigned int TenGridColorAlpha = 0;
	
	int gridSize = 15;
	int miliSeconds = 50;
	bool Neighborcount = false;
	bool _finite = true;
	bool showGrid = false;
	bool showTenGrid = false;
	bool HUD = false;

	bool ShowHUD()const
	{
		return HUD;
	}

	bool ShowGrid() const
	{
		return showGrid;
	}

	bool ShowTenGrid() const
	{
		return showTenGrid;
	}
	
	bool ShowFinite() const
	{
		return _finite;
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

	wxColor GetGridColor() const
	{
		wxColor newColor(GridColorRed, GridColorGreen, GridColorBlue, GridColorAlpha);
		return newColor;

	}

	void SetGridColor(wxColor newColor)
	{
		GridColorRed = newColor.GetRed();
		GridColorGreen = newColor.GetGreen();
		GridColorBlue = newColor.GetBlue();
		GridColorAlpha = newColor.GetAlpha();
	}

	wxColor GetTenGridColor() const
	{
		wxColor newColor(TenGridColorRed, TenGridColorGreen, TenGridColorBlue, TenGridColorAlpha);
		return newColor;

	}

	void SetTenGridColor(wxColor newColor)
	{
		TenGridColorRed = newColor.GetRed();
		TenGridColorGreen = newColor.GetGreen();
		TenGridColorBlue = newColor.GetBlue();
		TenGridColorAlpha = newColor.GetAlpha();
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


