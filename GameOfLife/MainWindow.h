#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"
#include "Settings.h"
#include <vector>
#include "Configuration.h"

class MainWindow :public wxFrame
{
public:

	MainWindow();
	~MainWindow();
	void InitializeGrid(int gridSize);
	
	DrawingPanel* panelPtr;
	Configuration* customSettings;
    Settings custom;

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

	wxTimer* times;

	void RunningTime(wxTimerEvent& timing);

	void OpenSettings(wxCommandEvent& event);

	wxDECLARE_EVENT_TABLE();

	std::vector<std::vector<bool>> GameBoard;

	std::vector<std::vector<int>> _Neighbors;

	wxMenuItem* item;

	wxString filename;

	void OnRandomize(wxCommandEvent& event);

	void OnRandomizeWithSeed(wxCommandEvent& event);

	void RandomizeGrid(int seed);

	void OnShowNeighborCount(wxCommandEvent& event);

	void OpenFile(wxCommandEvent& event);

	void NormalSave(wxCommandEvent& event);
	
	void SaveAs(wxCommandEvent& event);

	void Exit(wxCommandEvent& event);

	void New(wxCommandEvent& event);


private:

	
	void OnSizeChange(wxSizeEvent&);

};

