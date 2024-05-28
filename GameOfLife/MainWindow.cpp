#include "MainWindow.h"
#include "play.xpm"
#include "pause.xpm"
#include "next.xpm"
#include "trash.xpm"
#include <random>
#include "wx/numdlg.h"



wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)
EVT_SIZE(MainWindow::OnSizeChange)
EVT_MENU(12000, MainWindow::OnPlayButton)
EVT_MENU(24180, MainWindow::PauseButton)
EVT_MENU(28172, MainWindow::NextButton)
EVT_MENU(22044, MainWindow::TrashButton)
EVT_MENU(12001, MainWindow::OpenSettings)
EVT_MENU(18031, MainWindow::OnShowNeighborCount)
EVT_MENU(20000, MainWindow::OnRandomize)
EVT_MENU(20017, MainWindow::OnRandomizeWithSeed)
EVT_TIMER(24200, MainWindow::RunningTime)
wxEND_EVENT_TABLE()


MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, " Game of Life ", wxPoint(0, 0), wxSize(30, 30)), GameBoard(GameBoard)
{
	custom.LoadData();

	times = new wxTimer(this, 24200);
	customSettings = new Configuration(this, custom);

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
	UpdateStatusBar(livingCells);

	panelPtr = new DrawingPanel(this, GameBoard, custom, _Neighbors);
	MainWindow::InitializeGrid(custom.gridSize);

	wxMenuBar* menuBar = new wxMenuBar;
	SetMenuBar(menuBar);
	wxMenu* options = new wxMenu;
	options->Append(12001, " Grid and Colour ");
	options->Append(20000, " Randomize ");
	options->Append(20017, " Randomize with Seed");
	menuBar->Append(options, " Options ");

	wxMenu* view = new wxMenu;
	item = new wxMenuItem(view, 18031, " Show Neighbor Count", "", wxITEM_CHECK);
	item->SetCheckable(true);
    view->Append(item);

	menuBar->Append(view, " View ");

	this->Layout();
}


MainWindow::~MainWindow()
{

}


void MainWindow::UpdateStatusBar(int livingCells)
{
	wxString text;
	wxString text2;
	text = "Generation: " + std::to_string(generation);
	text2 = "Living Cells Count: %d";
	Status->SetFieldsCount(2);
	Status->SetStatusText(wxString::Format(text), 0);
	Status->SetStatusText(wxString::Format(text2, livingCells), 1);
}



int MainWindow::NeighborCount(int row, int column)
{
	int neighbor = 0;

	for (int i = -1; i <= 1; ++i)
	{
		for (int j = -1; j <= 1; j++)
		{
			if (i == 0 && j == 0)
			{
				continue;
			}

			int neighborRow = row + i;

			int neighborColumn = column + j;

			if (neighborRow >= 0 && neighborRow < custom.gridSize && neighborColumn >= 0 && neighborColumn < custom.gridSize)
			{
				if (GameBoard[neighborRow][neighborColumn])
					neighbor++;
			}

		}
	}
	return neighbor;
}

void MainWindow::RunNextGeneration()
{
	std::vector<std::vector<bool>> Sandbox(custom.gridSize, std::vector<bool>(custom.gridSize, false));

	livingCells = 0;
	Sandbox.resize(custom.gridSize);

	for (int i = 0; i < custom.gridSize; i++)
	{
		for (int j = 0; j < custom.gridSize; j++)
		{
			int neighborCount = NeighborCount(i, j);

			bool nextState = false;
			if (GameBoard[i][j])
			{
				if (neighborCount == 2 || neighborCount == 3)
				{
					nextState = true;

				}
			}

			else
			{
				if (neighborCount == 3)
				{
					nextState = true;

				}
			}


			Sandbox[i][j] = nextState;

		}
	}

	GameBoard.swap(Sandbox);


	for (int i = 0; i < custom.gridSize; i++)
	{
		for (int j = 0; j < custom.gridSize; j++)
		{
			int neighborCount = NeighborCount(i, j);
			_Neighbors[i][j] = neighborCount;
			
		}
	}

	for (int i = 0; i < custom.gridSize; i++)
	{
		for (int j = 0; j < custom.gridSize; j++)
		{
			livingCells += GameBoard[i][j] ? 1 : 0;
		}

	}
	++generation;
	UpdateStatusBar(livingCells);
	panelPtr->Refresh();
}

void MainWindow::RunningTime(wxTimerEvent& timing)
{
	RunNextGeneration();
}

void MainWindow::OpenSettings(wxCommandEvent& event)
{
	customSettings->ShowModal();

	if (customSettings->ShowModal() == wxID_OK)
	{
		InitializeGrid(custom.gridSize);
		panelPtr->Refresh();
	}

	custom.SaveData();
}


void MainWindow::NextButton(wxCommandEvent& event)
{
	RunNextGeneration();
}

void MainWindow::OnPlayButton(wxCommandEvent& event)
{
	times->Start(custom.miliSeconds);
}

void MainWindow::PauseButton(wxCommandEvent& event)
{
	times->Stop();
}

void MainWindow::TrashButton(wxCommandEvent& event)
{
	for (int i = 0; i < custom.gridSize; i++)
	{
		for (int j = 0; j < custom.gridSize; j++)
		{
			GameBoard[i][j] = false;
			_Neighbors[i][j] = 0;
		}
	}

	generation = 0;
	UpdateStatusBar(0);
	panelPtr->Refresh();

}



void MainWindow::OnRandomize(wxCommandEvent& event)
{
	RandomizeGrid(NULL);
	panelPtr->Refresh();
}

void MainWindow::OnRandomizeWithSeed(wxCommandEvent& event)
{
	int seed = wxGetNumberFromUser(" Enter seed for random grid (0 - "+ std::to_string(LONG_MAX) + "):", " Randomize with Seed: ", " ", 0, 0, LONG_MAX);
	RandomizeGrid(seed);
	panelPtr->Refresh();
}

void MainWindow::RandomizeGrid(int seed)
{
	srand(seed);

	for (int i = 0; i < custom.gridSize; i++)
	{
		for (int j = 0; j < custom.gridSize; j++)
		{
			int num = rand();
			if (num % 2 == 0)
			{
				GameBoard[i][j] = true;
			}

			else
			{
				GameBoard[i][j] = false;
			}
		}
	}

}

void MainWindow::OnShowNeighborCount(wxCommandEvent& event)
{
	custom.Neighborcount = event.IsChecked();

}


void MainWindow::OnSizeChange(wxSizeEvent& _event)
{
	wxSize newSize = _event.GetSize();

	if (panelPtr != nullptr)
	{
		panelPtr->SettingSize(newSize);

	}

	_event.Skip();


}

void MainWindow::InitializeGrid(int gridSize)
{
	GameBoard.resize(gridSize);

	_Neighbors.resize(custom.gridSize);


	for (size_t i = 0; i < custom.gridSize; i++)
	{
		GameBoard[i].resize(custom.gridSize);
		_Neighbors[i].resize(custom.gridSize);
	}

	panelPtr->Refresh();

}




