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

	void UpdateStatusBar(int livingCells);

	void OnPlayButton(wxCommandEvent& event);

	void NextButton(wxCommandEvent& event);

	void PauseButton(wxCommandEvent& event);

	void TrashButton(wxCommandEvent& event);

	int NeighborCount(int row, int column);

	void RunNextGeneration();

	void RunningTime(wxTimerEvent& timing);

	void OpenSettings(wxCommandEvent& event);

	void OnRandomize(wxCommandEvent& event);

	void OnRandomizeWithSeed(wxCommandEvent& event);

	void RandomizeGrid(int seed);

	void OnShowNeighborCount(wxCommandEvent& event);

	void OpenFile(wxCommandEvent& event);

	void NormalSave(wxCommandEvent& event);

	void SaveAs(wxCommandEvent& event);

	void Exit(wxCommandEvent& event);

	void New(wxCommandEvent& event);

	void Finite(wxCommandEvent& event);

	void Torodial(wxCommandEvent& event);

	void GridVisibility(wxCommandEvent& event);

	void Ten(wxCommandEvent& event);

	void OnSizeChange(wxSizeEvent&);

	void RefreshItems();

	void ResetSettings(wxCommandEvent& event);

	void RefreshWindow();

	void CalculateNeighborCount();

    void CalculateLivingCells();

	void Import(wxCommandEvent& event);

	void ShowHud(wxCommandEvent& event);

	int generation = 0;
	int livingCells = 0;


	wxDECLARE_EVENT_TABLE();


private:


	wxTimer* times;

	std::vector<std::vector<bool>> GameBoard;

	std::vector<std::vector<int>> _Neighbors;

	wxMenuItem* item;

	wxString filename;

	wxToolBar* toolBar;

	DrawingPanel* panelPtr;
	Configuration* customSettings;
	Settings custom;

	wxStatusBar* Status;

	wxMenuItem* finite;
	wxMenuItem* toroidal;

	wxMenuItem* Visibility;
	wxMenuItem* TenGrid;
	wxMenuItem* HUD;
};

