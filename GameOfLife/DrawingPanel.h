#pragma once
#include "wx/wx.h"
#include <vector>
class DrawingPanel :public wxPanel
{
public:

	DrawingPanel(wxFrame* parent, std::vector<std::vector<bool>>& GameBoard);
	~DrawingPanel();
	void OnPaint(wxPaintEvent& paint);
	void SettingSize(wxSize& _size);
	void SetGridSize(int newSize);
	std::vector<std::vector<bool>>& GameBoardRef;
	void OnMouseUp(wxMouseEvent& click);

	wxDECLARE_EVENT_TABLE();

private:
	int gridSize = 15;
};

