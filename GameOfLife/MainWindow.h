#pragma once
#include "wx/wx.h"
class MainWindow :public wxFrame
{
public:

	MainWindow() : wxFrame(nullptr, wxID_ANY, " Game of Life ", wxPoint(0, 0), wxSize(200, 200)) {}
	
	~MainWindow() {}





};

