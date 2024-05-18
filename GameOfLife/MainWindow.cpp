#include "MainWindow.h"
#include "play.xpm"
#include "pause.xpm"
#include "next.xpm"
#include "trash.xpm"


wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)
EVT_SIZE(MainWindow::OnSizeChange)
EVT_MENU(12000, MainWindow::OnPlayButton)
wxEND_EVENT_TABLE()


MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, " Game of Life ", wxPoint(0, 0), wxSize(30, 30)), GameBoard(GameBoard)
{
	toolBar = CreateToolBar();
	wxBitmap playIcon(play_xpm);
	wxBitmap pauseIcon(pause_xpm);
	wxBitmap nextIcon(next_xpm);
	wxBitmap trashIcon(trash_xpm);
	toolBar->AddTool(12000, "Play", playIcon);
	toolBar->AddTool(24180, "Pause", pauseIcon);
	toolBar->AddTool(28172, "Next", nextIcon);
	toolBar->AddTool(22044, "Trash", trashIcon);
	toolBar->Realize();
	Status = CreateStatusBar();
	UpdateStatusBar();
	DrawingPanel* panelPtr = new DrawingPanel(this, GameBoard);
	MainWindow::InitializeGrid(gridSize);
	this->Layout();
}


MainWindow::~MainWindow()
{

}


void MainWindow::UpdateStatusBar()
{
	wxString text;
	wxString text2;
	text = "Generation: " + std::to_string(generation);
	text2 = "Living Cells Count: " + std::to_string(livingCells);
	Status->SetFieldsCount(2);
	Status->SetStatusText(wxString::Format(text), 0);
	Status->SetStatusText(wxString::Format(text2), 1);
}

void MainWindow::OnPlayButton(wxCommandEvent& event)
{
}

int MainWindow::NeighborCount(int row, int column)
{
	int neighbor = 0;

	for (int i = -1; i <= 1; ++i)
	{
		for (int j = -1; j<= 1; j++)
		{
			if (i == 0 && j == 0) 
			{
				continue;
			}
			
           int neighborRow = row + i;
		
		   int neighborColumn = column + j;

		   if (neighbor >= 0 && neighbor < gridSize && neighborColumn >= 0 && neighborColumn < gridSize) {};
		   if (GameBoard[neighborColumn][neighborRow] == 1)
		   {
			   neighbor++;
		   }
		}
	}
	return neighbor;
}

void MainWindow::OnSizeChange(wxSizeEvent& _event)
{
	wxSize newSize = _event.GetSize();

	if (panelPtr != nullptr)
	{
		panelPtr->SettingSize(newSize);

	}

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




