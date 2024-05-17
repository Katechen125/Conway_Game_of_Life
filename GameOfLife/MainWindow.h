#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"
#include <vector>
class MainWindow :public wxFrame
{
public:

	MainWindow();
	~MainWindow();
	std::vector<std::vector<bool>> GameBoard;
	int gridSize = 15;

private:

	DrawingPanel* panelPtr;
	void OnSizeChange(wxSizeEvent&);
	void InitializeGrid();
};

