#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"
#include "Settings.h"
#include <vector>
class MainWindow :public wxFrame
{
public:

	MainWindow();
	~MainWindow();
	void InitializeGrid(int gridSize);
	
	DrawingPanel* panelPtr;

	int generation = 0;
	int livingCells = 0;

	wxStatusBar* Status;

	void UpdateStatusBar(int livingCells);

	wxToolBar* toolBar;

	void OnPlayButton(wxCommandEvent& event);

	void NextButton(wxCommandEvent& event);

	void PauseButton(wxCommandEvent& event);

	void TrashButton(wxCommandEvent& event);

	int NeighborCount(int row, int column);

	void RunNextGeneration();	

	wxTimer* time;

	void RunningTime(wxTimerEvent& timing);

	Settings custom;

	wxMenuBar* menuBar;

	wxMenu* options;

	wxDECLARE_EVENT_TABLE();

	
private:

	std::vector<std::vector<bool>> GameBoard;
	void OnSizeChange(wxSizeEvent&);

};

