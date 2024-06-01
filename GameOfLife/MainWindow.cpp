#include "MainWindow.h"
#include "play.xpm"
#include "pause.xpm"
#include "next.xpm"
#include "trash.xpm"
#include <random>
#include "wx/numdlg.h"
#include "wx/filedlg.h"
#include <fstream>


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
EVT_MENU(wxID_NEW, MainWindow::New)
EVT_MENU(wxID_OPEN, MainWindow::OpenFile)
EVT_MENU(wxID_SAVE, MainWindow::NormalSave)
EVT_MENU(wxID_SAVEAS, MainWindow::SaveAs)
EVT_MENU(wxID_EXIT, MainWindow::Exit)
EVT_MENU(18850, MainWindow::Finite)
EVT_MENU(18851, MainWindow::Torodial)
EVT_MENU(12002, MainWindow::ResetSettings)
EVT_MENU(12141, MainWindow::Import)
EVT_MENU(12003, MainWindow::GridVisibility)
EVT_MENU(12004, MainWindow::Ten)
EVT_MENU(12005, MainWindow::ShowHud)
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
	options->Append(12001, " Settings ");
	options->Append(12002, " Reset Settings ");
	menuBar->Append(options, " Options ");

	wxMenu* Randomize = new wxMenu();
	Randomize->Append(20000, " Randomize (time) ");
	Randomize->Append(20017, " Randomize with Seed");
	menuBar->Append(Randomize, " Randomize ");


	wxMenu* File = new wxMenu;
	File->Append(wxID_NEW, " New ");
	File->Append(wxID_OPEN, " Open ");
	File->Append(wxID_SAVE, " Save ");
	File->Append(wxID_SAVEAS, " Save As ");
	File->Append(12141, " Import ");
	File->AppendSeparator();
	File->Append(wxID_EXIT, " Exit ");
	menuBar->Append(File, " File ");

	wxMenu* view = new wxMenu;
	item = new wxMenuItem(view, 18031, " Show Neighbor Count", "", wxITEM_CHECK);
	item->SetCheckable(true);
	view->Append(item);

	finite = new wxMenuItem(view, 18850, " Finite ", "", wxITEM_CHECK);
	finite->SetCheckable(true);
	view->Append(finite);
	toroidal = new wxMenuItem(view, 18851, " Torodial ", "", wxITEM_CHECK);
	toroidal->SetCheckable(true);
	view->Append(toroidal);

	Visibility = new wxMenuItem(view, 12003, " Grid Visibility ", "", wxITEM_CHECK);
	Visibility->SetCheckable(true);
	view->Append(Visibility);

	TenGrid = new wxMenuItem(view, 12004, " 10 x 10 Grid ", "", wxITEM_CHECK);
	TenGrid->SetCheckable(true);
	view->Append(TenGrid);

	HUD = new wxMenuItem(view, 12005, " HUD ", "", wxITEM_CHECK);
	HUD->SetCheckable(true);
	view->Append(HUD);

	menuBar->Append(view, " View ");

	RefreshItems();

	this->Layout();
}


MainWindow::~MainWindow()
{

	delete times;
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
			int neighborRow1 = row + i;

			int neighborColumn1 = column + j;

			int neighborRow = (neighborRow1 + custom.gridSize) % custom.gridSize;

			int neighborColumn = (neighborColumn1 + custom.gridSize) % custom.gridSize;


			if (custom._finite && (neighborRow1 >= 0 && neighborRow1 < custom.gridSize && neighborColumn1 >= 0 && neighborColumn1 < custom.gridSize))
			{
				if (GameBoard[neighborRow][neighborColumn])
				{
					neighbor++;
				}

				continue;
			}

			else
			{
				if (!custom._finite)
				{
					neighborRow = (neighborRow1 + custom.gridSize) % custom.gridSize;

					neighborColumn = (neighborColumn1 + custom.gridSize) % custom.gridSize;

					if (GameBoard[neighborRow][neighborColumn])
					{
						neighbor++;
					}

				}

			}



		}
	}
	return neighbor;
}

void MainWindow::RunNextGeneration()
{
	std::vector<std::vector<bool>> Sandbox(custom.gridSize, std::vector<bool>(custom.gridSize, false));
	;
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
	CalculateNeighborCount();
	CalculateLivingCells();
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
	int seed = wxGetNumberFromUser(" Enter seed for random grid (0 - " + std::to_string(LONG_MAX) + "):", " Randomize with Seed: ", " ", 0, 0, LONG_MAX);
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


void MainWindow::OpenFile(wxCommandEvent& event)
{
	wxFileDialog openFile(this, " Save Game ", wxEmptyString, wxEmptyString, "Game of Life Files (*.cells) | *.cells ", wxFD_OPEN);

	if (openFile.ShowModal() == wxID_CANCEL)
	{
		return;
	}

	for (int i = 0; i < GameBoard.size(); i++)
	{
		GameBoard[i].clear();
		GameBoard[i].resize(0);
	}

	GameBoard.clear();
	GameBoard.resize(0);

	std::string buffer;
	std::ifstream file;
	int index = 0;

	file.open((std::string)openFile.GetPath());

	if (file.is_open())
	{

		while (!file.eof())
		{
			std::getline(file, buffer);
			if (buffer.size()==0)
			{
				break;
			}
			if (GameBoard.size() == 0)
			{
				GameBoard.resize(buffer.size());
			}

			GameBoard[index].resize(buffer.size());
			for (int i = 0; i < buffer.size(); i++)
			{
				if (buffer[i] == '*')
				{
					GameBoard[index][i] = true;
				}
				else
				{
					GameBoard[index][i] == false;
				}

				index++;
			}
		}
		file.close();
	}
	event.Skip();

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

void MainWindow::RefreshItems()
{
	finite->Check(custom._finite);
	toroidal->Check(!custom._finite);

	for (int i = 0; i < custom.gridSize; i++)
	{
		for (int j = 0; j < custom.gridSize; j++)
		{
			_Neighbors[i][j] = 0;
			if (custom._finite != GameBoard[i][j])
			{
				GameBoard[i][j] = false;
			}
		}
	}

	panelPtr->Refresh();
}

void MainWindow::ResetSettings(wxCommandEvent& event)
{
	custom.gridSize = 15;
	custom.miliSeconds = 50;
	custom._finite = true;
	custom.Neighborcount = false;
	custom.livingCellRed = 128;
	custom.livingCellGreen = 128;
	custom.livingCellBlue = 128;
	custom.livingCellAlpha = 255;
	custom.deadCellColourRed = 255;
	custom.deadCellColourGreen = 255;
	custom.deadCellColourBlue = 255;
	custom.deadCellColourAlpha = 255;
	custom.showGrid = false;
	custom.showTenGrid = false;
	custom.HUD = false;
	custom.GridColorRed = 0;
	custom.GridColorGreen = 0;
	custom.GridColorBlue = 0;
	custom.GridColorAlpha = 64;	
	custom.TenGridColorRed = 0;
	custom.TenGridColorGreen = 0;
	custom.TenGridColorBlue = 0;
	custom.TenGridColorAlpha = 0;

	custom.SaveData();

	event.Skip();
}

void MainWindow::RefreshWindow()
{

	CalculateNeighborCount();
	CalculateLivingCells();
	UpdateStatusBar(livingCells);
	Refresh();

}

void MainWindow::CalculateNeighborCount()
{

	if (_Neighbors.size() == 0)
	{
		return;
	}

	for (int i = 0; i < custom.gridSize; i++)
	{
		for (int j = 0; j < custom.gridSize; j++)
		{
			_Neighbors[i][j] = NeighborCount(i, j);
		}
	}

}

void MainWindow::CalculateLivingCells()
{
	livingCells = 0;

	if (GameBoard.size() == 0)
	{
		return;
	}

	for (int i = 0; i < custom.gridSize; i++)
	{
		for (int j = 0; j < custom.gridSize; j++)
		{
			if (GameBoard[i][j] == true)
			{
				livingCells++;
			}
		}
	}


}

void MainWindow::Import(wxCommandEvent& event)
{
	wxFileDialog openFile(this, " Import cell file ", wxEmptyString, wxEmptyString, "Game of Life Files (*.cells) | *.cells ", wxFD_OPEN);

	if (openFile.ShowModal() == wxID_CANCEL)
	{
		return;
	}

	for (size_t i = 0; i < GameBoard.size(); i++)
	{
		GameBoard[i].clear();
		GameBoard[i].resize(0);
	}

	GameBoard.clear();
	GameBoard.resize(0);

	std::string buffer;
	std::ifstream file;
	int index = 0;
	file.open((std::string)openFile.GetPath());
	if (file.is_open())
	{
		while (!file.eof())
		{
			std::getline(file, buffer);
			if (buffer.size() == 0)
			{
				break;
			}
			if (GameBoard.size() == 0)
			{
				GameBoard.resize(buffer.size());

			}

			GameBoard[index].resize(buffer.size());

			for (size_t i = 0; i < buffer.size(); i++)
			{
				if (buffer[i] == '*')
				{
					GameBoard[index][i] = true;
				}
				else
				{
					GameBoard[index][i] = false;
				}
			}

			index++;
		}

		file.close();

		int maxWidth = 0;

		for (size_t i = 0; i < GameBoard.size(); i++)
		{
			maxWidth = std::max(maxWidth, (int)GameBoard.size());
		}

		int center = (GameBoard[0].size() - maxWidth) / 2;

		if (center > 0)
		{
			for (size_t i = 0; i < GameBoard.size(); i++)
			{
				GameBoard[i].resize(GameBoard[i].size() + center, ' ');
				std::rotate(GameBoard[i].begin(), GameBoard[i].begin() + center, GameBoard[i].end());
			}
		}

	}
	event.Skip();

}

void MainWindow::ShowHud(wxCommandEvent& event)
{
	custom.HUD = event.IsChecked();

	event.Skip();

}

void MainWindow::NormalSave(wxCommandEvent& event)
{

	wxFileDialog saveFile(this, " Save Game ", wxEmptyString, wxEmptyString, "Game of Life Files (*.cells) | *.cells ", wxFD_SAVE | wxFD_OVERWRITE_PROMPT);

	if (saveFile.ShowModal() == wxID_CANCEL)
	{
		return;
	}

	if (!filename.IsEmpty())
	{

		std::ofstream outfile;
		outfile.open((std::string)saveFile.GetPath());

		filename = saveFile.GetPath().ToStdString();

		if (outfile.is_open())
		{

			for (size_t i = 0; i < GameBoard.size(); i++)
			{
				for (size_t j = 0; j < GameBoard[i].size(); j++)
				{
					if (GameBoard[i][j])
					{
						outfile << '*';

					}
					else
					{
						outfile << '.';
					}

				}

				outfile << std::endl;
			}

			outfile.close();
		}


	}
	else
	{
		SaveAs(event);
	}

	event.Skip();
}

void MainWindow::SaveAs(wxCommandEvent& event)
{
	wxFileDialog saveFile(this, " Save As Game ", filename, wxEmptyString, "Game of Life Files (*.cells) | *.cells ", wxFD_SAVE | wxFD_OVERWRITE_PROMPT);

	if (saveFile.ShowModal() == wxID_CANCEL)
	{
		return;
	}

	std::ofstream outfile;
	outfile.open((std::string)saveFile.GetPath());
	filename = saveFile.GetPath();

	if (outfile.is_open())
	{

		for (size_t i = 0; i < GameBoard.size(); i++)
		{
			for (size_t j = 0; j < GameBoard[i].size(); j++)
			{
				if (GameBoard[i][j])
				{
					outfile << '*';

				}
				else
				{
					outfile << '.';
				}

			}

			outfile << std::endl;
		}

		outfile.close();
	}


	event.Skip();
}

void MainWindow::Exit(wxCommandEvent& event)
{
	Close(true);
	event.Skip();
}

void MainWindow::New(wxCommandEvent& event)
{
	GameBoard.clear();
	GameBoard.resize(custom.gridSize);

	for (int i = 0; i < custom.gridSize; i++)
	{
		GameBoard[i].resize(custom.gridSize);
	}

	filename.clear();
	UpdateStatusBar(0);
	panelPtr->Refresh();
	event.Skip();

}

void MainWindow::Finite(wxCommandEvent& event)
{
	custom._finite = true;
	RefreshItems();


	event.Skip();
}


void MainWindow::Torodial(wxCommandEvent& event)
{
	custom._finite = false;
	RefreshItems();


	event.Skip();
}


void MainWindow::GridVisibility(wxCommandEvent& event)
{
	custom.showGrid = event.IsChecked();

	event.Skip();
}

void MainWindow::Ten(wxCommandEvent& event)
{
	custom.showTenGrid = event.IsChecked();

	event.Skip();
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




