#pragma once
#include "wx/wx.h"
#include <vector>
#include "Settings.h"

class MainWindow;

class DrawingPanel :public wxPanel
{
public:

	DrawingPanel(MainWindow* parent, std::vector<std::vector<bool>>& GameBoard, Settings& customPanel, std::vector<std::vector<int>>& Neighbor);

	~DrawingPanel();

	void OnPaint(wxPaintEvent& paint);

	void SettingSize(wxSize& _size);

	void SetGridSize(int newSize);

	void OnMouseUp(wxMouseEvent& click);


	wxDECLARE_EVENT_TABLE();

private:
	Settings& customPanelRef;

	std::vector<std::vector<int>>& NeighborRef;

	std::vector<std::vector<bool>>& GameBoardRef;

	MainWindow* pParent;
};

