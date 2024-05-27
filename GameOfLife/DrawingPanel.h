#pragma once
#include "wx/wx.h"
#include <vector>
#include "Settings.h"
class DrawingPanel :public wxPanel
{
public:

	DrawingPanel(wxFrame* parent, std::vector<std::vector<bool>>& GameBoard, Settings& customPanel);
	~DrawingPanel();
	void OnPaint(wxPaintEvent& paint);
	void SettingSize(wxSize& _size);
	void SetGridSize(int newSize);
	std::vector<std::vector<bool>>& GameBoardRef;
	void OnMouseUp(wxMouseEvent& click);


	Settings& customPanelRef;
	
	wxDECLARE_EVENT_TABLE();


	


};

