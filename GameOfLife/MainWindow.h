#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"
#include <vector>
class MainWindow :public wxFrame
{
public:

	MainWindow();
	~MainWindow();

	int gridSize = 15;

private:

	DrawingPanel* panelPtr;
	std::vector<std::vector<bool>>& GameBoardRef;
	void OnSizeChange(wxSizeEvent&);
	void InitializeGrid();
};

