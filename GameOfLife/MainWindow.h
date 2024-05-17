#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"
#include <vector>
class MainWindow :public wxFrame
{
public:

	MainWindow();
	~MainWindow();
	void InitializeGrid(int gridSize);
	int gridSize = 15;
	DrawingPanel* panelPtr;

	wxDECLARE_EVENT_TABLE();

	

private:

	std::vector<std::vector<bool>> GameBoard;
	void OnSizeChange(wxSizeEvent&);

};

