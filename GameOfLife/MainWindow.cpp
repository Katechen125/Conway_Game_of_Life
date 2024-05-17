#include "MainWindow.h"

MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, " Game of Life ", wxPoint(0, 0), wxSize(30, 30))
{
	panelPtr = new DrawingPanel(this);
	this->Bind(wxEVT_SIZE, &MainWindow::OnSizeChange, this);
	MainWindow::InitializeGrid();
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

void MainWindow::InitializeGrid()
{

	panelPtr->SetGridSize(gridSize);
	GameBoard.resize(gridSize);

	for (auto& vector : GameBoard)
	{
		vector.resize(gridSize);
	}
}

