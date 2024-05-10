#include "MainWindow.h"

MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, " Game of Life ", wxPoint(0, 0), wxSize(20, 30))
{
	panelPtr = new DrawingPanel(this);
}

MainWindow::~MainWindow()
{
	
}
