#include "MainWindow.h"


wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)
  EVT_SIZE(MainWindow::OnSizeChange)
wxEND_EVENT_TABLE()



MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, " Game of Life ", wxPoint(0, 0), wxSize(30, 30)), GameBoard(GameBoard)
{
	DrawingPanel* panelPtr = new DrawingPanel(this, GameBoard);
	MainWindow::InitializeGrid(gridSize);
}


MainWindow::~MainWindow()
{

}

void MainWindow::OnSizeChange(wxSizeEvent& _event)
{
	wxSize newSize = _event.GetSize();

	SetSize(newSize);

	_event.Skip();

	Refresh();
}

void MainWindow::InitializeGrid(int gridSize)
{
	GameBoard.resize(gridSize);

	for (auto& vector : GameBoard)
	{
		vector.resize(gridSize);
	}

}




